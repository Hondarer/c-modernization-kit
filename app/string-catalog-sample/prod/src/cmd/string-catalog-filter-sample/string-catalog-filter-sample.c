/**
 *******************************************************************************
 *  @file           string-catalog-filter-sample.c
 *  @brief          トレースの条件式フィルターの試作を対話的に確認するコマンドを実装します。
 *  @author         Tetsuo Honda
 *  @date           2026/09/26
 *  @version        0.1.0
 *
 *  ワーカー スレッドが `sample_worker_trace.jsonc` の 8 種類のトレースを出し続ける間に、
 *  条件式フィルターを編集して適用し、スレッド セーフな差し替えと表示の変化を確認できます。\n
 *  設計の背景は `app/string-catalog-sample/docs/trace-filter-poc.md` を参照してください。
 *
 *  出力先のトレーサーは既定でいずれも無効 (NONE) のままとし、代わりにフックを登録します。\n
 *  フックは、表示のしきい値 (既定 @c CPLAT_TRACE_LEVEL_WARNING) を tracer と同じ規則
 *  (`level <= threshold`) で判定し、通過したものだけを pinned-prompt の STDOUT チャネルへ表示します。\n
 *  強制出力のレベルは必ず通過するため、`[FORCE:<元のレベル>]` の形式で表示します。
 *
 *  @copyright      Copyright (C) Tetsuo Honda. 2026. All rights reserved.
 *******************************************************************************
 */

#include <cplat/string_catalog/filter.h>
#include "sample_filter_file.h"
#include "sample_filter_share.h"
#include "sample_filter_share_region.h"
#include "sample_filter_warning.h"

#include "gen/sample_worker_trace.h"

#include <cplat/base/result.h>
#include <cplat/clock/timespan.h>
#include <cplat/clock/utc_time.h>
#include <cplat/console/console.h>
#include <cplat/crt/path.h>
#include <cplat/crt/stdlib.h>
#include <cplat/crt/string.h>
#include <cplat/crt/unistd.h>
#include <cplat/prompt/pinned_prompt.h>
#include <cplat/runtime/process.h>
#include <cplat/string_catalog/string_catalog.h>
#include <cplat/sync/sync.h>
#include <cplat/trace/tracer.h>

#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/** 編集中イメージが格納できる行数の上限です。 */
#define FILTER_SAMPLE_LINE_CAPACITY 32U

/** 編集中イメージの 1 行の容量 [byte] (終端 NUL を含む) です。 */
#define FILTER_SAMPLE_LINE_SIZE 256U

static_assert(FILTER_SAMPLE_LINE_SIZE <= CPLAT_STRING_CATALOG_FILTER_LINE_MAX_SIZE, "行幅は上限以下");
static_assert(FILTER_SAMPLE_LINE_SIZE >= CPLAT_STRING_CATALOG_FILTER_LINE_MIN_SIZE, "行幅は下限以上");

/** 編集中イメージのバイト数です。 */
#define FILTER_SAMPLE_IMAGE_SIZE \
    CPLAT_STRING_CATALOG_FILTER_IMAGE_SIZE(FILTER_SAMPLE_LINE_CAPACITY, FILTER_SAMPLE_LINE_SIZE)

/** 適用の失敗診断を受け取る最大件数です。 */
#define FILTER_SAMPLE_DIAGNOSTIC_CAPACITY 8U

/** ワーカーの上限数です。 */
#define FILTER_SAMPLE_WORKER_MAX 8U

/** ワーカー数の既定値です。 */
#define FILTER_SAMPLE_WORKER_DEFAULT_COUNT 2U

static_assert((FILTER_SAMPLE_WORKER_DEFAULT_COUNT >= 1U) &&
                  (FILTER_SAMPLE_WORKER_DEFAULT_COUNT <= FILTER_SAMPLE_WORKER_MAX),
              "既定ワーカー数が上限以下であること");

/**
 *  コマンド入力の履歴を識別する行番号です。
 *
 *  履歴は呼び出し位置 (ファイルと行) ごとに分かれるため、初期値の有無で呼び出す関数が変わっても
 *  同じ履歴を共有するよう、両方の呼び出しに同じ値を渡します。
 */
#define FILTER_SAMPLE_COMMAND_HISTORY_LINE 1

/** 固定プロンプトに表示する文字列です。入力した行を書き戻す際にも前置します。 */
#define FILTER_SAMPLE_PROMPT "filter-sample> "

/** コマンドの表示区間に保留できる、他スレッドの表示行の数です。超えた分は破棄し、件数だけを表示します。 */
#define FILTER_SAMPLE_PENDING_LINE_MAX 256U

/** 保留する表示行 1 行の容量 [byte] (終端 NUL を含む) です。レベルの表示とメッセージの最大長を収めます。 */
#define FILTER_SAMPLE_PENDING_LINE_SIZE (CPLAT_TRACER_MESSAGE_SIZE + 32U)

/** 条件式 1 行の説明文のバイト数です。brief と引数の説明を複数含むため、行幅より大きく取ります。 */
#define FILTER_SAMPLE_DESCRIPTION_SIZE 2048U

static_assert(FILTER_SAMPLE_DESCRIPTION_SIZE > FILTER_SAMPLE_LINE_SIZE, "説明文の配列は行幅より大きいこと");

/** 型が合わない比較要素の警告を受け取る件数です。超えた分は件数だけを表示します。 */
#define FILTER_SAMPLE_WARNING_CAPACITY 16U

/** print_type_warnings で、すべての行の警告を表示することを表す行の位置です。 */
#define FILTER_SAMPLE_ALL_LINES SIZE_MAX

/** ワーカーの出力間隔の既定値 [ms] です。 */
#define FILTER_SAMPLE_WORKER_DEFAULT_INTERVAL_MS 500U

/** BUFFER_ALLOCATED の例として使うダミー領域の大きさ [byte] です。 */
#define FILTER_SAMPLE_DUMMY_IMAGE_SIZE 64U

/** ジョブ名を組み立てる配列の大きさ [byte] (終端 NUL を含む) です。 */
#define FILTER_SAMPLE_JOB_NAME_SIZE 32U

static_assert(FILTER_SAMPLE_JOB_NAME_SIZE >= (7U + 10U + 1U), "ジョブ名の接頭辞 7 文字と 10 桁と終端 NUL が収まること");

/** キャレット行の配列で、行幅に加えて確保する大きさ [byte] です。キャレット '^' と終端 NUL の分です。 */
#define FILTER_SAMPLE_MARKER_EXTRA_SIZE 2U

/** ヘッダーの 16 進ダンプの 1 行あたりのバイト数です。 */
#define FILTER_SAMPLE_DUMP_BYTES_PER_LINE 16U

/** ヘッダーの 16 進ダンプの 1 行を組み立てる配列の大きさ [byte] (終端 NUL を含む) です。 */
#define FILTER_SAMPLE_DUMP_LINE_SIZE 80U

static_assert(FILTER_SAMPLE_DUMP_LINE_SIZE >= (7U + (FILTER_SAMPLE_DUMP_BYTES_PER_LINE * 3U) + 1U), "1 行収容");

/** ワーカー 1 個分の実行状態です。 */
typedef struct filter_sample_worker
{
    cplat_thread *thread;
    unsigned int worker_index;
    unsigned int interval_ms;
    uint64_t processed_count; /**< 所有スレッドだけが読み書きします。 */
} filter_sample_worker;

/**
 *  コマンドの表示区間の状態です。
 *
 *  空行、入力の書き戻し、コマンドの応答、空行までを 1 つの区間とし、他スレッドのトレースを割り込ませずに表示します。\n
 *  区間の間に他スレッドが出したトレースは表示を保留し、区間の終わりにまとめて表示します。\n
 *  他スレッドそのものを待機させないのは、stop がワーカーの終了を待つ間に、ワーカーが表示の再開を待つと
 *  互いに待ち合って進まなくなるためです。トレースの出力要求を遅らせない目的もあります。
 */
static cplat_local_lock *s_output_lock = NULL;

/** コマンドの表示区間の最中かどうかです。s_output_lock の下で読み書きします。 */
static int s_is_command_section = 0;

/** コマンドの表示区間を開始したスレッドです。このスレッドのトレースは区間の中でそのまま表示します。 */
static uint32_t s_command_thread_id = 0U;

/** 表示を保留した行です。 */
static char s_pending_lines[FILTER_SAMPLE_PENDING_LINE_MAX][FILTER_SAMPLE_PENDING_LINE_SIZE];

/** 表示を保留した行の数です。 */
static size_t s_pending_line_count = 0U;

/** 保留できずに破棄した行の数です。 */
static size_t s_pending_dropped_count = 0U;

/**
 *  出力領域の最後の行が、区間の終わりの空行かどうかです。s_output_lock の下で読み書きします。
 *
 *  区間の終わりの空行のあとに表示がなければ、次の区間の始まりの空行を省きます。
 *  コマンドの間に空行が 2 行続かないようにするためです。
 */
static int s_is_after_trailing_blank = 0;

/**
 *  次の入力欄へあらかじめ入れる文字列です。NULL の場合は入れません。
 *
 *  条件式を省略した edit が、現在の条件式を入力欄へ用意します。利用者は入力欄で編集して確定します。
 */
static char *s_next_input = NULL;

/** 共有メモリを識別する既定の名前です。一時ディレクトリのパスとして組み立てます。 */
#define FILTER_SAMPLE_SHARE_FILE_NAME "string-catalog-filter-sample.share"

/** 共有メモリを識別するパスです。 */
static char *s_share_path = NULL;

/**
 *  書き込み側どうしの排他です。読み取り側 (トレース出力) はロックを取りません。
 *
 *  PoC の実装 (`sample_filter_share_region.c`) は、プロセス内のミューテックスでプロセスをまたぐ排他を模擬します。
 *  このため、同じ共有メモリを別のプロセスから同時に公開する場合の排他は保証しません。
 */
static sample_filter_share_lock *s_share_lock = NULL;

/** 書き込み側のプロセスに見立てた配布ハンドルです。apply が公開に使います。 */
static sample_filter_share *s_writer_share = NULL;

/** 読み取り側のプロセスに見立てた配布ハンドルです。その領域をフィルター スロットへ結び付けます。 */
static sample_filter_share *s_reader_share = NULL;

/** 編集前の編集中イメージの退避先です。入力を受け付けない場合に、編集前の内容へ戻すために使います。 */
static unsigned char s_draft_backup[FILTER_SAMPLE_IMAGE_SIZE];

/** 編集中のフィルター オブジェクトです。適用前の作業領域です。 */
static unsigned char s_draft_image[FILTER_SAMPLE_IMAGE_SIZE];

/** BUFFER_ALLOCATED の非 NULL アドレスの例として使うダミー領域です。 */
static unsigned char s_dummy_buffer[FILTER_SAMPLE_DUMMY_IMAGE_SIZE];

/** 判定に使用するフィルター スロットです。 */
static cplat_string_catalog_filter_slot *s_slot = NULL;

/**
 *  編集中イメージの下見用のフィルター スロットです。
 *
 *  draft が編集中イメージを適用し、名前解決と説明文を list と同じ手順で得るために使います。\n
 *  トレース出力には結び付けないため、適用中の条件には影響しません。
 */
static cplat_string_catalog_filter_slot *s_preview_slot = NULL;

/** 表示のしきい値を保護するロックです。 */
static cplat_local_lock *s_display_lock = NULL;

/** 表示のしきい値です。`s_display_lock` の下で読み書きします。 */
static cplat_trace_level s_display_threshold = CPLAT_TRACE_LEVEL_WARNING;

/** レベルの表示名です。@c cplat_trace_level の値をインデックスとして参照します。 */
static const char *const s_level_labels[] = {"CRITICAL", "ERROR", "WARNING", "INFO", "VERBOSE", "DEBUG", "NONE"};

/**
 *  説明文で分類値を表すための名前です。
 *
 *  文字列カタログとフィルターは分類値の意味を解釈しません。
 *  このコマンドはトレーサーと組み合わせ、分類値を cplat_trace_level として扱うため、レベルの名前を与えます。
 */
static const cplat_string_catalog_filter_category_names s_category_names = {
    s_level_labels,
    sizeof(s_level_labels) / sizeof(s_level_labels[0]),
    "レベル",
    "the level",
};

/** cplat_string_catalog_filter_line_error の日本語の原因名です。値をインデックスとして参照します。 */
static const char *const s_line_error_labels[] = {
    "原因なし",       /* CPLAT_STRING_CATALOG_FILTER_LINE_ERROR_NONE */
    "字句エラー",     /* CPLAT_STRING_CATALOG_FILTER_LINE_ERROR_LEXICAL */
    "構文エラー",     /* CPLAT_STRING_CATALOG_FILTER_LINE_ERROR_SYNTAX */
    "型不一致",       /* CPLAT_STRING_CATALOG_FILTER_LINE_ERROR_TYPE_MISMATCH */
    "上限超過",       /* CPLAT_STRING_CATALOG_FILTER_LINE_ERROR_LIMIT_EXCEEDED */
    "行数上限超過",   /* CPLAT_STRING_CATALOG_FILTER_LINE_ERROR_LINE_CAPACITY */
    "未解決のキー名", /* CPLAT_STRING_CATALOG_FILTER_LINE_ERROR_UNRESOLVED_KEY_NAME */
    "未解決の引数名", /* CPLAT_STRING_CATALOG_FILTER_LINE_ERROR_UNRESOLVED_ARGUMENT_NAME */
    "未知のレベル名", /* CPLAT_STRING_CATALOG_FILTER_LINE_ERROR_UNRESOLVED_CATEGORY_NAME */
    "レベルの範囲外", /* CPLAT_STRING_CATALOG_FILTER_LINE_ERROR_CATEGORY_OUT_OF_RANGE */
    "正規表現の誤り", /* CPLAT_STRING_CATALOG_FILTER_LINE_ERROR_INVALID_PATTERN */
    "成立しない条件"  /* CPLAT_STRING_CATALOG_FILTER_LINE_ERROR_NEVER_SATISFIABLE */
};

/** cplat_string_catalog_filter_state の日本語の表示名です。値をインデックスとして参照します。 */
static const char *const s_filter_state_labels[] = {
    "常に不一致",  /* CPLAT_STRING_CATALOG_FILTER_STATE_NEVER_MATCH */
    "常に一致",    /* CPLAT_STRING_CATALOG_FILTER_STATE_ALWAYS_MATCH */
    "引数値に依存" /* CPLAT_STRING_CATALOG_FILTER_STATE_ARGUMENT_DEPENDENT */
};

/** ワーカーの配列です。 */
static filter_sample_worker s_workers[FILTER_SAMPLE_WORKER_MAX];

/** 稼働中のワーカー数です。コマンド処理スレッドだけが読み書きします。 */
static unsigned int s_worker_count = 0U;

/** ワーカーが稼働中かどうかです。コマンド処理スレッドだけが読み書きします。 */
static int s_workers_running = 0;

/** ワーカーの停止要求と待機を仲介するロックです。 */
static cplat_local_lock *s_worker_lock = NULL;

/** ワーカーの待機に使う条件変数です。 */
static cplat_condvar *s_worker_condvar = NULL;

/** ワーカーの同期オブジェクトを初期化済みかどうかです。 */
static int s_worker_sync_initialized = 0;

/** ワーカーへの停止要求です。`s_worker_lock` の下で読み書きします。 */
static int s_worker_stop_requested = 0;

/** usage が表示する行の種類です。 */
typedef enum filter_sample_example_kind
{
    FILTER_SAMPLE_EXAMPLE_KIND_HEADING = 0,      /**< 分類の見出し。 */
    FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION = 1,   /**< 条件式とその説明。 */
    FILTER_SAMPLE_EXAMPLE_KIND_LEVEL_TABLE = 2,  /**< レベルの名前と列挙値の対応表。 */
    FILTER_SAMPLE_EXAMPLE_KIND_CONTEXT_TABLE = 3 /**< コンテキスト引数の一覧。 */
} filter_sample_example_kind;

/** usage が表示する 1 行分です。 */
typedef struct filter_sample_expression_example
{
    filter_sample_example_kind kind; /**< 行の種類。 */
    unsigned int pad;                /**< 明示的アラインメントです。 */
    const char *expression;          /**< 条件式。条件式の行以外は NULL です。 */
    const char *description;         /**< 説明、または見出し。対応表の行は NULL です。 */
} filter_sample_expression_example;

/**
 *  usage が表示する条件式の例です。README.md の「条件式の例」と同じ内容です。
 *
 *  例の値は、emit_worker_cycle() が出力する値 (ジョブ名、優先度、進捗の割合、バイト数、エラー コードなど) と、
 *  ラウンド トリップ ID の上限 (SAMPLE_WORKER_SEQUENCE_NUMBER_MAX) に合わせています。
 *  これらを変える場合は、この表と README.md の「条件式の例」を同じ変更で直してください。
 */
static const filter_sample_expression_example s_expression_examples[] = {
    {FILTER_SAMPLE_EXAMPLE_KIND_HEADING, 0U, NULL, "項目の情報で選ぶ (引数の値によらず適用の時点で一致が確定します)"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "category <= 2", "レベルが WARNING 以上に重大なトレース (数値で指定)"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "category <= WARNING", "同上 (レベル名で指定)"},
    {FILTER_SAMPLE_EXAMPLE_KIND_LEVEL_TABLE, 0U, NULL, NULL},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "key == SAMPLE_WORKER_TRACE_KEY_JOB_PROGRESS", "ジョブの進捗"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U,
     "key in [SAMPLE_WORKER_TRACE_KEY_JOB_RECEIVED, SAMPLE_WORKER_TRACE_KEY_JOB_FAILED]", "ジョブの受け付けと失敗"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "id ends_with \"0005\"",
     "ID が SAMPLE_WORKER_TRACE_ID_0005 のトレース"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "id matches \"000[45]$\"",
     "ID の末尾が 0004 または 0005 のトレース (正規表現の部分一致)"},
    {FILTER_SAMPLE_EXAMPLE_KIND_HEADING, 0U, NULL, "利用者の引数で選ぶ (引数を持たない項目には一致しません)"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg.worker_index == 1", "ワーカー 1 のトレース"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg.job_name starts_with \"import\"",
     "ジョブ名が import で始まるジョブの受け付け"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg.job_name contains_i \"EXP\"",
     "ジョブ名に exp を含むジョブの受け付け (ASCII の大文字と小文字を区別しない)"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg.job_name matches \"^(im|ex)port-[01]$\"",
     "ジョブ名がワーカー 0 または 1 の import か export であるジョブの受け付け (^ と $ で全体に固定)"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg.job_name matches_i \"PORT-1\"",
     "ジョブ名に port-1 を含むジョブの受け付け (正規表現、ASCII の大文字と小文字を区別しない)"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg.priority between -3 and 3",
     "優先度が -3 以上 3 以下のジョブの受け付け"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg.ratio >= 0.9", "進捗の割合が 0.9 以上のジョブの進捗"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg.buffer == null", "確保に失敗したバッファーの確保"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg.byte_count > 200", "200 バイトを超えるバッファーの確保"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg.error_code == -2", "エラー コードが -2 のジョブの失敗"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg.command == 's'", "コマンドの文字が s の制御コマンドの受信"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg.status == 0x1F", "状態フラグが 0x1F の制御コマンドの受信"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg.delta < 0", "差分が負の制御コマンドの受信"},
    {FILTER_SAMPLE_EXAMPLE_KIND_HEADING, 0U, NULL, "呼び出し位置と実行コンテキストで選ぶ"},
    {FILTER_SAMPLE_EXAMPLE_KIND_CONTEXT_TABLE, 0U, NULL, NULL},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg.function_name == \"emit_job_failed\"",
     "関数 emit_job_failed から出力したトレース"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg.source_file_name ends_with \".c\"",
     "拡張子が .c のソースから出力したトレース"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg[42] > 300",
     "300 行目より後ろの呼び出し位置から出力したトレース ({42} は source_line)"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg.sequence_number between 90 and 99",
     "ラウンド トリップ ID が 90 から 99 のトレース"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg[46] == 1", "ラウンド トリップ ID が 1 のトレース"},
    {FILTER_SAMPLE_EXAMPLE_KIND_HEADING, 0U, NULL, "組み合わせる (! && || の順に強く結合します)"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "key == SAMPLE_WORKER_TRACE_KEY_JOB_FAILED && arg.error_code != -2",
     "エラー コードが -2 以外のジョブの失敗"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "arg.worker_index == 0 && !(arg.job_name starts_with \"export\")",
     "ワーカー 0 のトレースのうち、ジョブ名が export で始まるものを除いたもの"},
    {FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION, 0U, "(arg.priority < 0 || arg.ratio >= 0.9) && has(arg.job_id)",
     "ジョブ番号を持つトレースのうち、優先度が負、または進捗の割合が 0.9 以上のもの"},
};

/**
 *  コンテキスト引数の先頭の位置指定です。
 *
 *  トレース種別のカタログでは、生成器が {40} から {45} に cplat の文脈引数を、
 *  {46} から {49} に app が定義するコンテキスト引数を割り当てます。
 *  詳細は app/string-catalog-sample/docs/architecture.md の「トレース種別のカタログ」を参照してください。
 *  値は生成器 app/cplat/bin_internal/string_catalog_gen.py の CONTEXT_ARGUMENT_BASE (40) と一致させます。
 */
#define FILTER_SAMPLE_CONTEXT_ARGUMENT_FIRST 40

static const char *line_error_label(const cplat_string_catalog_filter_line_error error);
static const char *filter_state_label(const cplat_string_catalog_filter_state state);
static char *skip_spaces(char *s);

/**
 *  @brief          行番号の文字列を、1 以上の行番号へ変換します。
 *  @param[in]      token            行番号の文字列。
 *  @param[out]     line_number_out  行番号の格納先。失敗時は変更しません。
 *  @return         成功時は 1、数値として解釈できない場合と 1 未満の場合は 0 を返します。
 */
static int parse_line_number(const char *token, unsigned long *line_number_out);
static void emit_worker_started(const uint32_t worker_index);
static void emit_worker_stopped(const uint32_t worker_index, const uint64_t processed_count);
static void emit_job_received(const uint32_t worker_index, const uint64_t job_id, const char *job_name,
                              const int32_t priority);
static void emit_job_progress(const uint64_t job_id, const double ratio);
static void emit_buffer_allocated(const void *buffer, const size_t byte_count);
static void emit_job_failed(const uint64_t job_id, const int error_code);
static void emit_command_received(const int command, const int status, const int64_t delta);
static void emit_worker_wait_failed(const uint32_t worker_index, const int32_t result);

/**
 *  @brief          1 ティック分のジョブ系 5 種類のトレースを、カタログの定義順に出力します。
 *  @param[in]      worker_index ワーカー番号。
 *  @param[in]      tick         ティック番号。
 *
 *  値はワーカー番号とティック番号から変化させます。\n
 *  WORKER_STARTED と WORKER_STOPPED は、スレッドの開始時と終了時に 1 回ずつ出力します。
 *  8 種類すべてを 1 回ずつ出力する確認には emit コマンドを使います。
 */
static void emit_worker_cycle(const unsigned int worker_index, const uint64_t tick);

static void filter_sample_worker_thread_proc(void *arg);
static int ensure_worker_sync(void);

/** 稼働中のワーカーへ停止を要求し、終了を待機します。メッセージは表示しません。 */
static void stop_all_workers(void);
static void dispose_worker_sync(void);

/**
 *  @brief          表示のしきい値で選別し、通過したトレースだけを pinned-prompt の STDOUT へ表示します。
 *  @param[in]      prev      次のフックへ渡す前エントリ。
 *  @param[in]      handle    トレースを出力したトレーサー。次のフックへ渡します。
 *  @param[in]      level     表示のしきい値と比較するトレース レベル。
 *  @param[in]      timestamp 次のフックへ渡すトレースの時刻。
 *  @param[in]      message   表示するメッセージ。
 *  @param[in,out]  context   表示先の画面 (`cplat_pinned_prompt *`)。
 *
 *  強制出力のレベルは負の値のため `level <= threshold` を常に満たし、必ず通過します。\n
 *  その場合は、元のレベルを添えて `[FORCE:<レベル>]` の形式で表示します。
 */
static void filter_sample_trace_hook(cplat_tracer_hook_entry *prev, cplat_tracer *handle, const cplat_trace_level level,
                                     const cplat_utc_time *timestamp, const char *message, void *context);

/**
 *  @brief          コマンドの表示区間を開始し、区間の始まりの空行を表示します。
 *  @param[in,out]  screen 表示先の画面。
 *
 *  以降、他スレッドのトレースの表示を保留します。\n
 *  直前の区間の終わりの空行のあとに表示がなければ、始まりの空行は省きます。\n
 *  判定と区間の開始を同じロックの下で行うため、判定から空行の表示までに他スレッドの表示は割り込みません。
 */
static void begin_command_section(cplat_pinned_prompt *screen);

/**
 *  @brief          コマンドの表示区間を終了します。
 *  @param[in,out]  screen 表示先の画面。
 *
 *  区間の終わりの空行を表示し、保留した表示をまとめて表示します。\n
 *  保留の表示と区間の終了を同じロックの下で行い、保留の表示の途中へ新しい表示が割り込まないようにします。
 */
static void end_command_section(cplat_pinned_prompt *screen);

static void print_column_marker(cplat_pinned_prompt *screen, const size_t column);
static void print_diagnostic(cplat_pinned_prompt *screen, const char *expression,
                             const cplat_string_catalog_filter_diagnostic *diagnostic);

/**
 *  @brief          フィルター オブジェクトの条件式を 1 行ずつ表示します。
 *  @param[in,out]  screen          表示先の画面。
 *  @param[in]      image           フィルター オブジェクト。
 *  @param[in]      image_size      @p image のバイト数。
 *  @param[in]      describing_slot @p image を適用したスロット。行の有効、無効と説明文をこのスロットから得ます。
 *                                  編集中イメージのように適用前の場合は NULL を指定し、条件式だけを表示します。
 */
static void print_filter_lines(cplat_pinned_prompt *screen, const unsigned char *image, const size_t image_size,
                               cplat_string_catalog_filter_slot *describing_slot);

static void print_help(cplat_pinned_prompt *screen);
static const char *argument_kind_label(const cplat_string_catalog_argument_kind kind);

/**
 *  @brief          条件式から参照できるコンテキスト引数の一覧を表示します。
 *  @param[in,out]  screen 表示先の画面。
 *
 *  カタログの引数定義から作ります。生成器が全項目に同じコンテキスト引数を付けるため、先頭の項目の定義を使います。\n
 *  利用者の引数は項目ごとに異なり、定義ファイルで確認できるため、ここではコンテキスト引数だけを表示します。
 */
static void print_context_table(cplat_pinned_prompt *screen);

/**
 *  @brief          分類値として指定できるレベルの名前と列挙値の対応を表示します。
 *  @param[in,out]  screen 表示先の画面。
 *
 *  説明文と入力の確認に使う `s_category_names` から作ります。レベルの名前と値の対応を 1 か所だけで定めるためです。
 */
static void print_level_table(cplat_pinned_prompt *screen);

/** 条件式の例を表示します。例は add や edit へそのまま指定できます。 */
static void print_usage(cplat_pinned_prompt *screen);

/**
 *  @brief          スロットに適用されている条件式を、説明文とともに表示します。
 *  @param[in,out]  screen 表示先の画面。
 *  @param[in]      slot   表示するスロット。
 *
 *  list と draft が共有します。無効な行には [無効: 原因] を付け、有効な行には説明文を添えます。
 */
static void print_slot_lines(cplat_pinned_prompt *screen, cplat_string_catalog_filter_slot *slot);

static void command_list(cplat_pinned_prompt *screen);

/**
 *  @brief          編集中イメージを下見用のスロットで確かめ、型が合わない比較要素の警告を表示します。
 *  @param[in,out]  screen     表示先の画面。
 *  @param[in]      line_index 警告を表示する行 (0 起点)。すべての行は FILTER_SAMPLE_ALL_LINES。
 *
 *  警告は条件を無効にせず、そのまま公開できます。
 *  型の合わない項目では比較が偽になるため、意図と違う判定にならないかを利用者が確かめられるようにします。\n
 *  確認は下見用のスロットの判定に使う内容を変えないため、draft や apply の前後どちらでも呼び出せます。
 */
static void print_type_warnings(cplat_pinned_prompt *screen, const size_t line_index);

/**
 *  @brief          編集中の条件式を、説明文とともに表示します。
 *  @param[in,out]  screen 表示先の画面。
 *
 *  編集中イメージを下見用のスロットへ適用し、list と同じ手順で表示します。\n
 *  適用前に、名前を解決できない行を [無効: 原因] として確認できます。
 */
static void command_draft(cplat_pinned_prompt *screen);

/**
 *  @brief          編集した行を下見用のスロットで確かめ、レベルの指定に誤りがあれば編集を取り消します。
 *  @param[in,out]  screen     表示先の画面。
 *  @param[in]      expression 編集した条件式。
 *  @param[in]      line_index 編集した行 (0 起点)。
 *  @return         編集を取り消した場合は 1、受け付けた場合は 0 を返します。
 *
 *  レベルの名前と範囲は、分類値の名前を設定したスロットへ適用して初めて確かめられます。
 *  コンパイルはカタログ定義にも分類値の意味にも依存しないためです。\n
 *  このコマンドは分類値をトレース レベルとして扱うため、レベルの誤りは入力の時点で拒否します。
 *  呼び出し側は、編集の前に編集中イメージを `s_draft_backup` へ退避しておきます。
 */
static int reject_invalid_level(cplat_pinned_prompt *screen, const char *expression, const size_t line_index);

static void command_add(cplat_pinned_prompt *screen, const char *expression);
static void command_insert(cplat_pinned_prompt *screen, char *arg);
static void command_edit(cplat_pinned_prompt *screen, char *arg);
static void command_delete(cplat_pinned_prompt *screen, char *arg);
static void command_clear(cplat_pinned_prompt *screen);

/**
 *  @brief          条件式リストのファイルを編集中イメージへ読み込みます。
 *  @param[in,out]  screen 表示先の画面。
 *  @param[in]      path   読み込む条件式リストのファイルのパス。NULL の場合は読み込まず、エラーを表示します。
 *
 *  ファイルの行番号で、無効にした行と原因を表示します。名前の解決などは、draft と apply の時点で確かめます。
 */
static void command_load(cplat_pinned_prompt *screen, const char *path);

/** 編集中イメージの条件式を、条件式リストのファイルへ書き出します。 */
static void command_save(cplat_pinned_prompt *screen, const char *path);
static void command_revert(cplat_pinned_prompt *screen);
static void command_image(cplat_pinned_prompt *screen);

/**
 *  @brief          編集中イメージを共有メモリへ公開します。
 *  @param[in,out]  screen 表示先の画面。
 *
 *  公開するだけで、このプロセスのフィルター スロットには何もしません。
 *  各プロセスは、次のトレース出力で公開内容の変化に気付いて取り込みます。\n
 *  名前を解決できない行は、公開の前に下見用のスロットで確かめて表示します。
 */
static void command_apply(cplat_pinned_prompt *screen);

static void command_state(cplat_pinned_prompt *screen);
static void command_display(cplat_pinned_prompt *screen, const char *arg);
static void command_emit(cplat_pinned_prompt *screen);
static void command_start(cplat_pinned_prompt *screen, char *arg);
static void command_stop(cplat_pinned_prompt *screen);

/**
 *  @brief          出力言語を取得または設定します。
 *  @param[in,out]  screen 表示先の画面。
 *  @param[in]      arg    設定する言語。NULL または空文字列の場合は、現在の言語を表示します。
 *
 *  トレースの文字列と、list の説明文の文型が切り替わります。\n
 *  説明文の文型は日本語とニュートラル言語だけを持ち、英語ではニュートラル言語の文型を使います。
 */
static void command_language(cplat_pinned_prompt *screen, const char *arg);

/**
 *  @brief          一時ディレクトリの共有メモリを、書き込み側と読み取り側の 2 つのハンドルで開きます。
 *  @return         成功時は `CPLAT_OK`、失敗時はその結果コードを返します。
 *
 *  共有メモリは一時ディレクトリの固定の名前のファイルです。同じ名前を開いたほかのプロセスと内容を共有します。\n
 *  2 つのハンドルは同じ排他を共有します。書き込み側は apply の公開に、読み取り側はトレース出力の取り込みに使います。
 */
static int open_share(void);

/** 共有メモリのハンドルと排他を閉じます。開いていないものは無視します。 */
static void close_share(void);

/**
 *  @brief          配布の状態を表示します。
 *  @param[in,out]  screen 表示先の画面。
 *
 *  共有メモリの版番号と、このプロセスのフィルター スロットが取り込んだ版番号を並べて表示します。
 *  取り込みは次のトレース出力で行われるため、公開の直後は 2 つの版番号が一致しません。
 */
static void command_status(cplat_pinned_prompt *screen);

static void process_line(cplat_pinned_prompt *screen, char *line, int *exit_requested_out);

/** 引数種別の表示名です。cplat_string_catalog_argument_kind の値をインデックスとして参照します。 */
static const char *const s_argument_kind_labels[] = {
    "UNUSED", "STRING", "CHAR",  "INT8",  "UINT8", "INT16", "UINT16", "INT32",   "UINT32", "INT64",
    "UINT64", "HEX8",   "HEX16", "HEX32", "HEX64", "SIZE",  "SSIZE",  "POINTER", "DOUBLE", "ERROR_CODE",
};

/** 出力言語の表示名です。cplat_string_catalog_language の値をインデックスとして参照します。 */
static const char *const s_language_labels[] = {"neutral", "ja", "en"};

/**
 *  @brief          プログラムのエントリ ポイント。
 *  @param[in]      argc コマンド ライン引数の数。引数を指定した場合は使用方法を表示して終了します。
 *  @param[in]      argv コマンド ライン引数の配列。使用方法の表示に使います。
 *  @return         成功時は 0、失敗時は 0 以外の値を返します。
 */
int main(int argc, char *argv[])
{
    cplat_string_catalog_filter_slot *slot = NULL;
    cplat_pinned_prompt *screen = NULL;
    cplat_tracer *tracer = NULL;
    cplat_tracer_hook_entry *hook_entry = NULL;
    cplat_line_buffer line;
    cplat_string_catalog_filter_source_lock source_lock;
    const void *source;
    size_t source_size = 0U;
    int string_key = 0;
    cplat_string_catalog_language language = CPLAT_STRING_CATALOG_LANGUAGE_NEUTRAL;
    int exit_requested;
    int is_pinned;
    int result = EXIT_SUCCESS;
    int ret;

    /* 共有メモリは一時ディレクトリに固定するため、引数は受け付けない。 */
    if (argc > 1)
    {
        /* 診断の出力先がほかにないため、この関数の fprintf の戻り値は明示的に破棄する。 */
        (void)fprintf(stderr, "使用方法: %s\n", argv[0]);
        return EXIT_FAILURE;
    }

    cplat_console_init();

    ret = cplat_string_catalog_verify(sample_worker_trace_catalog(), &string_key, &language);
    if (ret != CPLAT_OK)
    {
        (void)fprintf(stderr, "エラー: カタログ sample_worker_trace の定義が不正です (文字列キー=%d、言語=%d)。\n",
                      string_key, (int)language);
        return EXIT_FAILURE;
    }

    ret = cplat_string_catalog_filter_compile(NULL, 0, FILTER_SAMPLE_LINE_SIZE, FILTER_SAMPLE_LINE_CAPACITY,
                                              s_draft_image, sizeof(s_draft_image), NULL, 0, NULL);
    if (ret != CPLAT_OK)
    {
        (void)fprintf(stderr, "エラー: 編集中イメージを初期化できませんでした (結果コード=%d)。\n", ret);
        return EXIT_FAILURE;
    }

    /*
     * 分類値はトレース レベルとして扱うため、条件式と説明文でもレベルの名前を使う。
     * 名前解決表は生成物が持つため、作成は生成物の簡易関数に任せる。
     */
    ret = sample_worker_trace_create_filter(&s_category_names, FILTER_SAMPLE_LINE_CAPACITY, FILTER_SAMPLE_LINE_SIZE,
                                            &slot);
    if (ret != CPLAT_OK)
    {
        (void)fprintf(stderr, "エラー: フィルター スロットを作成できませんでした (結果コード=%d)。\n", ret);
        return EXIT_FAILURE;
    }

    ret = sample_worker_trace_create_filter(&s_category_names, FILTER_SAMPLE_LINE_CAPACITY, FILTER_SAMPLE_LINE_SIZE,
                                            &s_preview_slot);
    if (ret != CPLAT_OK)
    {
        (void)fprintf(stderr, "エラー: 下見用のフィルター スロットを作成できませんでした (結果コード=%d)。\n", ret);
        result = EXIT_FAILURE;
        goto out_dispose_slot;
    }

    ret = open_share();
    if (ret != CPLAT_OK)
    {
        (void)fprintf(stderr, "エラー: 共有メモリ %s を開けませんでした (結果コード=%d)。\n",
                      s_share_path != NULL ? s_share_path : "", ret);
        result = EXIT_FAILURE;
        goto out_dispose_slot;
    }

    /*
     * 読み取り側の共有メモリを、書き込み側の排他とともにスロットへ結び付ける。
     * 以降はトレース出力のたびに版番号を比べ、変化した場合だけ排他を取って取り込む (二重確認)。
     */
    source = sample_filter_share_get_source(s_reader_share, &source_size);
    ret = sample_filter_share_get_source_lock(s_reader_share, &source_lock);
    if (ret == CPLAT_OK)
    {
        ret = cplat_string_catalog_filter_slot_attach_source(slot, source, source_size, &source_lock);
    }

    if (ret != CPLAT_OK)
    {
        (void)fprintf(stderr, "エラー: 共有メモリをフィルター スロットへ結び付けられませんでした (結果コード=%d)。\n",
                      ret);
        result = EXIT_FAILURE;
        goto out_dispose_slot;
    }

    ret = cplat_local_lock_create(&s_display_lock);
    if (ret != CPLAT_OK)
    {
        (void)fprintf(stderr, "エラー: 表示のしきい値を保護するロックを作成できませんでした。\n");
        result = EXIT_FAILURE;
        goto out_dispose_slot;
    }

    ret = cplat_local_lock_create(&s_output_lock);
    if (ret != CPLAT_OK)
    {
        (void)fprintf(stderr, "エラー: 表示の区間を保護するロックを作成できませんでした。\n");
        result = EXIT_FAILURE;
        goto out_dispose_lock;
    }

    screen = cplat_pinned_prompt_create(NULL);
    if (screen == NULL)
    {
        (void)fprintf(stderr, "エラー: pinned-prompt を作成できませんでした。\n");
        result = EXIT_FAILURE;
        goto out_dispose_output_lock;
    }

    tracer = cplat_tracer_create(CPLAT_TRACER_CONCURRENCY_TRACER_MANAGED);
    if (tracer == NULL)
    {
        (void)fprintf(stderr, "エラー: トレーサーを作成できませんでした。\n");
        result = EXIT_FAILURE;
        goto out_dispose_screen;
    }

    /* フックは stopped 状態でだけ登録できるため、start の前に登録する。 */
    hook_entry = cplat_tracer_set_hook(tracer, filter_sample_trace_hook, screen);
    if (hook_entry == NULL)
    {
        (void)fprintf(stderr, "エラー: トレース フックを登録できませんでした。\n");
        result = EXIT_FAILURE;
        goto out_dispose_tracer;
    }

    ret = cplat_tracer_start(tracer);
    if (ret != CPLAT_OK)
    {
        (void)fprintf(stderr, "エラー: トレースを開始できませんでした (結果コード=%d)。\n", ret);
        result = EXIT_FAILURE;
        goto out_dispose_tracer;
    }

    s_slot = slot;

    /* sample_worker_trace_create_filter で作成したスロットであり、接続は失敗しないため、戻り値は明示的に破棄する。 */
    sample_worker_trace_set_tracer(tracer);
    (void)sample_worker_trace_set_filter(slot);

    print_help(screen);

    is_pinned = (cplat_isatty(CPLAT_STREAM_STDIN) != 0) && (cplat_isatty(CPLAT_STREAM_STDOUT) != 0);
    cplat_line_buffer_init(&line);
    exit_requested = 0;
    while (!exit_requested)
    {
        /*
         * コマンドの表示区間は、空行、入力の書き戻し、コマンドの応答、空行の順に、他スレッドの表示を挟まずに表示する。
         * 直前の区間の終わりの空行のあとに表示がなければ、始まりの空行は省き、コマンドの間の空行を 1 行に保つ。
         * 固定プロンプトでは入力した行がプロンプトから消えるため、区間は入力を受け取ってから始め、
         * プロンプトを前置して書き戻す。入力を待つ間は他スレッドの表示を止めない。
         * TTY でない場合は cplat_line_buffer_read へ切り替わり、プロンプトと入力が同じ行に並ぶため、
         * 区間はプロンプトの前の空行から始め、プロンプトの後ろへ入力した行だけを続けて書く。
         * 判定は pinned_prompt が固定プロンプトを使用する条件 (標準入力と標準出力の双方が TTY) と同じである。
         */
        if (!is_pinned)
        {
            begin_command_section(screen);
        }

        /*
         * 直前のコマンドが入力欄の初期値を用意した場合は、それを入れて入力を受け付ける。
         * 初期値は 1 回だけ使う。端末でない場合、cplat は初期値を使わずに行を読み取る。
         */
        if (s_next_input != NULL)
        {
            ret = cplat_pinned_prompt_readline_with_initial_at(screen, &line, FILTER_SAMPLE_PROMPT,
                                                               s_next_input, __FILE__,
                                                               FILTER_SAMPLE_COMMAND_HISTORY_LINE);
            free(s_next_input);
            s_next_input = NULL;
        }
        else
        {
            ret = cplat_pinned_prompt_readline_at(screen, &line, FILTER_SAMPLE_PROMPT, __FILE__,
                                                  FILTER_SAMPLE_COMMAND_HISTORY_LINE);
        }

        if (ret != CPLAT_OK)
        {
            if (!is_pinned)
            {
                end_command_section(screen);
            }

            break;
        }

        if (!is_pinned)
        {
            (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "%s\n", line.data);
        }
        else if (skip_spaces(line.data)[0] != '\0')
        {
            begin_command_section(screen);
            (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "%s%s\n", FILTER_SAMPLE_PROMPT,
                                             line.data);
        }
        else
        {
            /* 固定プロンプトの空行は、書き戻しも区間も設けない。 */
            continue;
        }

        process_line(screen, line.data, &exit_requested);
        end_command_section(screen);
    }

    cplat_line_buffer_dispose(&line);

    /* フックが画面を参照するため、画面の破棄より前にトレーサーを止める。 */
    stop_all_workers();
    dispose_worker_sync();

    /*
     * 停止するのは作成に成功した tracer であり、NULL の指定は接続の解除であり、停止と解除はどちらも
     * 失敗の条件 (NULL のハンドル、ほかのカタログのスロット) に当たらないため、この 2 つの戻り値は明示的に破棄する。
     */
    (void)cplat_tracer_stop(tracer);
    (void)sample_worker_trace_set_filter(NULL);
    sample_worker_trace_set_tracer(NULL);
    cplat_tracer_dispose(&tracer);
    cplat_pinned_prompt_dispose(screen);

    /*
     * 共有領域を閉じる前に切り離す。
     * 両終了経路では有効な slot だけ到達し、source=NULL・lock=NULL の切り離しは検証に失敗しないため、
     * 戻り値は明示的に破棄する。
     */
    (void)cplat_string_catalog_filter_slot_attach_source(slot, NULL, 0U, NULL);
    close_share();
    cplat_string_catalog_filter_slot_dispose(&s_preview_slot);
    cplat_string_catalog_filter_slot_dispose(&slot);
    cplat_local_lock_dispose(s_output_lock);
    s_output_lock = NULL;
    cplat_local_lock_dispose(s_display_lock);
    s_display_lock = NULL;
    s_slot = NULL;
    return result;

out_dispose_tracer:
    cplat_tracer_dispose(&tracer);
out_dispose_screen:
    cplat_pinned_prompt_dispose(screen);
out_dispose_output_lock:
    cplat_local_lock_dispose(s_output_lock);
    s_output_lock = NULL;
out_dispose_lock:
    cplat_local_lock_dispose(s_display_lock);
    s_display_lock = NULL;
out_dispose_slot:
    /*
     * 共有領域を閉じる前に切り離す。
     * 両終了経路では有効な slot だけ到達し、source=NULL・lock=NULL の切り離しは検証に失敗しないため、
     * 戻り値は明示的に破棄する。
     */
    (void)cplat_string_catalog_filter_slot_attach_source(slot, NULL, 0U, NULL);
    close_share();
    cplat_string_catalog_filter_slot_dispose(&s_preview_slot);
    cplat_string_catalog_filter_slot_dispose(&slot);

    return result;
}

/* ===== 文字列テーブル引き ===== */

static const char *line_error_label(const cplat_string_catalog_filter_line_error error)
{
    if (((unsigned int)error) >= (sizeof(s_line_error_labels) / sizeof(s_line_error_labels[0])))
    {
        return "不明なエラー";
    }

    return s_line_error_labels[(unsigned int)error];
}

static const char *filter_state_label(const cplat_string_catalog_filter_state state)
{
    if (((unsigned int)state) >= (sizeof(s_filter_state_labels) / sizeof(s_filter_state_labels[0])))
    {
        return "不明な状態";
    }

    return s_filter_state_labels[(unsigned int)state];
}

/* ===== 入力の分割 ===== */

static char *skip_spaces(char *s)
{
    while ((*s == ' ') || (*s == '\t'))
    {
        s++;
    }

    return s;
}

/* Doxygen コメントは、宣言に記載 */

static int parse_line_number(const char *token, unsigned long *line_number_out)
{
    uint32_t parsed = 0U;

    /* 数値の後に文字が続く入力、負の数、0 は、どれも変換の失敗になる。 */
    if (cplat_parse_uint32_range(&parsed, token, 10, 1U, UINT32_MAX) != CPLAT_OK)
    {
        return 0;
    }

    *line_number_out = (unsigned long)parsed;

    return 1;
}

/* ===== トレース出力 (生成物の型付きラッパーが、引数の型を jsonc の引数スキーマで検査する) ===== */

/*
 * トレースはワーカーの動作を観測する手段であり、出力の失敗でワーカーの処理を止めないため、
 * 次の emit_*() の中の型付きラッパーの戻り値は明示的に破棄する。
 */

static void emit_worker_started(const uint32_t worker_index)
{
    (void)sample_worker_trace_key_worker_started(worker_index);
}

static void emit_worker_stopped(const uint32_t worker_index, const uint64_t processed_count)
{
    (void)sample_worker_trace_key_worker_stopped(worker_index, processed_count);
}

static void emit_job_received(const uint32_t worker_index, const uint64_t job_id, const char *job_name,
                              const int32_t priority)
{
    (void)sample_worker_trace_key_job_received(worker_index, job_id, job_name, priority);
}

static void emit_job_progress(const uint64_t job_id, const double ratio)
{
    (void)sample_worker_trace_key_job_progress(job_id, ratio);
}

static void emit_buffer_allocated(const void *buffer, const size_t byte_count)
{
    (void)sample_worker_trace_key_buffer_allocated(buffer, byte_count);
}

static void emit_job_failed(const uint64_t job_id, const int error_code)
{
    (void)sample_worker_trace_key_job_failed(job_id, error_code);
}

static void emit_command_received(const int command, const int status, const int64_t delta)
{
    (void)sample_worker_trace_key_command_received((char)command, (uint8_t)status, delta);
}

static void emit_worker_wait_failed(const uint32_t worker_index, const int32_t result)
{
    (void)sample_worker_trace_key_worker_wait_failed(worker_index, result);
}

/* Doxygen コメントは、宣言に記載 */

static void emit_worker_cycle(const unsigned int worker_index, const uint64_t tick)
{
    char job_name[FILTER_SAMPLE_JOB_NAME_SIZE];
    uint64_t job_id;
    int32_t priority;
    double ratio;
    const void *buffer;
    size_t byte_count;
    int command;
    int status;
    int64_t delta;
    int error_code;
    uint64_t mod21;
    uint64_t mod11;

    job_id = ((uint64_t)worker_index * 1000ULL) + tick;

    /*
     * 接頭辞 7 文字と unsigned int の最大 10 桁、終端の計 18 [byte] が job_name の 32 [byte] に収まり、
     * 切り詰めは起きないため、この 2 つの snprintf の戻り値は明示的に破棄する。
     */
    if ((tick % 2ULL) == 0ULL)
    {
        (void)snprintf(job_name, sizeof(job_name), "import-%u", worker_index);
    }
    else
    {
        (void)snprintf(job_name, sizeof(job_name), "export-%u", worker_index);
    }

    mod21 = tick % 21ULL; /* 0..20 */
    priority = (int32_t)((int64_t)mod21 - 10);

    emit_job_received(worker_index, job_id, job_name, priority);

    mod11 = tick % 11ULL; /* 0..10 */
    ratio = (double)mod11 / 10.0;

    emit_job_progress(job_id, ratio);

    if ((tick % 2ULL) == 0ULL)
    {
        buffer = NULL;
    }
    else
    {
        buffer = (const void *)&s_dummy_buffer[tick % (uint64_t)sizeof(s_dummy_buffer)];
    }

    byte_count = (size_t)(64U + (unsigned int)(tick % 192ULL));

    emit_buffer_allocated(buffer, byte_count);

    if ((tick % 2ULL) == 0ULL)
    {
        error_code = -2;
    }
    else
    {
        error_code = 5;
    }

    emit_job_failed(job_id, error_code);

    if ((tick % 2ULL) == 0ULL)
    {
        command = (int)'s';
    }
    else
    {
        command = (int)'q';
    }

    status = (int)(((worker_index & 0x0FU) << 4) | (unsigned int)(tick & 0x0FULL));

    if ((tick % 2ULL) == 0ULL)
    {
        delta = (int64_t)tick;
    }
    else
    {
        delta = -(int64_t)tick;
    }

    emit_command_received(command, status, delta);
}

/* ===== ワーカー スレッド ===== */

/*
 * ワーカー スレッドの本体処理を実行する。
 * 停止要求を受けるまで、設定された間隔ごとにトレース出力を繰り返す。
 * 待機に失敗した場合は、間隔なしでトレースを出し続けないよう、待機の失敗をトレースへ出して周期の処理を止める。
 */
static void filter_sample_worker_thread_proc(void *arg)
{
    filter_sample_worker *worker = (filter_sample_worker *)arg;
    uint64_t tick = 0ULL;

    emit_worker_started((uint32_t)worker->worker_index);

    for (;;)
    {
        int stop;
        int wait_result = CPLAT_OK;

        cplat_local_lock_lock(s_worker_lock, cplat_timespan_infinity());
        stop = s_worker_stop_requested;
        if (!stop)
        {
            cplat_timespan timeout;
            wait_result = cplat_timespan_from_milliseconds((int64_t)worker->interval_ms, &timeout);
            if (wait_result == CPLAT_OK)
            {
                wait_result = cplat_condvar_wait(s_worker_condvar, s_worker_lock, timeout);
            }

            stop = s_worker_stop_requested;
        }

        cplat_local_lock_unlock(s_worker_lock);

        if ((wait_result != CPLAT_OK) && (wait_result != CPLAT_ERR_TIMEOUT))
        {
            emit_worker_wait_failed((uint32_t)worker->worker_index, (int32_t)wait_result);
            break;
        }

        if (stop)
        {
            break;
        }

        tick++;
        emit_worker_cycle(worker->worker_index, tick);
        worker->processed_count = tick;
    }

    emit_worker_stopped((uint32_t)worker->worker_index, worker->processed_count);
}

/*
 * ワーカーの停止制御に必要な同期オブジェクトを初期化する。
 * 成功時および初期化済みの場合は CPLAT_OK、作成失敗時は CPLAT_ERR_UNKNOWN を返す。
 */
static int ensure_worker_sync(void)
{
    if (s_worker_sync_initialized)
    {
        return CPLAT_OK;
    }

    if (cplat_local_lock_create(&s_worker_lock) != CPLAT_OK)
    {
        return CPLAT_ERR_UNKNOWN;
    }

    if (cplat_condvar_create(&s_worker_condvar) != CPLAT_OK)
    {
        cplat_local_lock_dispose(s_worker_lock);
        s_worker_lock = NULL;
        return CPLAT_ERR_UNKNOWN;
    }

    s_worker_sync_initialized = 1;

    return CPLAT_OK;
}

/* Doxygen コメントは、宣言に記載 */

static void stop_all_workers(void)
{
    unsigned int i;

    if (!s_workers_running)
    {
        return;
    }

    cplat_local_lock_lock(s_worker_lock, cplat_timespan_infinity());
    s_worker_stop_requested = 1;
    cplat_condvar_broadcast(s_worker_condvar);
    cplat_local_lock_unlock(s_worker_lock);

    for (i = 0; i < s_worker_count; i++)
    {
        cplat_thread_join(s_workers[i].thread, cplat_timespan_infinity());
    }

    s_workers_running = 0;
    s_worker_count = 0U;
}

static void dispose_worker_sync(void)
{
    if (s_worker_sync_initialized)
    {
        cplat_condvar_dispose(s_worker_condvar);
        cplat_local_lock_dispose(s_worker_lock);
        s_worker_sync_initialized = 0;
        s_worker_lock = NULL;
        s_worker_condvar = NULL;
    }
}

/* ===== トレース フック ===== */

/*
 * 画面へ表示するトレースと区間の空行は利用者が画面で確認する表示であるため、
 * この節の関数の cplat_pinned_prompt_printf の戻り値は明示的に破棄する。
 */

/* Doxygen コメントは、宣言に記載 */

static void filter_sample_trace_hook(cplat_tracer_hook_entry *prev, cplat_tracer *handle, const cplat_trace_level level,
                                     const cplat_utc_time *timestamp, const char *message, void *context)
{
    cplat_pinned_prompt *screen = (cplat_pinned_prompt *)context;
    char text[FILTER_SAMPLE_PENDING_LINE_SIZE];
    cplat_trace_level threshold;

    cplat_local_lock_lock(s_display_lock, cplat_timespan_infinity());
    threshold = s_display_threshold;
    cplat_local_lock_unlock(s_display_lock);

    /* 出力先と同じく、NONE と FORCE_NONE は出力しない。 */
    if ((level != CPLAT_TRACE_LEVEL_NONE) && (level != CPLAT_TRACE_LEVEL_FORCE_NONE) && (level <= threshold))
    {
        /*
         * 表示用の文字列であり、text に収まらない分の切り詰めを許容するため、
         * この 2 つの snprintf の戻り値は明示的に破棄する。
         */
        if (CPLAT_TRACE_LEVEL_IS_FORCE(level))
        {
            const cplat_trace_level original_level = CPLAT_TRACE_LEVEL_FROM_FORCE(level);

            (void)snprintf(text, sizeof(text), "[FORCE:%s] %s", s_level_labels[(unsigned int)original_level], message);
        }
        else
        {
            (void)snprintf(text, sizeof(text), "[%s] %s", s_level_labels[(unsigned int)level], message);
        }

        /* コマンドの表示区間の最中は、区間を開始したスレッド以外の表示を保留する。 */
        cplat_local_lock_lock(s_output_lock, cplat_timespan_infinity());

        if ((s_is_command_section != 0) && (cplat_process_get_tid() != s_command_thread_id))
        {
            if (s_pending_line_count < FILTER_SAMPLE_PENDING_LINE_MAX)
            {
                memcpy(s_pending_lines[s_pending_line_count], text, sizeof(text));
                s_pending_line_count++;
            }
            else
            {
                s_pending_dropped_count++;
            }
        }
        else
        {
            (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "%s\n", text);
            s_is_after_trailing_blank = 0;
        }

        cplat_local_lock_unlock(s_output_lock);
    }

    cplat_tracer_call_next_hook(prev, handle, level, timestamp, message);
}

/* Doxygen コメントは、宣言に記載 */

static void begin_command_section(cplat_pinned_prompt *screen)
{
    int needs_blank;

    cplat_local_lock_lock(s_output_lock, cplat_timespan_infinity());
    s_is_command_section = 1;
    s_command_thread_id = cplat_process_get_tid();
    needs_blank = (s_is_after_trailing_blank == 0);
    s_is_after_trailing_blank = 0;
    cplat_local_lock_unlock(s_output_lock);

    if (needs_blank)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "\n");
    }
}

/* Doxygen コメントは、宣言に記載 */

static void end_command_section(cplat_pinned_prompt *screen)
{
    cplat_local_lock_lock(s_output_lock, cplat_timespan_infinity());
    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "\n");

    for (size_t index = 0; index < s_pending_line_count; index++)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "%s\n", s_pending_lines[index]);
    }

    if (s_pending_dropped_count > 0U)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
                                         "(表示を保留したトレースのうち %zu 件を破棄しました)\n",
                                         s_pending_dropped_count);
    }

    /* 保留した表示がなければ、出力領域は区間の終わりの空行で終わっている。 */
    s_is_after_trailing_blank = ((s_pending_line_count == 0U) && (s_pending_dropped_count == 0U));
    s_pending_line_count = 0U;
    s_pending_dropped_count = 0U;
    s_is_command_section = 0;
    cplat_local_lock_unlock(s_output_lock);
}

/* ===== 診断表示 ===== */

/* 診断の出力先がほかにないため、この節の関数の cplat_pinned_prompt_printf の戻り値は明示的に破棄する。 */

/* 条件式の解析エラーなどの発生位置を示すキャレット行を表示する。 */
static void print_column_marker(cplat_pinned_prompt *screen, const size_t column)
{
    char marker[FILTER_SAMPLE_LINE_SIZE + FILTER_SAMPLE_MARKER_EXTRA_SIZE];
    size_t fill_count = column;
    size_t i;

    if (fill_count > (sizeof(marker) - FILTER_SAMPLE_MARKER_EXTRA_SIZE))
    {
        fill_count = sizeof(marker) - FILTER_SAMPLE_MARKER_EXTRA_SIZE;
    }

    for (i = 0; i < fill_count; i++)
    {
        marker[i] = ' ';
    }

    marker[fill_count] = '^';
    marker[fill_count + 1U] = '\0';

    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR, "%s\n", marker);
}

/* 条件式の解析エラー情報と発生位置のキャレットを表示する。 */
static void print_diagnostic(cplat_pinned_prompt *screen, const char *expression,
                             const cplat_string_catalog_filter_diagnostic *diagnostic)
{
    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR, "エラー: %s (桁=%u)\n",
                                     line_error_label(diagnostic->error), (unsigned int)(diagnostic->column + 1U));
    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR, "%s\n", expression);
    print_column_marker(screen, (size_t)diagnostic->column);
}

/* ===== 一覧表示 ===== */

/*
 * 標準出力のチャネルへの出力は利用者が画面で確認する対話の応答であり、標準エラー出力のチャネルへの出力は
 * 診断の出力先がほかにないため、この節の関数の cplat_pinned_prompt_printf の戻り値は明示的に破棄する。
 */

/* Doxygen コメントは、宣言に記載 */

static void print_filter_lines(cplat_pinned_prompt *screen, const unsigned char *image, const size_t image_size,
                               cplat_string_catalog_filter_slot *describing_slot)
{
    cplat_string_catalog_filter_info info;
    char text[FILTER_SAMPLE_LINE_SIZE];
    char description[FILTER_SAMPLE_DESCRIPTION_SIZE];
    unsigned int i;
    int ret;

    ret = cplat_string_catalog_filter_get_info(image, image_size, &info);
    if (ret != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(
            screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
            "エラー: フィルター オブジェクトの情報を取得できませんでした (結果コード=%d)。\n", ret);
        return;
    }

    if (info.line_count == 0U)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "  (条件式はありません)\n");
        return;
    }

    for (i = 0; i < info.line_count; i++)
    {
        cplat_string_catalog_filter_line_error line_error = CPLAT_STRING_CATALOG_FILTER_LINE_ERROR_NONE;

        ret = cplat_string_catalog_filter_decompile_line(image, image_size, (size_t)i, text, sizeof(text));
        if (ret != CPLAT_OK)
        {
            (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
                                             "  %2u: <復元できません (結果コード=%d)>\n", (unsigned int)(i + 1U), ret);
            continue;
        }

        if (describing_slot != NULL)
        {
            /* 状態を取得できない行は、有効な行として説明を表示せず、条件式だけを代替の表示で出す。 */
            ret = cplat_string_catalog_filter_slot_get_line_error(describing_slot, (size_t)i, &line_error);
            if (ret != CPLAT_OK)
            {
                (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
                                                 "  %2u: <状態を取得できません (結果コード=%d)> %s\n",
                                                 (unsigned int)(i + 1U), ret, text);
                continue;
            }
        }

        if (line_error != CPLAT_STRING_CATALOG_FILTER_LINE_ERROR_NONE)
        {
            (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "  %2u: [無効: %s] %s\n",
                                             (unsigned int)(i + 1U), line_error_label(line_error), text);
        }
        else
        {
            (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "  %2u: %s\n",
                                             (unsigned int)(i + 1U), text);

            /* 有効な行だけが、名前解決の結果とカタログのメタ情報に結び付く。 */
            if (describing_slot != NULL)
            {
                ret = cplat_string_catalog_filter_slot_describe_line(describing_slot, (size_t)i, description,
                                                                     sizeof(description));
                if ((ret == CPLAT_OK) || (ret == CPLAT_ERR_BUFFER_TOO_SMALL))
                {
                    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "      → %s\n",
                                                     description);
                }
            }
        }
    }
}

/* ===== コマンド ===== */

/*
 * 標準出力のチャネルへの出力は利用者が画面で確認する対話の応答であり、標準エラー出力のチャネルへの出力は
 * 診断の出力先がほかにないため、この節の関数の cplat_pinned_prompt_printf の戻り値は明示的に破棄する。
 */

static void print_help(cplat_pinned_prompt *screen)
{
    (void)cplat_pinned_prompt_printf(
        screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
        "commands:\n"
        "  help                         このヘルプを表示します\n"
        "  usage                        条件式の例を表示します\n"
        "  list                         取り込み済みの条件式を、説明文とともに表示します\n"
        "  draft                        編集中の条件式を、説明文とともに表示します\n"
        "  add <条件式>                 編集中イメージの末尾へ条件式を追加します\n"
        "  insert <n> <条件式>          編集中イメージの n 行目へ条件式を挿入します\n"
        "  edit <n> [<条件式>]          編集中イメージの n 行目を置き換えます。\n"
        "                               条件式を省略すると、現在の内容を入力欄へ呼び出します\n"
        "  delete <n>                   編集中イメージの n 行目を削除します\n"
        "  clear                        編集中イメージを空にします\n"
        "  load <ファイル>              条件式リストのファイルを編集中イメージへ読み込みます\n"
        "  save <ファイル>              編集中イメージの条件式をファイルへ書き出します\n"
        "  revert                       適用中の条件を編集中イメージへ複製します\n"
        "  image                        編集中イメージのヘッダー情報とダンプを表示します\n"
        "  apply                        編集中イメージを共有メモリへ公開します (取り込みは次のトレース出力)\n"
        "  state                        文字列キーごとの判定状態を表示します\n"
        "  status                       共有メモリの版番号と、取り込み済みの版番号を表示します\n"
        "  display [レベル]             表示のしきい値を取得または設定します\n"
        "  language [ja|en|neutral]     出力言語 (トレースと説明文) を取得または設定します\n"
        "  emit                         %zu 種類のトレースを 1 回ずつ出力します\n"
        "  start [ワーカー数] [間隔ms]  ワーカー スレッドを起動します (既定 %u 個、%u ms)\n"
        "  stop                         ワーカー スレッドを停止します\n"
        "  quit, exit                   終了します\n",
        sample_worker_trace_key_name_count(), (unsigned int)FILTER_SAMPLE_WORKER_DEFAULT_COUNT,
        (unsigned int)FILTER_SAMPLE_WORKER_DEFAULT_INTERVAL_MS);
}

static const char *argument_kind_label(const cplat_string_catalog_argument_kind kind)
{
    if ((unsigned int)kind >= (sizeof(s_argument_kind_labels) / sizeof(s_argument_kind_labels[0])))
    {
        return "?";
    }

    return s_argument_kind_labels[(unsigned int)kind];
}

/* Doxygen コメントは、宣言に記載 */

static void print_context_table(cplat_pinned_prompt *screen)
{
    const cplat_string_catalog *catalog = sample_worker_trace_catalog();
    const cplat_string_catalog_entry *entry;

    if (catalog->entry_count <= 0)
    {
        return;
    }

    entry = &catalog->entries[0];

    (void)cplat_pinned_prompt_printf(
        screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
        "        指定できるコンテキスト引数 (arg.<名前> または arg[<番号>] で参照します):\n");

    for (int index = FILTER_SAMPLE_CONTEXT_ARGUMENT_FIRST; index < entry->argument_count; index++)
    {
        const cplat_string_catalog_argument *argument = &entry->arguments[index];

        if (argument->kind == CPLAT_STRING_CATALOG_ARGUMENT_KIND_UNUSED)
        {
            continue;
        }

        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "          {%d} %-17s %-7s %s\n",
                                         index, argument->name, argument_kind_label(argument->kind),
                                         argument->description);
    }
}

/* Doxygen コメントは、宣言に記載 */

static void print_level_table(cplat_pinned_prompt *screen)
{
    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
                                     "        指定できるレベルと列挙値 (名前と数値のどちらでも書けます):\n");

    for (size_t value = 0; value < s_category_names.count; value++)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "          %-8s = %u\n",
                                         s_category_names.names[value], (unsigned int)value);
    }
}

/* Doxygen コメントは、宣言に記載 */

static void print_usage(cplat_pinned_prompt *screen)
{
    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
                                     "条件式の例 (add や edit へそのまま指定できます):\n");

    for (size_t index = 0; index < (sizeof(s_expression_examples) / sizeof(s_expression_examples[0])); index++)
    {
        const filter_sample_expression_example *example = &s_expression_examples[index];

        switch (example->kind)
        {
        case FILTER_SAMPLE_EXAMPLE_KIND_HEADING:
            (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "\n  [%s]\n",
                                             example->description);
            break;
        case FILTER_SAMPLE_EXAMPLE_KIND_EXPRESSION:
            (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "    %s\n        %s\n",
                                             example->expression, example->description);
            break;
        case FILTER_SAMPLE_EXAMPLE_KIND_LEVEL_TABLE:
            print_level_table(screen);
            break;
        case FILTER_SAMPLE_EXAMPLE_KIND_CONTEXT_TABLE:
            print_context_table(screen);
            break;
        default:
            break;
        }
    }
}

/* Doxygen コメントは、宣言に記載 */

static void print_slot_lines(cplat_pinned_prompt *screen, cplat_string_catalog_filter_slot *slot)
{
    static unsigned char snapshot_image[FILTER_SAMPLE_IMAGE_SIZE];
    int ret;

    ret = cplat_string_catalog_filter_slot_snapshot(slot, snapshot_image, sizeof(snapshot_image));
    if (ret != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "エラー: フィルター オブジェクトを取得できませんでした (結果コード=%d)。\n",
                                         ret);
        return;
    }

    print_filter_lines(screen, snapshot_image, sizeof(snapshot_image), slot);
}

static void command_list(cplat_pinned_prompt *screen)
{
    cplat_string_catalog_filter_source_status status;
    cplat_string_catalog_filter_source_info info;
    const void *source;
    size_t source_size = 0U;

    /* 表示するのは、このプロセスが取り込み済みの条件である。公開の直後は、次のトレース出力まで前の条件のままである。 */
    source = sample_filter_share_get_source(s_reader_share, &source_size);
    if ((cplat_string_catalog_filter_slot_get_source_status(s_slot, &status) == CPLAT_OK) &&
        (cplat_string_catalog_filter_source_get_info(source, source_size, &info) == CPLAT_OK))
    {
        (void)cplat_pinned_prompt_printf(
            screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "  取り込み済みの版番号: %llu (公開済みの版番号: %llu)\n",
            (unsigned long long)status.taken_revision, (unsigned long long)info.published_revision);
    }

    print_slot_lines(screen, s_slot);
}

/* Doxygen コメントは、宣言に記載 */

static void print_type_warnings(cplat_pinned_prompt *screen, const size_t line_index)
{
    cplat_string_catalog_filter_warning warnings[FILTER_SAMPLE_WARNING_CAPACITY];
    char text[FILTER_SAMPLE_DESCRIPTION_SIZE];
    size_t warning_count = 0U;
    size_t stored_count;
    int ret;

    ret = cplat_string_catalog_filter_slot_check(s_preview_slot, s_draft_image, sizeof(s_draft_image), NULL, 0U, NULL,
                                                 warnings, FILTER_SAMPLE_WARNING_CAPACITY, &warning_count);
    if (ret != CPLAT_OK)
    {
        return;
    }

    stored_count = (warning_count < FILTER_SAMPLE_WARNING_CAPACITY) ? warning_count : FILTER_SAMPLE_WARNING_CAPACITY;
    for (size_t i = 0; i < stored_count; i++)
    {
        if ((line_index != FILTER_SAMPLE_ALL_LINES) && (warnings[i].line_index != (uint32_t)line_index))
        {
            continue;
        }

        if (sample_filter_warning_format(sample_worker_trace_catalog(), &warnings[i], text, sizeof(text)) == CPLAT_OK)
        {
            (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR, "警告: %s\n", text);
        }
    }

    if (warning_count > FILTER_SAMPLE_WARNING_CAPACITY)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "警告: ほかにも警告があります (全体で %zu 件)。\n", warning_count);
    }
}

/* Doxygen コメントは、宣言に記載 */

static void command_draft(cplat_pinned_prompt *screen)
{
    int ret;

    ret = cplat_string_catalog_filter_slot_apply(s_preview_slot, s_draft_image, sizeof(s_draft_image), NULL, 0U, NULL);
    if (ret != CPLAT_OK)
    {
        /* 下見できない場合も、編集中の条件式だけは表示する。 */
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "エラー: 編集中イメージを下見できませんでした (結果コード=%d)。\n", ret);
        print_filter_lines(screen, s_draft_image, sizeof(s_draft_image), NULL);
        return;
    }

    print_slot_lines(screen, s_preview_slot);
    print_type_warnings(screen, FILTER_SAMPLE_ALL_LINES);
}

/* Doxygen コメントは、宣言に記載 */

static int reject_invalid_level(cplat_pinned_prompt *screen, const char *expression, const size_t line_index)
{
    cplat_string_catalog_filter_diagnostic diagnostics[FILTER_SAMPLE_LINE_CAPACITY];
    size_t invalid_count = 0U;
    int ret;

    ret = cplat_string_catalog_filter_slot_apply(s_preview_slot, s_draft_image, sizeof(s_draft_image), diagnostics,
                                                 sizeof(diagnostics) / sizeof(diagnostics[0]), &invalid_count);
    if (ret != CPLAT_OK)
    {
        return 0;
    }

    for (size_t index = 0; (index < invalid_count) && (index < (sizeof(diagnostics) / sizeof(diagnostics[0]))); index++)
    {
        if ((diagnostics[index].line_index == (uint32_t)line_index) &&
            ((diagnostics[index].error == CPLAT_STRING_CATALOG_FILTER_LINE_ERROR_UNRESOLVED_CATEGORY_NAME) ||
             (diagnostics[index].error == CPLAT_STRING_CATALOG_FILTER_LINE_ERROR_CATEGORY_OUT_OF_RANGE)))
        {
            memcpy(s_draft_image, s_draft_backup, sizeof(s_draft_image));
            (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR, "エラー: %s\n%s\n",
                                             line_error_label(diagnostics[index].error), expression);
            (void)cplat_pinned_prompt_printf(
                screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                "レベルは %s から %s までの名前、または 0 から %u までの整数で指定してください。\n", s_level_labels[0],
                s_level_labels[s_category_names.count - 1U], (unsigned int)(s_category_names.count - 1U));
            return 1;
        }
    }

    return 0;
}

static void command_add(cplat_pinned_prompt *screen, const char *expression)
{
    cplat_string_catalog_filter_info info;
    cplat_string_catalog_filter_diagnostic diagnostic;
    int ret;

    if (expression == NULL)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR, "使用方法: add <条件式>\n");
        return;
    }

    ret = cplat_string_catalog_filter_get_info(s_draft_image, sizeof(s_draft_image), &info);
    if (ret != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "エラー: 編集中イメージの情報を取得できませんでした (結果コード=%d)。\n", ret);
        return;
    }

    memcpy(s_draft_backup, s_draft_image, sizeof(s_draft_image));
    ret = cplat_string_catalog_filter_insert_line(s_draft_image, sizeof(s_draft_image), (size_t)info.line_count,
                                                  expression, &diagnostic);
    if (ret == CPLAT_ERR_MALFORMED_DEFINITION)
    {
        print_diagnostic(screen, expression, &diagnostic);
        return;
    }

    if (ret != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "エラー: 追加できませんでした (結果コード=%d)。\n", ret);
        return;
    }

    if (reject_invalid_level(screen, expression, (size_t)info.line_count) != 0)
    {
        return;
    }

    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "行 %u を追加しました。\n",
                                     (unsigned int)(info.line_count + 1U));
    print_type_warnings(screen, (size_t)info.line_count);
}

static void command_insert(cplat_pinned_prompt *screen, char *arg)
{
    char *cursor;
    char *number_token;
    char *expression;
    unsigned long line_number;
    cplat_string_catalog_filter_diagnostic diagnostic;
    int ret;

    if (arg == NULL)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "使用方法: insert <行番号> <条件式>\n");
        return;
    }

    /* 行番号を取り出し、残りを条件式として使う。残りが空文字列の場合は、条件式なしとして扱う。 */
    cursor = arg;
    if ((cplat_line_next_field(&cursor, &number_token) != CPLAT_OK) || (*cursor == '\0'))
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "使用方法: insert <行番号> <条件式>\n");
        return;
    }

    expression = cursor;

    if (parse_line_number(number_token, &line_number) == 0)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "行番号は 1 以上を指定してください。\n");
        return;
    }

    memcpy(s_draft_backup, s_draft_image, sizeof(s_draft_image));
    ret = cplat_string_catalog_filter_insert_line(s_draft_image, sizeof(s_draft_image), (size_t)(line_number - 1UL),
                                                  expression, &diagnostic);
    if (ret == CPLAT_ERR_MALFORMED_DEFINITION)
    {
        print_diagnostic(screen, expression, &diagnostic);
        return;
    }

    if (ret != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "エラー: 挿入できませんでした (結果コード=%d)。\n", ret);
        return;
    }

    if (reject_invalid_level(screen, expression, (size_t)(line_number - 1UL)) != 0)
    {
        return;
    }

    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "行 %lu へ挿入しました。\n",
                                     line_number);
    print_type_warnings(screen, (size_t)(line_number - 1UL));
}

static void command_edit(cplat_pinned_prompt *screen, char *arg)
{
    char *cursor;
    char *number_token;
    char *expression;
    unsigned long line_number;
    cplat_string_catalog_filter_diagnostic diagnostic;
    int ret;

    if (arg == NULL)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "使用方法: edit <行番号> [<条件式>]\n");
        return;
    }

    /* 行番号を取り出し、残りを条件式として使う。残りが空文字列の場合は、条件式なしとして扱う。 */
    cursor = arg;
    if (cplat_line_next_field(&cursor, &number_token) != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "使用方法: edit <行番号> [<条件式>]\n");
        return;
    }

    expression = (*cursor != '\0') ? cursor : NULL;

    if (parse_line_number(number_token, &line_number) == 0)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "行番号は 1 以上を指定してください。\n");
        return;
    }

    /* 条件式を省略した場合は、現在の条件式を次の入力欄へ呼び出して終える。確定した入力で置き換える。 */
    if (expression == NULL)
    {
        char text[FILTER_SAMPLE_LINE_SIZE];

        ret = cplat_string_catalog_filter_decompile_line(s_draft_image, sizeof(s_draft_image),
                                                         (size_t)(line_number - 1UL), text, sizeof(text));
        if (ret != CPLAT_OK)
        {
            (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                             "エラー: 行 %lu の条件式を取得できませんでした (結果コード=%d)。\n",
                                             line_number, ret);
            return;
        }

        int length = snprintf(NULL, 0, "edit %lu %s", line_number, text);
        if (length >= 0)
        {
            s_next_input = (char *)malloc((size_t)length + 1U);
        }

        if ((s_next_input == NULL) ||
            (snprintf(s_next_input, (size_t)length + 1U, "edit %lu %s", line_number, text) != length))
        {
            free(s_next_input);
            s_next_input = NULL;
            (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                             "エラー: 入力欄の初期値を用意できませんでした。\n");
            return;
        }

        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
                                         "行 %lu の条件式を入力欄へ呼び出しました。編集して確定してください。\n",
                                         line_number);
        return;
    }

    memcpy(s_draft_backup, s_draft_image, sizeof(s_draft_image));
    ret = cplat_string_catalog_filter_compile_line(s_draft_image, sizeof(s_draft_image), (size_t)(line_number - 1UL),
                                                   expression, &diagnostic);
    if (ret == CPLAT_ERR_MALFORMED_DEFINITION)
    {
        print_diagnostic(screen, expression, &diagnostic);
        return;
    }

    if (ret != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "エラー: 置き換えられませんでした (結果コード=%d)。\n", ret);
        return;
    }

    if (reject_invalid_level(screen, expression, (size_t)(line_number - 1UL)) != 0)
    {
        return;
    }

    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "行 %lu を置き換えました。\n",
                                     line_number);
    print_type_warnings(screen, (size_t)(line_number - 1UL));
}

static void command_delete(cplat_pinned_prompt *screen, char *arg)
{
    char *cursor;
    char *number_token;
    unsigned long line_number;
    int ret;

    if (arg == NULL)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR, "使用方法: delete <行番号>\n");
        return;
    }

    cursor = arg;
    if (cplat_line_next_field(&cursor, &number_token) != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR, "使用方法: delete <行番号>\n");
        return;
    }

    if (parse_line_number(number_token, &line_number) == 0)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "行番号は 1 以上を指定してください。\n");
        return;
    }

    ret = cplat_string_catalog_filter_remove_line(s_draft_image, sizeof(s_draft_image), (size_t)(line_number - 1UL));
    if (ret != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "エラー: 削除できませんでした (結果コード=%d)。\n", ret);
        return;
    }

    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "行 %lu を削除しました。\n",
                                     line_number);
}

static void command_clear(cplat_pinned_prompt *screen)
{
    int ret;

    ret = cplat_string_catalog_filter_compile(NULL, 0, FILTER_SAMPLE_LINE_SIZE, FILTER_SAMPLE_LINE_CAPACITY,
                                              s_draft_image, sizeof(s_draft_image), NULL, 0, NULL);
    if (ret != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "エラー: 編集中イメージを初期化できませんでした (結果コード=%d)。\n", ret);
        return;
    }

    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "編集中イメージを空にしました。\n");
}

/* Doxygen コメントは、宣言に記載 */

static void command_load(cplat_pinned_prompt *screen, const char *path)
{
    cplat_string_catalog_filter_diagnostic diagnostics[FILTER_SAMPLE_DIAGNOSTIC_CAPACITY];
    sample_filter_file_result result;
    int ret;

    if (path == NULL)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "エラー: ファイルを指定してください。\n");
        return;
    }

    ret = sample_filter_file_load(path, FILTER_SAMPLE_LINE_CAPACITY, FILTER_SAMPLE_LINE_SIZE, s_draft_image,
                                  sizeof(s_draft_image), diagnostics, sizeof(diagnostics) / sizeof(diagnostics[0]),
                                  &result);
    if (ret != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(
            screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
            "エラー: %s を読み込めませんでした (結果コード=%d)。編集中イメージは変わりません。\n", path, ret);
        return;
    }

    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
                                     "%s の %zu 行から、条件式 %zu 行を編集中イメージへ読み込みました。\n", path,
                                     result.line_count, result.condition_count);

    if (result.invalid_count > 0U)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
                                         "無効にした行があります (%zu 件)。\n", result.invalid_count);

        for (size_t i = 0; (i < result.invalid_count) && (i < (sizeof(diagnostics) / sizeof(diagnostics[0]))); i++)
        {
            (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "  %u 行目 (桁=%u): %s\n",
                                             (unsigned int)(diagnostics[i].line_index + 1U),
                                             (unsigned int)(diagnostics[i].column + 1U),
                                             line_error_label(diagnostics[i].error));
        }
    }

    print_type_warnings(screen, FILTER_SAMPLE_ALL_LINES);
    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
                                     "draft で確かめ、apply で公開します。\n");
}

/* Doxygen コメントは、宣言に記載 */

static void command_save(cplat_pinned_prompt *screen, const char *path)
{
    int ret;

    if (path == NULL)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "エラー: ファイルを指定してください。\n");
        return;
    }

    ret = sample_filter_file_save(path, s_draft_image, sizeof(s_draft_image));
    if (ret != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "エラー: %s へ書き出せませんでした (結果コード=%d)。\n", path, ret);
        return;
    }

    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
                                     "編集中イメージの条件式を %s へ書き出しました。\n", path);
}

static void command_revert(cplat_pinned_prompt *screen)
{
    int ret;

    ret = cplat_string_catalog_filter_slot_snapshot(s_slot, s_draft_image, sizeof(s_draft_image));
    if (ret != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(
            screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
            "エラー: 適用中のフィルター オブジェクトを複製できませんでした (結果コード=%d)。\n", ret);
        return;
    }

    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
                                     "適用中の条件を編集中イメージへ複製しました。\n");
}

static void command_image(cplat_pinned_prompt *screen)
{
    cplat_string_catalog_filter_info info;
    size_t dump_size;
    size_t offset;
    int ret;

    ret = cplat_string_catalog_filter_get_info(s_draft_image, sizeof(s_draft_image), &info);
    if (ret != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "エラー: 編集中イメージの情報を取得できませんでした (結果コード=%d)。\n", ret);
        return;
    }

    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
                                     "先頭アドレス: %p\n"
                                     "バイト数: %llu\n"
                                     "行数の上限: %u\n"
                                     "行幅: %u\n"
                                     "格納行数: %u\n"
                                     "形式版: %u\n"
                                     "内容のハッシュ値: 0x%016llx\n",
                                     (const void *)s_draft_image, (unsigned long long)info.image_size,
                                     (unsigned int)info.line_capacity, (unsigned int)info.line_size,
                                     (unsigned int)info.line_count, (unsigned int)info.format_version,
                                     (unsigned long long)info.content_hash);

    (void)cplat_pinned_prompt_printf(
        screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
        "このアドレスとバイト数を、トレース出力側へ先頭ポインターと長さで引き渡します。\n");

    dump_size = CPLAT_STRING_CATALOG_FILTER_HEADER_SIZE;
    if (dump_size > sizeof(s_draft_image))
    {
        dump_size = sizeof(s_draft_image);
    }

    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "ヘッダー (先頭 %zu バイト):\n",
                                     dump_size);

    /* ヘッダー領域を 16 [byte] ごとの 16 進ダンプとして表示する。 */
    for (offset = 0; offset < dump_size; offset += FILTER_SAMPLE_DUMP_BYTES_PER_LINE)
    {
        char line[FILTER_SAMPLE_DUMP_LINE_SIZE];
        size_t position;
        size_t column;
        int written;

        written = snprintf(line, sizeof(line), "  %04x:", (unsigned int)offset);
        position = (size_t)written;

        for (column = 0; (column < FILTER_SAMPLE_DUMP_BYTES_PER_LINE) && ((offset + column) < dump_size); column++)
        {
            written = snprintf(&line[position], sizeof(line) - position, " %02x",
                               (unsigned int)s_draft_image[offset + column]);
            position += (size_t)written;
        }

        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "%s\n", line);
    }
}

/* Doxygen コメントは、宣言に記載 */

static void command_apply(cplat_pinned_prompt *screen)
{
    cplat_string_catalog_filter_diagnostic diagnostics[FILTER_SAMPLE_DIAGNOSTIC_CAPACITY];
    size_t invalid_count = 0;
    uint64_t catalog_id = 0U;
    uint64_t revision = 0U;
    size_t i;
    int ret;

    ret = cplat_string_catalog_filter_slot_apply(s_preview_slot, s_draft_image, sizeof(s_draft_image), diagnostics,
                                                 sizeof(diagnostics) / sizeof(diagnostics[0]), &invalid_count);
    if (ret != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "エラー: 編集中イメージを確かめられませんでした (結果コード=%d)。\n", ret);
        return;
    }

    /* 読み取り側は、自分のカタログと識別値が一致する公開内容だけを取り込む。 */
    ret = cplat_string_catalog_filter_get_catalog_id(sample_worker_trace_catalog(), &catalog_id);
    if (ret == CPLAT_OK)
    {
        ret = sample_filter_share_publish(s_writer_share, s_draft_image, sizeof(s_draft_image), catalog_id, &revision);
    }

    if (ret != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "エラー: 公開できませんでした (結果コード=%d)。\n", ret);
        return;
    }

    (void)cplat_pinned_prompt_printf(
        screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
        "版番号 %llu として共有メモリへ公開しました。各プロセスは次のトレース出力で取り込みます。\n",
        (unsigned long long)revision);
    print_type_warnings(screen, FILTER_SAMPLE_ALL_LINES);

    if (invalid_count == 0U)
    {
        return;
    }

    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "無効になる行があります (%zu 件)。\n",
                                     invalid_count);

    for (i = 0; (i < invalid_count) && (i < (sizeof(diagnostics) / sizeof(diagnostics[0]))); i++)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "  行 %u: %s\n",
                                         (unsigned int)(diagnostics[i].line_index + 1U),
                                         line_error_label(diagnostics[i].error));
    }
}

static void command_state(cplat_pinned_prompt *screen)
{
    const cplat_string_catalog_filter_key_name *key_names = sample_worker_trace_key_names();
    const size_t key_name_count = sample_worker_trace_key_name_count();
    size_t i;

    for (i = 0; i < key_name_count; i++)
    {
        cplat_string_catalog_filter_state state = CPLAT_STRING_CATALOG_FILTER_STATE_NEVER_MATCH;
        int ret;

        ret = cplat_string_catalog_filter_slot_test(s_slot, key_names[i].key, &state);
        if (ret != CPLAT_OK)
        {
            (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
                                             "  %-40s <取得できません (結果コード=%d)>\n", key_names[i].name, ret);
            continue;
        }

        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "  %-40s %s\n", key_names[i].name,
                                         filter_state_label(state));
    }
}

static void command_display(cplat_pinned_prompt *screen, const char *arg)
{
    cplat_trace_level level;
    size_t i;
    int found;

    if (arg == NULL)
    {
        cplat_local_lock_lock(s_display_lock, cplat_timespan_infinity());
        level = s_display_threshold;
        cplat_local_lock_unlock(s_display_lock);

        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "表示のしきい値: %s\n",
                                         s_level_labels[(unsigned int)level]);
        return;
    }

    found = 0;
    level = CPLAT_TRACE_LEVEL_NONE;

    for (i = 0; i < (sizeof(s_level_labels) / sizeof(s_level_labels[0])); i++)
    {
        if (strcmp(arg, s_level_labels[i]) == 0)
        {
            level = (cplat_trace_level)i;
            found = 1;
            break;
        }
    }

    if (!found)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "使用方法: display <CRITICAL|ERROR|WARNING|INFO|VERBOSE|DEBUG|NONE>\n");
        return;
    }

    cplat_local_lock_lock(s_display_lock, cplat_timespan_infinity());
    s_display_threshold = level;
    cplat_local_lock_unlock(s_display_lock);

    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
                                     "表示のしきい値を %s に設定しました。\n", s_level_labels[(unsigned int)level]);
}

static void command_emit(cplat_pinned_prompt *screen)
{
    /* サンプルの表示例として固定値を渡す。 */
    emit_worker_started((uint32_t)0U);
    emit_job_received((uint32_t)0U, (uint64_t)1U, "import-0", (int32_t)3);
    emit_job_progress((uint64_t)1U, 0.5);
    emit_buffer_allocated((const void *)&s_dummy_buffer[0], sizeof(s_dummy_buffer));
    emit_job_failed((uint64_t)1U, -2);
    emit_command_received((int)'s', (int)0x01, (int64_t)10);
    emit_worker_stopped((uint32_t)0U, (uint64_t)1U);
    emit_worker_wait_failed((uint32_t)0U, (int32_t)CPLAT_ERR_UNKNOWN);

    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
                                     "%zu 種類のトレースを 1 回ずつ出力しました。\n",
                                     sample_worker_trace_key_name_count());
}

static void command_start(cplat_pinned_prompt *screen, char *arg)
{
    char *cursor;
    char *count_token = NULL;
    char *interval_token = NULL;
    uint32_t worker_count = FILTER_SAMPLE_WORKER_DEFAULT_COUNT;
    uint32_t interval_ms = FILTER_SAMPLE_WORKER_DEFAULT_INTERVAL_MS;
    int arguments_valid = 1;
    unsigned int i;

    if (s_workers_running)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "ワーカーは稼働中です。\n");
        return;
    }

    if (arg != NULL)
    {
        cursor = arg;

        /* ワーカー数は 1 から最大数までの範囲で変換する。間隔は、変換の後に int で表せる範囲を検査する。 */
        if (cplat_line_next_field(&cursor, &count_token) == CPLAT_OK)
        {
            if (cplat_parse_uint32_range(&worker_count, count_token, 10, 1U, (uint32_t)FILTER_SAMPLE_WORKER_MAX) !=
                CPLAT_OK)
            {
                arguments_valid = 0;
            }
            else if (cplat_line_next_field(&cursor, &interval_token) == CPLAT_OK)
            {
                if (cplat_parse_uint32(&interval_ms, interval_token, 10) != CPLAT_OK)
                {
                    arguments_valid = 0;
                }
            }
        }
    }

    if (arguments_valid == 0)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "使用方法: start [ワーカー数 (1-%u)] [間隔ミリ秒]\n",
                                         (unsigned int)FILTER_SAMPLE_WORKER_MAX);
        return;
    }

    /* 間隔はワーカーの待機の関数へ int で渡すため、int で表せない値を拒否する。 */
    if ((interval_ms == 0U) || (interval_ms > (uint32_t)INT_MAX))
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "間隔ミリ秒は 1 以上 %d 以下を指定してください。\n", INT_MAX);
        return;
    }

    if (ensure_worker_sync() != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "エラー: ワーカーの同期オブジェクトを初期化できませんでした。\n");
        return;
    }

    s_worker_stop_requested = 0;
    s_worker_count = (unsigned int)worker_count;

    /* 指定された個数のワーカー スレッドを起動する。 */
    for (i = 0; i < s_worker_count; i++)
    {
        s_workers[i].worker_index = i;
        s_workers[i].interval_ms = (unsigned int)interval_ms;
        s_workers[i].processed_count = 0ULL;

        if (cplat_thread_create(&s_workers[i].thread, filter_sample_worker_thread_proc, &s_workers[i]) != CPLAT_OK)
        {
            (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                             "エラー: ワーカー %u を起動できませんでした。\n", (unsigned int)(i + 1U));
            s_worker_count = i;
            break;
        }
    }

    if (s_worker_count > 0U)
    {
        s_workers_running = 1;
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
                                         "ワーカー %u 個を間隔 %lu ms で起動しました。\n", s_worker_count,
                                         (unsigned long)interval_ms);
    }
}

static void command_stop(cplat_pinned_prompt *screen)
{
    if (!s_workers_running)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "ワーカーは稼働していません。\n");
        return;
    }

    stop_all_workers();
    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "ワーカーを停止しました。\n");
}

/* Doxygen コメントは、宣言に記載 */

static void command_language(cplat_pinned_prompt *screen, const char *arg)
{
    cplat_string_catalog_language language = CPLAT_STRING_CATALOG_LANGUAGE_NEUTRAL;
    int ret;

    if ((arg == NULL) || (arg[0] == '\0'))
    {
        language = cplat_string_catalog_get_language();
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "出力言語: %s\n",
                                         s_language_labels[(unsigned int)language]);
        return;
    }

    /* neutral はタグではないため個別に扱い、それ以外は言語タグとして解釈する。 */
    if (strcmp(arg, "neutral") != 0)
    {
        ret = cplat_string_catalog_language_from_tag(arg, &language);
        if (ret != CPLAT_OK)
        {
            (void)cplat_pinned_prompt_printf(
                screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                "エラー: 言語 %s には対応していません。ja、en、neutral のいずれかを指定してください。\n", arg);
            return;
        }
    }

    ret = cplat_string_catalog_set_language(language);
    if (ret != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "エラー: 出力言語を設定できませんでした (結果コード=%d)。\n", ret);
        return;
    }

    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT, "出力言語を %s に設定しました。\n",
                                     s_language_labels[(unsigned int)language]);
}

/* Doxygen コメントは、宣言に記載 */

static int open_share(void)
{
    char *temp_dir = NULL;
    int ret;

    s_share_path = (char *)cplat_malloc(PLATFORM_LONG_PATH_UTF8_SIZE);
    if (s_share_path == NULL)
    {
        return CPLAT_ERR_OUT_OF_MEMORY;
    }

    temp_dir = (char *)cplat_malloc(PLATFORM_LONG_PATH_UTF8_SIZE);
    if (temp_dir == NULL)
    {
        cplat_free(s_share_path);
        s_share_path = NULL;
        return CPLAT_ERR_OUT_OF_MEMORY;
    }

    ret = cplat_path_get_temp_dir(temp_dir, PLATFORM_LONG_PATH_UTF8_SIZE, NULL);
    if (ret != CPLAT_OK)
    {
        cplat_free(temp_dir);
        cplat_free(s_share_path);
        s_share_path = NULL;
        return ret;
    }

    ret = cplat_path_join(s_share_path, PLATFORM_LONG_PATH_UTF8_SIZE, NULL, temp_dir, FILTER_SAMPLE_SHARE_FILE_NAME);
    cplat_free(temp_dir);

    if (ret != CPLAT_OK)
    {
        cplat_free(s_share_path);
        s_share_path = NULL;
        return ret;
    }

    ret = sample_filter_share_to_result(sample_filter_share_lock_create(s_share_path, &s_share_lock));
    if (ret == CPLAT_OK)
    {
        ret = sample_filter_share_open(s_share_path, s_share_lock, FILTER_SAMPLE_LINE_CAPACITY, FILTER_SAMPLE_LINE_SIZE,
                                       &s_writer_share);
    }

    if (ret == CPLAT_OK)
    {
        ret = sample_filter_share_open(s_share_path, s_share_lock, FILTER_SAMPLE_LINE_CAPACITY, FILTER_SAMPLE_LINE_SIZE,
                                       &s_reader_share);
    }

    if (ret != CPLAT_OK)
    {
        cplat_free(s_share_path);
        s_share_path = NULL;
    }

    return ret;
}

/* Doxygen コメントは、宣言に記載 */

static void close_share(void)
{
    sample_filter_share_close(&s_reader_share);
    sample_filter_share_close(&s_writer_share);
    sample_filter_share_lock_dispose(&s_share_lock);
    cplat_free(s_share_path);
    s_share_path = NULL;
}

/* Doxygen コメントは、宣言に記載 */

static void command_status(cplat_pinned_prompt *screen)
{
    cplat_string_catalog_filter_source_status status = {0};
    cplat_string_catalog_filter_source_info info;
    uint64_t own_catalog_id = 0U;
    char published_at[CPLAT_UTC_TIME_RFC3339_TEXT_SIZE] = "-";
    const void *source;
    size_t source_size = 0U;
    int ret;

    source = sample_filter_share_get_source(s_reader_share, &source_size);
    ret = cplat_string_catalog_filter_source_get_info(source, source_size, &info);
    if (ret == CPLAT_OK)
    {
        ret = cplat_string_catalog_filter_slot_get_source_status(s_slot, &status);
    }

    if (ret != CPLAT_OK)
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "エラー: 配布の状態を取得できませんでした (結果コード=%d)。\n", ret);
        return;
    }

    /*
     * 生成物のカタログと有効な格納先を渡し、filter.h の失敗の条件 (NULL、項目数の不正) に当たらないため、
     * 戻り値は明示的に破棄する。
     */
    (void)cplat_string_catalog_filter_get_catalog_id(sample_worker_trace_catalog(), &own_catalog_id);

    if (info.published_revision != 0U)
    {
        /* 表示用の時刻であり、整形の失敗時も関数が格納する代替の文字列を表示するため、戻り値は明示的に破棄する。 */
        (void)cplat_utc_time_format_rfc3339(&info.published_realtime, 0, published_at, sizeof(published_at));
    }

    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
                                     "共有メモリ: %s\n"
                                     "公開済みの版番号: %llu (公開した時刻: %s、プロセス: %u)\n"
                                     "取り込み済みの版番号: %llu\n"
                                     "直近の取り込み: 結果コード=%d、無効にした行=%zu\n",
                                     s_share_path, (unsigned long long)info.published_revision, published_at,
                                     (unsigned int)info.publisher_process_id, (unsigned long long)status.taken_revision,
                                     status.last_result, status.last_invalid_count);
    (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDOUT,
                                     "カタログの識別値: 公開内容 0x%016llx、このプロセス 0x%016llx\n",
                                     (unsigned long long)info.catalog_id, (unsigned long long)own_catalog_id);
}

/*
 * 入力された行からコマンド名を抽出し、対応する処理関数を呼び出す。
 * 終了コマンドの場合は exit_requested_out へ 1 を設定する。
 */
static void process_line(cplat_pinned_prompt *screen, char *line, int *exit_requested_out)
{
    char *cursor;
    char *command;
    char *arg;
    int field_result;

    cursor = line;
    field_result = cplat_line_next_field(&cursor, &command);
    if (field_result != CPLAT_OK)
    {
        /* コマンド名がない行 (CPLAT_ERR_EOF) は何もしない。LF を含む行は、行の解析の失敗として通知する。 */
        if (field_result != CPLAT_ERR_EOF)
        {
            (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                             "入力行に改行を含めることはできません。\n");
        }

        return;
    }

    /* 残りが空文字列の場合は、これまでの「残りなし」と同じに扱う。 */
    arg = (*cursor != '\0') ? cursor : NULL;

    if (strcmp(command, "help") == 0)
    {
        print_help(screen);
    }
    else if (strcmp(command, "usage") == 0)
    {
        print_usage(screen);
    }
    else if (strcmp(command, "language") == 0)
    {
        command_language(screen, arg);
    }
    else if (strcmp(command, "list") == 0)
    {
        command_list(screen);
    }
    else if (strcmp(command, "draft") == 0)
    {
        command_draft(screen);
    }
    else if (strcmp(command, "add") == 0)
    {
        command_add(screen, arg);
    }
    else if (strcmp(command, "insert") == 0)
    {
        command_insert(screen, arg);
    }
    else if (strcmp(command, "edit") == 0)
    {
        command_edit(screen, arg);
    }
    else if (strcmp(command, "delete") == 0)
    {
        command_delete(screen, arg);
    }
    else if (strcmp(command, "clear") == 0)
    {
        command_clear(screen);
    }
    else if (strcmp(command, "load") == 0)
    {
        command_load(screen, arg);
    }
    else if (strcmp(command, "save") == 0)
    {
        command_save(screen, arg);
    }
    else if (strcmp(command, "revert") == 0)
    {
        command_revert(screen);
    }
    else if (strcmp(command, "image") == 0)
    {
        command_image(screen);
    }
    else if (strcmp(command, "apply") == 0)
    {
        command_apply(screen);
    }
    else if (strcmp(command, "status") == 0)
    {
        command_status(screen);
    }
    else if (strcmp(command, "state") == 0)
    {
        command_state(screen);
    }
    else if (strcmp(command, "display") == 0)
    {
        command_display(screen, arg);
    }
    else if (strcmp(command, "emit") == 0)
    {
        command_emit(screen);
    }
    else if (strcmp(command, "start") == 0)
    {
        command_start(screen, arg);
    }
    else if (strcmp(command, "stop") == 0)
    {
        command_stop(screen);
    }
    else if ((strcmp(command, "quit") == 0) || (strcmp(command, "exit") == 0))
    {
        *exit_requested_out = 1;
    }
    else
    {
        (void)cplat_pinned_prompt_printf(screen, CPLAT_PINNED_PROMPT_CHANNEL_STDERR,
                                         "不明なコマンドです: %s (help を参照)\n", command);
    }
}
