<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-26 15:31:30 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53TUGH5Ji1XgS4Kgsn6
稼働 OS: Linux (WSL)
上流文書: `261211-remaining-backlog-plan-design.md` (推進計画)、`261203-past-backlog-inventory-backlog.md`、`../../../../cplat/docs/prompts/current/261130-cplat-account-session-backlog.md`、`../../../../cplat/docs/prompts/current/261205-systemd-live-verification-backlog.md`、`../../../../cplat/docs/prompts/current/261201-clock-time-types-followup-backlog.md`、`../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-overview.md`、`../../../../cplat/docs/prompts/current/261220-cplat-timing-test-flakes-backlog.md`、`../../../../porter/docs/prompts/current/261203-past-backlog-inventory-backlog.md`、`../../../../porter/docs/prompts/current/261219-porter-service-reorganization-overview.md`、`../../../../../framework/testfw/docs/prompts/current/261211-testfw-signature-memory-backlog.md` (削除あり)
下流文書: `261220-lab-vm-verification-discussion.md`、`261220-lab-vm-verification-lightadr.md`、`261220-lab-vm-verification-design.md`、`261220-lab-vm-verification-backlog.md` (未作成・削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。この文書と最新の検討用 Markdown、対象成果物の実態を照合し、作業 WBS の `← **CURRENT**` (並行待機時は `🔁️`) から再開します。
-->

# 261220 4 台の検証機での残件消化 全体管理

## 案件の識別

検討 ID: 261220-lab-vm-verification

検討用 Markdown の版: 21

状態: 完了

## 作業 WBS と進捗管理

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる末端項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件の調査と確認項目 ([Q-001](261220-lab-vm-verification-discussion.md#q-001-検証機で前倒しして消化する推進計画の案件の範囲) から [Q-015](261220-lab-vm-verification-discussion.md#q-015-結果の記録先と案件の構成)) の作成 (対策元の各文書の該当箇所を読み、候補の項目、確かめる内容、未確認の事実を洗い出した)
    - ✅ 1.2. 版 1 の回答 (Q-001 から Q-015) の受付と記録、回答検証、簡易 ADR (`261220-lab-vm-verification-lightadr.md`) の LADR-001 から LADR-013 の作成、追加の確認項目 ([Q-016](261220-lab-vm-verification-discussion.md#q-016-save-vm-と復元を休止の確認に使う場合の合否の基準) から [Q-018](261220-lab-vm-verification-discussion.md#q-018-q-001-の-b-で加えた項目の実施の位置)) の作成 (版 2)。Q-017 は対話の回答で解決済み
    - ✅ 1.3. 版 2 の回答 (Q-016、Q-018、Q-019 から Q-021) の受付と記録 (いずれも推奨の A。Q-016 と Q-021 は補足あり)
    - ✅ 1.4. 版 2 の回答検証、簡易 ADR への反映 (LADR-010、LADR-013 の補足、LADR-014 の新設)、対話の指示 2 件の記録 (Q-005 と Q-006 の History、LADR-004 と LADR-005 の変更)、WBS の見直し (G8 を 4.8 に追加)。対策元の資料の照合で見つかった未決の点を、追加の確認項目 ([Q-022](261220-lab-vm-verification-discussion.md#q-022-手順書の新設と追記) から [Q-027](261220-lab-vm-verification-discussion.md#q-027-porter-の再編の-ac-21-の追加の確認の時期と版)) として作成 (版 3)
    - ✅ 1.5. 対策元の文書の更新 (Q-015 の回答に従う)。対策元の残課題一覧の状態、下流文書、継続作業の経緯を更新。推進計画の簡易 ADR (LADR-012 の経緯に操作の方法の変更と P15 の作業の種類の変更、LADR-004 の経緯に P14、P15、P17 の一部をこの案件で扱う構成)、長いパスの案件の簡易 ADR (LADR-010 の経緯に段階 11 の検証機の変更)、systemd の実機確認の残課題一覧 (BL-003 と BL-004 の継続作業の経緯に手順書を新設しない旨)、棚卸しの残課題一覧 (BL-013 の継続作業の経緯に調査と修正と閉じ方の方針) に記録
    - ✅ 1.6. 版 3 の回答 (Q-022 から Q-027) の受付と記録 (Q-022 は D、Q-023 は C、Q-024 から Q-027 は推奨の A)
    - ✅ 1.7. 版 3 の回答検証、簡易 ADR への反映 (LADR-002、LADR-011、LADR-013、LADR-014 の変更と補足、LADR-015 から LADR-017 の新設)、WBS の見直し (4.4 に BL-013 の修正、4.8 の環境、4.10 の追加)。回答から一意に決まらない点を、追加の確認項目 ([Q-028](261220-lab-vm-verification-discussion.md#q-028-既存の手順書の結果の記録への記載) と [Q-029](261220-lab-vm-verification-discussion.md#q-029-棚卸しの-bl-013-で原因が特定できない場合の扱い)) として作成 (版 4)
    - ✅ 1.8. 版 4 の回答 (Q-028、Q-029) の受付と記録 (Q-028 は B、Q-029 は推奨の A。Q-028 は補足あり)
    - ✅ 1.9. 版 4 の回答検証、簡易 ADR への反映 (LADR-002 と LADR-015 の変更と補足)、WBS の見直し (4.4 に BL-013 の閉じ方、4.11 に手順書の「結果の記録」への記載を追加) (版 5。Q-022 と Q-023 の History、Q-015 の Related を更新)
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 自動通過)
    - ✅ 2.1. 全論点の未解決事項・質問の解消確認 (Q-001 から Q-029 がすべて解決済み。6 観点がすべて確認済み)
    - ✅ 2.2. 方針確定・簡易 ADR 一致確認・合意版記録 (LADR-001 から LADR-017 が、解決済みの Q の最終回答と対話の指示に一致することを確認。合意版は検討用 Markdown の版 5)
- ✅ 3. 最終仕様 (`design.md`) の作成と承認の受付 (第 2 ゲート)
    - ✅ 3.1. 最終仕様 (`261220-lab-vm-verification-design.md`) の作成 (確かめる項目と合否の基準、検証機ごとの準備、順序、記録先、手順書の「結果の記録」への記載、作成物の一覧と後片付け)
    - ✅ 3.2. 受入条件と整合性の確認 (最終仕様の各節が LADR-001 から LADR-017 と一致し、本文に検討文書への個別参照がないことを確認)
    - ✅ 3.3. 最終仕様の承認の受付 (第 2 ゲート。2026-12-20 18:39 に承認)
- ✅ 4. 承認された最終仕様に従った作業の実施 (まとまりの記号は [Q-014](261220-lab-vm-verification-discussion.md#q-014-実施の順序) の表。順序は回答に従って並べ替える)
    - ✅ 4.1. G0: 検証機の準備 (作成物の一覧、ソースの送付、ビルド環境の導入とビルド、検証用のユーザー、基準のチェックポイント)。合格の条件を確認済み: 1 台目のビルドの成功と `.warn` の確認 (cmk-lab1 はルートの make が成功し内容のある `.warn` なし、cmk-lab3 は依存先のビルドが成功し警告 0)、2 台目の起動 (cmk-lab4 は複製した fileIdTest.exe が 13/13、cmk-lab2 は複製ではなく VM の中でルートの make が成功)、4 台の基準のチェックポイント 02-build-env。Windows のゲストの中の休止は使えない (機材待ち)
    - ✅ 4.2. G1: testfw の BL-003 (最初の実行での Firewall の確認画面) と BL-002 (管理者が追加した除外範囲)
    - ✅ 4.3. G2: 長いパスの段階 11 (P04。porter の行は段階 8 の後)
    - ✅ 4.4. G3: Windows の管理者権限 (P15 の Windows の項目: F01 の BL-002 の W0 と W14、F06 の BL-004、F07 の BL-007、BL-010、BL-013、BL-014)。BL-013 は、原因が特定できた場合に cplat のコンソールの修正を試みる (LADR-015。修正の方法は、原因が分かった時点で中断してユーザーに確かめる)。再現しない場合は条件付きで閉じ、再現したが原因が分からない場合は残す
    - ✅ 4.5. G4: Linux のセッションとサスペンド (P15 の Linux の項目、F06 の BL-003、F06 の BL-002 の S2 の systemd 252 での観察)
    - ✅ 4.6. G5: 時計の休止 (F02 の BL-001)
    - ✅ 4.7. G6: 複数のホスト (F10 の BL-005)
    - ✅ 4.8. G8: porter の 2 件 (F10 の BL-001 の相互接続試験のスクリプトの実行 (Windows のホストと WSL、元の 12 組み合わせ)、F07 の BL-003 の負荷下での停止の時間の測定)。G6 の後に、ほかの重い作業と重ねずに行う
    - ✅ 4.9. G7: cplat の全体テスト (時間判定のテストの不安定の BL-001)。ほかの重い作業がない時間帯に行う
    - ✅ 4.10. porter の再編の AC-21 の追加の確認 (porter の再編のフェーズ 1 のコミットの後に送り直し、cmk-lab1 と cmk-lab3 の 2 台間で行う。G8 までにコミットされなければ、検証機を維持している間に行う) (2026-12-24 に、porter 349d8a9 を、`max_payload` を省略した既定の設定で確かめ、2 経路の 3 場面を含む 16 場面がすべて合格)
    - ✅ 4.11. 結果の記録先への反映 (Q-015、Q-022、Q-028 の回答に従う。`app/cplat/docs/account-session-manual-verification.md` と `app/cplat/docs/service-systemd-manual-verification.md` の「結果の記録」の節を含む) と、見つかった不具合の所管の案件の残課題への記録
    - ✅ 4.12. 検証環境の維持の確認 (作成物と削除に要る情報が、リポジトリの外の一覧に記録されていることの確認。削除は、ユーザーが時期を決めた時点で一覧に基づいて行い、報告する)
    - ✅ 4.13. 簡易 ADR (`lightadr.md`) の最終確認
    - ✅ 4.14. 残課題一覧 (`261220-lab-vm-verification-backlog.md`) の再構築と整理
- ✅ 5. 成果物の承認の受付 (第 3 ゲート)
    - ✅ 5.1. 成果物・検証結果・残課題の提示 (`Save-VM` と復元の結果を対話でも報告する)
    - ✅ 5.2. 成果物の承認の受付 (第 3 ゲート・終了処理)

## 対象と参照資料

対象成果物: 検証機での確認の実施と、その手順と結果の記録 (この案件の文書、対策元の残課題一覧、進行中の各案件の全体管理文書、既存の 2 つの手順書 (`app/cplat/docs/account-session-manual-verification.md`、`app/cplat/docs/service-systemd-manual-verification.md`) の「結果の記録」の節。手順書の新設と、手順の追記と変更は行いません)。検証機の中の準備 (ソースの送付、ビルド、ユーザー、チェックポイント) と、棚卸しの BL-013 で原因が特定できた場合の cplat のコンソールの修正 (LADR-015) を含みます。

今回の対象範囲: ユーザーが Hyper-V に用意した 4 台の検証機 (Linux 2 台、Windows 2 台) で、複数のホストや実際の OS の環境が要る残件を消化するための、項目の選定、順序、受入の解釈、準備、結果の記録。この案件は、棚卸しの BL-013 の修正を除き、製品のコードを変えません。確認で見つかったほかの製品の不具合は、所管の案件の残課題に送ります。

書き込み可能な検討文書: この文書、検討用 Markdown (`261220-lab-vm-verification-discussion.md`)、簡易 ADR (`261220-lab-vm-verification-lightadr.md`)、残課題一覧 (`261220-lab-vm-verification-backlog.md`、必要時・対策元過去分を含む)

参照資料と版 (2026-12-20 時点の作業ツリー):

- [推進計画の最終仕様](261211-remaining-backlog-plan-design.md) と [簡易 ADR](261211-remaining-backlog-plan-lightadr.md) (LADR-012: 検証機の操作の方法)
- [棚卸しの残課題一覧](261203-past-backlog-inventory-backlog.md) (BL-002、BL-003、BL-007、BL-010、BL-013、BL-014)
- [長いパスの全体管理文書](../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-overview.md) と [最終仕様](../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-design.md) (段階 11、検証機での確認の表)
- [アカウントとセッションの残課題一覧](../../../../cplat/docs/prompts/current/261130-cplat-account-session-backlog.md) (BL-002)、[最終仕様](../../../../cplat/docs/prompts/current/261130-cplat-account-session-design.md) (W0 の P1 から P9)、[実機検証手順](../../../../cplat/docs/account-session-manual-verification.md) (M1 から M9)
- [systemd の実機確認の残課題一覧](../../../../cplat/docs/prompts/current/261205-systemd-live-verification-backlog.md) (BL-001 から BL-004) と [手順書](../../../../cplat/docs/service-systemd-manual-verification.md) (S2、S5 の (4)、結果の記録)
- [時計の型の残課題一覧](../../../../cplat/docs/prompts/current/261201-clock-time-types-followup-backlog.md) (BL-001)
- [時間判定のテストの不安定の残課題一覧](../../../../cplat/docs/prompts/current/261220-cplat-timing-test-flakes-backlog.md) (BL-001)
- [porter の棚卸しの残課題一覧](../../../../porter/docs/prompts/current/261203-past-backlog-inventory-backlog.md) (BL-001、BL-005)、[porter の再編の最終仕様](../../../../porter/docs/prompts/current/261219-porter-service-reorganization-design.md) (AC-04、AC-20 から AC-23、AC-27) と [全体管理文書](../../../../porter/docs/prompts/current/261219-porter-service-reorganization-overview.md) (4.1)
- [testfw の署名のメモリの残課題一覧](../../../../../framework/testfw/docs/prompts/current/261211-testfw-signature-memory-backlog.md) (BL-002、BL-003)
- [makefw の prepare.mk](../../../../../framework/makefw/makefiles/prepare.mk) (`CONFIG` と `MSVC_CRT` の既定)
- [porter の相互接続試験の手順](../../../../porter/docs/interop-test.md) (前提: Windows の Python と同じ機械の WSL)、[porter のフロー制御の最終仕様](../../../../porter/docs/prompts/past/261121-porter-flow-control-refine-design.md) (受入条件 5 と 6。porter の BL-005 の確認の内容)
- 検証機の構成 (ユーザーの提示): 検討用 Markdown の冒頭の表。機械と共有の名前は、正本の文書とコードに残しません。

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | [Q-001](261220-lab-vm-verification-discussion.md#q-001-検証機で前倒しして消化する推進計画の案件の範囲)、[Q-015](261220-lab-vm-verification-discussion.md#q-015-結果の記録先と案件の構成) |
| 範囲・境界 | 確認済み | [Q-001](261220-lab-vm-verification-discussion.md#q-001-検証機で前倒しして消化する推進計画の案件の範囲)、[Q-009](261220-lab-vm-verification-discussion.md#q-009-ドメインのアカウントの確認-p3-の扱い)、[Q-011](261220-lab-vm-verification-discussion.md#q-011-時計の休止の確認の範囲)、[Q-022](261220-lab-vm-verification-discussion.md#q-022-手順書の新設と追記)、[Q-023](261220-lab-vm-verification-discussion.md#q-023-棚卸しの-bl-013-の確認の目標) (BL-013 の修正の例外)、[Q-028](261220-lab-vm-verification-discussion.md#q-028-既存の手順書の結果の記録への記載) (既存の手順書の「結果の記録」の節だけを変える)、[Q-029](261220-lab-vm-verification-discussion.md#q-029-棚卸しの-bl-013-で原因が特定できない場合の扱い) |
| 入力・根拠 | 確認済み | [Q-004](261220-lab-vm-verification-discussion.md#q-004-検証機へ送るソースの版)、[Q-005](261220-lab-vm-verification-discussion.md#q-005-ビルドの置き場所)、[Q-017](261220-lab-vm-verification-discussion.md#q-017-評価版の検証機への-build-tools-の導入) |
| 整合性・依存関係 | 確認済み | [Q-003](261220-lab-vm-verification-discussion.md#q-003-検証機の操作の方法)、[Q-008](261220-lab-vm-verification-discussion.md#q-008-長いパスの段階-11-の検証機)、[Q-012](261220-lab-vm-verification-discussion.md#q-012-porter-の-ac-21-の-2-台間の確認の環境)、[Q-015](261220-lab-vm-verification-discussion.md#q-015-結果の記録先と案件の構成)。[Q-022](261220-lab-vm-verification-discussion.md#q-022-手順書の新設と追記) の回答 (手順を手順書に残さない) と [Q-028](261220-lab-vm-verification-discussion.md#q-028-既存の手順書の結果の記録への記載) の回答 (結果を手順書の「結果の記録」にも書く) は、手順と結果の区別で整合することを Q-028 の Assessment で確認した。推進計画、長いパスの案件、対策元の残課題一覧への記録は作業 WBS の 1.5 で行う |
| 実現性・例外 | 確認済み | [Q-005](261220-lab-vm-verification-discussion.md#q-005-ビルドの置き場所) (対話の指示による持ち込みの許容を含む)、[Q-006](261220-lab-vm-verification-discussion.md#q-006-チェックポイントの運用) (対話の指示による検証機の維持を含む)、[Q-007](261220-lab-vm-verification-discussion.md#q-007-uac-の確認画面の扱い)、[Q-010](261220-lab-vm-verification-discussion.md#q-010-ゲストの中の休止の扱い)、[Q-014](261220-lab-vm-verification-discussion.md#q-014-実施の順序)、[Q-017](261220-lab-vm-verification-discussion.md#q-017-評価版の検証機への-build-tools-の導入)、[Q-018](261220-lab-vm-verification-discussion.md#q-018-q-001-の-b-で加えた項目の実施の位置)、[Q-019](261220-lab-vm-verification-discussion.md#q-019-停止の時間の測定を仮想-nic-で完了とするか)、[Q-021](261220-lab-vm-verification-discussion.md#q-021-停止の時間の測定を常設のテストにするか) は解決済み。[Q-024](261220-lab-vm-verification-discussion.md#q-024-相互接続試験のスクリプトを実行する環境) (Windows のホストと WSL で実行) と [Q-026](261220-lab-vm-verification-discussion.md#q-026-firewall-の確認画面への応答) (確認画面への応答と受信の許可) も解決済み。BL-013 の修正の流れは [Q-023](261220-lab-vm-verification-discussion.md#q-023-棚卸しの-bl-013-の確認の目標) の回答 (LADR-015) |
| 受入条件・検証 | 確認済み | [Q-002](261220-lab-vm-verification-discussion.md#q-002-同じ物理ホストの-vm-を独立したホストとみなすか)、[Q-012](261220-lab-vm-verification-discussion.md#q-012-porter-の-ac-21-の-2-台間の確認の環境)、[Q-013](261220-lab-vm-verification-discussion.md#q-013-時間判定の不安定の閉じる条件への算入)、[Q-016](261220-lab-vm-verification-discussion.md#q-016-save-vm-と復元を休止の確認に使う場合の合否の基準)、[Q-020](261220-lab-vm-verification-discussion.md#q-020-停止の時間の合格の基準)、[Q-022](261220-lab-vm-verification-discussion.md#q-022-手順書の新設と追記)、[Q-025](261220-lab-vm-verification-discussion.md#q-025-相互接続試験の範囲)、[Q-027](261220-lab-vm-verification-discussion.md#q-027-porter-の再編の-ac-21-の追加の確認の時期と版)、[Q-023](261220-lab-vm-verification-discussion.md#q-023-棚卸しの-bl-013-の確認の目標)、[Q-028](261220-lab-vm-verification-discussion.md#q-028-既存の手順書の結果の記録への記載) (結果の記録先)、[Q-029](261220-lab-vm-verification-discussion.md#q-029-棚卸しの-bl-013-で原因が特定できない場合の扱い) (BL-013 の閉じる条件) |

## 質問一覧

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261220-lab-vm-verification-discussion.md#q-001-検証機で前倒しして消化する推進計画の案件の範囲) | 検証機で前倒しして消化する推進計画の案件の範囲 | 解決済み | Q-014、Q-015 | [LADR-001](261220-lab-vm-verification-lightadr.md#ladr-001-検証機で前倒しして消化する範囲) |
| [Q-002](261220-lab-vm-verification-discussion.md#q-002-同じ物理ホストの-vm-を独立したホストとみなすか) | 同じ物理ホストの VM を独立したホストとみなすか | 解決済み | Q-012 | [LADR-007](261220-lab-vm-verification-lightadr.md#ladr-007-同じ物理ホストの-vm-の扱い) |
| [Q-003](261220-lab-vm-verification-discussion.md#q-003-検証機の操作の方法) | 検証機の操作の方法 | 解決済み | Q-007 | [LADR-003](261220-lab-vm-verification-lightadr.md#ladr-003-検証機の操作の方法) |
| [Q-004](261220-lab-vm-verification-discussion.md#q-004-検証機へ送るソースの版) | 検証機へ送るソースの版 | 解決済み | Q-005 | [LADR-004](261220-lab-vm-verification-lightadr.md#ladr-004-検証機へ送るソースの版とビルドの置き場所) |
| [Q-005](261220-lab-vm-verification-discussion.md#q-005-ビルドの置き場所) | ビルドの置き場所 (対話の指示による持ち込みの許容を含む) | 解決済み | Q-004、Q-013 | [LADR-004](261220-lab-vm-verification-lightadr.md#ladr-004-検証機へ送るソースの版とビルドの置き場所) |
| [Q-006](261220-lab-vm-verification-discussion.md#q-006-チェックポイントの運用) | チェックポイントの運用 (対話の指示による検証機の維持を含む) | 解決済み | Q-014、Q-021 | [LADR-005](261220-lab-vm-verification-lightadr.md#ladr-005-チェックポイントの運用と検証機の維持) |
| [Q-007](261220-lab-vm-verification-discussion.md#q-007-uac-の確認画面の扱い) | UAC の確認画面の扱い | 解決済み | Q-003、Q-008 | [LADR-006](261220-lab-vm-verification-lightadr.md#ladr-006-uac-の確認画面の扱い) |
| [Q-008](261220-lab-vm-verification-discussion.md#q-008-長いパスの段階-11-の検証機) | 長いパスの段階 11 の検証機 | 解決済み | Q-007 | [LADR-008](261220-lab-vm-verification-lightadr.md#ladr-008-長いパスの段階-11-の検証機) |
| [Q-009](261220-lab-vm-verification-discussion.md#q-009-ドメインのアカウントの確認-p3-の扱い) | ドメインのアカウントの確認 P3 の扱い | 解決済み | なし | [LADR-009](261220-lab-vm-verification-lightadr.md#ladr-009-ドメインのアカウントの確認-p3-の扱い) |
| [Q-010](261220-lab-vm-verification-discussion.md#q-010-ゲストの中の休止の扱い) | ゲストの中の休止の扱い | 解決済み | Q-011 | [LADR-010](261220-lab-vm-verification-lightadr.md#ladr-010-休止の確認の方法と範囲) |
| [Q-011](261220-lab-vm-verification-discussion.md#q-011-時計の休止の確認の範囲) | 時計の休止の確認の範囲 | 解決済み | Q-010 | [LADR-010](261220-lab-vm-verification-lightadr.md#ladr-010-休止の確認の方法と範囲) |
| [Q-012](261220-lab-vm-verification-discussion.md#q-012-porter-の-ac-21-の-2-台間の確認の環境) | porter の AC-21 の 2 台間の確認の環境 | 解決済み | Q-002、Q-027 | [LADR-011](261220-lab-vm-verification-lightadr.md#ladr-011-porter-の-ac-21-の-2-台間の確認の環境) |
| [Q-013](261220-lab-vm-verification-discussion.md#q-013-時間判定の不安定の閉じる条件への算入) | 時間判定の不安定の閉じる条件への算入 | 解決済み | Q-005 | [LADR-012](261220-lab-vm-verification-lightadr.md#ladr-012-時間判定の不安定の閉じる条件への算入) |
| [Q-014](261220-lab-vm-verification-discussion.md#q-014-実施の順序) | 実施の順序 | 解決済み | Q-001、Q-006 | [LADR-013](261220-lab-vm-verification-lightadr.md#ladr-013-実施の順序) |
| [Q-015](261220-lab-vm-verification-discussion.md#q-015-結果の記録先と案件の構成) | 結果の記録先と案件の構成 | 解決済み | Q-001 | [LADR-002](261220-lab-vm-verification-lightadr.md#ladr-002-案件の構成と結果の記録先) |
| [Q-016](261220-lab-vm-verification-discussion.md#q-016-save-vm-と復元を休止の確認に使う場合の合否の基準) | Save-VM と復元を休止の確認に使う場合の合否の基準 | 解決済み | Q-010、Q-011 | [LADR-010](261220-lab-vm-verification-lightadr.md#ladr-010-休止の確認の方法と範囲) |
| [Q-017](261220-lab-vm-verification-discussion.md#q-017-評価版の検証機への-build-tools-の導入) | 評価版の検証機への Build Tools の導入 | 解決済み | Q-005、Q-013 | [LADR-004](261220-lab-vm-verification-lightadr.md#ladr-004-検証機へ送るソースの版とビルドの置き場所) |
| [Q-018](261220-lab-vm-verification-discussion.md#q-018-q-001-の-b-で加えた項目の実施の位置) | Q-001 の B で加えた項目の実施の位置 | 解決済み | Q-001、Q-014、Q-024 | [LADR-013](261220-lab-vm-verification-lightadr.md#ladr-013-実施の順序) |
| [Q-019](261220-lab-vm-verification-discussion.md#q-019-停止の時間の測定を仮想-nic-で完了とするか) | 停止の時間の測定を仮想 NIC で完了とするか | 解決済み | Q-001、Q-002 | [LADR-014](261220-lab-vm-verification-lightadr.md#ladr-014-負荷下での停止の時間の測定) |
| [Q-020](261220-lab-vm-verification-discussion.md#q-020-停止の時間の合格の基準) | 停止の時間の合格の基準 | 解決済み | Q-019 | [LADR-014](261220-lab-vm-verification-lightadr.md#ladr-014-負荷下での停止の時間の測定) |
| [Q-021](261220-lab-vm-verification-discussion.md#q-021-停止の時間の測定を常設のテストにするか) | 停止の時間の測定を常設のテストにするか | 解決済み | Q-015、Q-006、Q-025 | [LADR-014](261220-lab-vm-verification-lightadr.md#ladr-014-負荷下での停止の時間の測定)、[LADR-005](261220-lab-vm-verification-lightadr.md#ladr-005-チェックポイントの運用と検証機の維持) |
| [Q-022](261220-lab-vm-verification-discussion.md#q-022-手順書の新設と追記) | 手順書の新設と追記 | 解決済み | Q-015、Q-028 | [LADR-002](261220-lab-vm-verification-lightadr.md#ladr-002-案件の構成と結果の記録先) |
| [Q-023](261220-lab-vm-verification-discussion.md#q-023-棚卸しの-bl-013-の確認の目標) | 棚卸しの BL-013 の確認の目標 | 解決済み | Q-007、Q-015、Q-029 | [LADR-002](261220-lab-vm-verification-lightadr.md#ladr-002-案件の構成と結果の記録先)、[LADR-015](261220-lab-vm-verification-lightadr.md#ladr-015-棚卸しの-bl-013-の調査と修正) |
| [Q-024](261220-lab-vm-verification-discussion.md#q-024-相互接続試験のスクリプトを実行する環境) | 相互接続試験のスクリプトを実行する環境 | 解決済み | Q-001、Q-018、Q-025 | [LADR-013](261220-lab-vm-verification-lightadr.md#ladr-013-実施の順序)、[LADR-016](261220-lab-vm-verification-lightadr.md#ladr-016-相互接続試験の環境と範囲) |
| [Q-025](261220-lab-vm-verification-discussion.md#q-025-相互接続試験の範囲) | 相互接続試験の範囲 | 解決済み | Q-021、Q-024 | [LADR-016](261220-lab-vm-verification-lightadr.md#ladr-016-相互接続試験の環境と範囲)、[LADR-014](261220-lab-vm-verification-lightadr.md#ladr-014-負荷下での停止の時間の測定) |
| [Q-026](261220-lab-vm-verification-discussion.md#q-026-firewall-の確認画面への応答) | Firewall の確認画面への応答 | 解決済み | Q-003、Q-006、Q-014 | [LADR-017](261220-lab-vm-verification-lightadr.md#ladr-017-firewall-の確認画面への応答) |
| [Q-027](261220-lab-vm-verification-discussion.md#q-027-porter-の再編の-ac-21-の追加の確認の時期と版) | porter の再編の AC-21 の追加の確認の時期と版 | 解決済み | Q-004、Q-012、Q-018 | [LADR-011](261220-lab-vm-verification-lightadr.md#ladr-011-porter-の-ac-21-の-2-台間の確認の環境)、[LADR-013](261220-lab-vm-verification-lightadr.md#ladr-013-実施の順序) |
| [Q-028](261220-lab-vm-verification-discussion.md#q-028-既存の手順書の結果の記録への記載) | 既存の手順書の結果の記録への記載 | 解決済み | Q-015、Q-022 | [LADR-002](261220-lab-vm-verification-lightadr.md#ladr-002-案件の構成と結果の記録先) |
| [Q-029](261220-lab-vm-verification-discussion.md#q-029-棚卸しの-bl-013-で原因が特定できない場合の扱い) | 棚卸しの BL-013 で原因が特定できない場合の扱い | 解決済み | Q-023 | [LADR-015](261220-lab-vm-verification-lightadr.md#ladr-015-棚卸しの-bl-013-の調査と修正) |
| [Q-030](261220-lab-vm-verification-discussion.md#q-030-linux-の検証機のディスクの容量) | Linux の検証機のディスクの容量 | 解決済み | G0 の準備 | LADR-018 |
| [Q-031](261220-lab-vm-verification-discussion.md#q-031-g1-の後の基準のチェックポイント) | G1 の後の基準のチェックポイント | 解決済み | [Q-030](261220-lab-vm-verification-discussion.md#q-030-linux-の検証機のディスクの容量) | LADR-019 |
| [Q-032](261220-lab-vm-verification-discussion.md#q-032-コンソールの再接続の修正の方法) | コンソールの再接続の修正の方法 | 解決済み | なし | LADR-020 |
| [Q-033](261220-lab-vm-verification-discussion.md#q-033-名前からの識別子の取得の不具合の扱い) | 名前からの識別子の取得の不具合の扱い | 解決済み | [Q-032](261220-lab-vm-verification-discussion.md#q-032-コンソールの再接続の修正の方法) | LADR-021 |
| [Q-034](261220-lab-vm-verification-discussion.md#q-034-コンソールの再接続の修正の付け替えの方法) | コンソールの再接続の修正の付け替えの方法 | 解決済み | [Q-032](261220-lab-vm-verification-discussion.md#q-032-コンソールの再接続の修正の方法) | LADR-020 |
| [Q-035](261220-lab-vm-verification-discussion.md#q-035-system-などの名前からの識別子の種別) | SYSTEM などの名前からの識別子の種別 | 解決済み | [Q-033](261220-lab-vm-verification-discussion.md#q-033-名前からの識別子の取得の不具合の扱い) | LADR-021 |
| [Q-036](261220-lab-vm-verification-discussion.md#q-036-別の管理者での昇格の出力パイプの不具合の扱い) | 別の管理者での昇格の出力パイプの不具合の扱い | 解決済み | [Q-033](261220-lab-vm-verification-discussion.md#q-033-名前からの識別子の取得の不具合の扱い) | LADR-022 |
| [Q-037](261220-lab-vm-verification-discussion.md#q-037-g6-で-1-回に送るメッセージの件数) | G6 で 1 回に送るメッセージの件数 | 解決済み | なし | LADR-023 |
| [Q-038](261220-lab-vm-verification-discussion.md#q-038-tcp-の停止のデッドロックを停止の時間の測定の前に直すか) | TCP の停止のデッドロックを、停止の時間の測定の前に直すか | 解決済み | [Q-036](261220-lab-vm-verification-discussion.md#q-036-別の管理者での昇格の出力パイプの不具合の扱い) | LADR-024 |
| [Q-039](261220-lab-vm-verification-discussion.md#q-039-停止の時間の測定でメモリの残留を確かめる道具) | 停止の時間の測定で、メモリの残留を確かめる道具 | 解決済み | Q-038 | LADR-025 |
| [Q-040](261220-lab-vm-verification-discussion.md#q-040-tcp-の送信側の異常終了を停止の時間の測定の前に直すか) | TCP の送信側の異常終了を、停止の時間の測定の前に直すか | 解決済み | Q-038 | LADR-024 |
| [Q-041](261220-lab-vm-verification-discussion.md#q-041-先頭の経路がつながらない-tcp-でデータを送れない不具合の扱い) | 先頭の経路がつながらない TCP でデータを送れない不具合の扱い | 解決済み | Q-040 | LADR-024 |
| [Q-042](261220-lab-vm-verification-discussion.md#q-042-停止の時間の測定の残留の判定と-bl-003-の完了) | 停止の時間の測定の残留の判定と BL-003 の完了 | 解決済み | Q-020、Q-039 | LADR-026 |

## 対象成果物と合意版

最終仕様の設計書: `261220-lab-vm-verification-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 版 5 (2026-12-20 18:08)

最終仕様の合意版 (第 2 ゲート): 2026-12-20 18:39 に Tetsuo Honda が承認 (対話の発言「3 つの最終仕様を承認」)

更新予定の成果物: 検証機での確認の結果の記録 (この案件の全体管理文書の「反映と検証の記録」)、既存の手順書の「結果の記録」の節 (`app/cplat/docs/account-session-manual-verification.md` の W14 の M1 から M3、M5 から M9、`app/cplat/docs/service-systemd-manual-verification.md` の S2 の systemd 252 での観察)、対策元の残課題一覧の状態と継続作業の経緯、進行中の案件 (長いパス、時間判定のテストの不安定、porter の再編) の全体管理文書の「反映と検証の記録」、この案件の残課題一覧 (`261220-lab-vm-verification-backlog.md`、必要時)。棚卸しの BL-013 の原因が特定できた場合に限り、`app/cplat/prod/libsrc/cplat/console/` のソース、`console.h`、同じディレクトリの `README.md`、その単体テスト (修正の方法は原因が分かった時点で確かめる)。そのほかの製品のコードとテスト、手順書の手順は変更しない

受入条件: 最終仕様の「受入条件」。要約は、各項目の合否と観察した値の記録、共通の記録の項目、2 つの手順書の「結果の記録」の節だけの変更、未確認の項目の機材待ちへの残置、不具合の所管の案件への記録、コンソールの再接続の修正を除き製品のコードとテストに差分がないこと、BL-013 の閉じ方、対策元の状態と経緯の一致、作成物の一覧、第 3 ゲートでの `Save-VM` の結果の報告

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-20 16:42 | 案件の開始 | 全体管理文書と検討用 Markdown (版 1、Q-001 から Q-015) を作成。対策元の文書の更新は、Q-015 の回答の後に行う |
| 2026-12-20 16:56 | 版 1 の回答の確認 | 検討用 Markdown で Q-001 から Q-015 の回答を確認し、解決済みとして記録。Q-001 と Q-010 は推奨と異なる回答。簡易 ADR (`261220-lab-vm-verification-lightadr.md`) を作成 |
| 2026-12-20 17:00 | 対話での回答の受領 | Q-017 の回答を対話の発言で受領し、解決済みとして記録 (LADR-004) |
| 2026-12-20 17:02 | 対策元の残課題一覧の更新 | Q-015 の A に従い、Q-001 の B の範囲の対策元の残課題一覧の状態を検討中にし、下流文書と継続作業の経緯を追記 (作業 WBS の 1.5) |
| 2026-12-20 17:02 | 版 2 の提示 | 検討用 Markdown の版 2 (Q-016 から Q-018 を追記) を提示。Q-016 と Q-018 の回答待ち |
| 2026-12-20 17:05 | 確認項目の追加 | 版 2 に Q-019 から Q-021 (全体の棚卸しの BL-003 の着手前の確認事項) を追記。対策元が着手前の確認を求めているため |
| 2026-12-20 17:20 | 版 2 の回答の確認 | 検討用 Markdown で Q-016、Q-018 から Q-021 の回答 (いずれも推奨の A) を確認し、解決済みとして記録。Q-016 の補足 (第 3 ゲートで `Save-VM` の結果を対話でも報告) と Q-021 の補足 (検証機をしばらく維持する可能性) を照合。簡易 ADR の LADR-010 と LADR-013 を補足し、LADR-014 を新設 |
| 2026-12-20 17:21 | 対話での指示の受領 | 検証機の維持とチェックポイントの作成、作成と削除の情報の永続化 (Q-006 の History、LADR-005 を変更) と、メモリの量のためにビルドが難しい場合の実行ファイルの持ち込みの許容 (Q-005 の History、LADR-004 を補足) を記録 |
| 2026-12-20 17:29 | 版 3 の提示 | 対策元の資料との照合で、回答から一意に決まらない点が見つかったため、Q-022 から Q-026 と Q-027 を追記 (手順書の新設、棚卸しの BL-013 の目標、相互接続試験の環境と範囲、Firewall の確認画面への応答、porter の再編の AC-21 の追加の確認の時期と版)。第 1 ゲートは、これらの回答の後に判定する |
| 2026-12-20 17:49 | 版 3 の回答の確認と版 4 の提示 | 検討用 Markdown で Q-022 から Q-027 の回答を確認。Q-022 (D: 手順書を作らず、手順を案件の文書に記録して past に保持) と Q-024 から Q-027 (推奨の A) を解決済みとし、Q-023 (C: この案件で修正を試みる) は原因が特定できない場合の扱いが一意に決まらないため未解決とした。簡易 ADR の LADR-002、LADR-011、LADR-013、LADR-014 を変更・補足し、LADR-015 から LADR-017 を新設。Q-022 と Q-015 の回答の食い違い (既存の手順書の「結果の記録」) と、Q-023 の補足の範囲を確かめる Q-028 と Q-029 を追記 (版 4)。第 1 ゲートは通過せず、これらの回答の後に判定する |
| 2026-12-20 17:57 | 検討用 Markdown の冒頭の前提の更新 | ユーザーの指示 (「「4 台は検証の後にすべて削除」は、「ユーザーの指示があった場合に削除。そのための情報はメモリに保持」へ、また、検証機の IP アドレスの範囲は現在接続できている状態を正として。」) に従い、削除の条件と、NIC2 のアドレスの範囲 (4 台で確かめた現在の状態) を書き換えた |
| 2026-12-20 18:06 | 版 4 の回答の確認 | 検討用 Markdown で Q-028 (B。補足「やったことは残していいだろう。」) と Q-029 (推奨の A) の回答を確認し、Q-023、Q-028、Q-029 を解決済みとした。Q-022 の回答との関係は Q-028 の Assessment で整理した (手順は手順書に残さず、結果は既存の手順書の「結果の記録」の節にも書く)。簡易 ADR の LADR-002 と LADR-015 を変更・補足 (版 5) |
| 2026-12-20 18:08 | 対策元の文書の更新 | 推進計画の簡易 ADR (LADR-004、LADR-012)、長いパスの案件の簡易 ADR (LADR-010)、systemd の実機確認の残課題一覧 (BL-003、BL-004)、棚卸しの残課題一覧 (BL-013) の経緯に、この案件での決定を追記 (作業 WBS の 1.5) |
| 2026-12-20 18:08 | 第 1 ゲートの通過 | 全 29 問が解決済みで、6 観点がすべて確認済み、簡易 ADR が回答と一致することを確認し、検討用 Markdown の版 5 を合意版として記録。最終仕様の作成に進む |
| 2026-12-20 18:09 | 最終仕様の作成 | 最終仕様 (`261220-lab-vm-verification-design.md`) を作成し、第 2 ゲートの承認を依頼 |
| 2026-12-20 18:39 | 第 2 ゲートの通過 | ユーザーが対話で最終仕様を承認 (「3 つの最終仕様を承認」)。作業 4 に着手する |
| 2026-12-20 19:16 | G0 の cmk-lab3 の準備の完了 | cmk-lab3 に Visual Studio 2026 Build Tools 18.13.2 (MSVC 14.52.37025、Windows SDK 10.0.26100) と devbin-win を導入し、リポジトリを復元した。依存先の app、testfw、mock_cplat をビルドし、fileIdTest が 13/13 で成功、警告 0。MSVC はホスト (14.50) と CI (14.44) と異なる版で、結果には版を記録する。Defender の設定は変えていない。基準のチェックポイント 02-build-env を Windows 側のセッションに依頼した。cmk-lab1 は OL9 の既定の Python 3.9 ではリポジトリが動かないため、Python 3.12 を優先させてビルドをやり直している |
| 2026-12-20 23:07 | G0 の停止と検討用 Markdown の版 6 | cmk-lab1 のルートの make が /home (48.5 GB) の空きがなくなって止まった (app/cplat だけで 46 GB)。容量の確保の方法を Q-030 で確認する |
| 2026-12-20 23:22 | Q-030 の回答と G0 の再開 | Q-030 は A (推奨)。仮想ディスクを 400 GB に広げる (LADR-018)。G0 を再開し、拡張を c-mod-sub-win に依頼する |
| 2026-12-21 00:45 | cmk-lab1 のルートの make の再開 | /home を 321 GB に広げて再開したルートの make は、app/calc.net で dotnet が見つからずに止まった (ほかの app はビルド済み、/home の使用は 145 GB)。CI のイメージと同じ dotnet-sdk-10.0 (10.0.116) を入れて、ルートの make を再開した |
| 2026-12-21 03:42 | cmk-lab1 のチェックポイントの作成 | ユーザーの許可を得て、Windows 側のセッションが cmk-lab1 に運用の種類のチェックポイント 02-build-env を作成した (ルートの make の成功と dotnet-sdk-10.0 の導入の後。cmk-lab1 のチェックポイントはこれだけ)。cmk-lab2 は、ルートの make の完了後に作る |
| 2026-12-21 03:49 | cmk-lab2 のルートの make の成功 | 00:59 に始めた cmk-lab2 (OL9.9) のルートの make が成功した (rc=0、内容のある .warn なし)。Windows 側のセッションに、cmk-lab2 のチェックポイント 02-build-env の作成を頼んだ |
| 2026-12-21 03:50 | cmk-lab2 のチェックポイントの作成 | Windows 側のセッションが、cmk-lab2 に運用の種類のチェックポイント 02-build-env を作成した (cmk-lab2 のチェックポイントはこれだけ)。02-build-env は cmk-lab1、cmk-lab2、cmk-lab3 にあり、cmk-lab4 は 01-os-installed だけ |
| 2026-12-21 03:52 | cmk-lab4 の VC++ 再頒布可能パッケージの導入 | Windows 側のセッションが、cmk-lab4 に VC++ 再頒布可能パッケージ (x64) 14.52.37025 を導入した (Microsoft の固定リンクから入手し、署名は有効、終了コード 0、再起動なし)。cmk-lab3 の MSVC 14.52.37025 と同じ版。続けて、cmk-lab3 の成果物を cmk-lab4 の同じパスへ複製し、起動を確かめる |
| 2026-12-21 04:49 | G0 の手順 4 の cmk-lab4 への複製 | Windows 側のセッションが、cmk-lab3 の C:\cmk\c-modernization-kit (ルート 007ca73a、18,495 ファイル、13.08 GiB) を cmk-lab4 の同じパスへ複製した (tar と PowerShell Direct、約 55 分、途中のファイルは消去済み)。ビルド環境のない cmk-lab4 で、fileIdTest.exe を直接起動して 13/13 が成功 (終了コード 0)。porter の実行ファイルは動かしていない |
| 2026-12-21 04:49 | G0 の手順 5 と 6 の Linux 分 | cmk-lab1 と cmk-lab2 に、手順書のとおり検証用のユーザー cplatv1 (補助グループ cplatvgrp、パスワードなし) を作った。構成は両台とも 8 CPU、OL9.9 (カーネル 5.14.0-741.37.1)、メモリは cmk-lab1 が 3,863 MB、cmk-lab2 が 4,083 MB、休止の状態は freeze と mem (mem_sleep は s2idle)。Windows の 2 台の分を Windows 側のセッションに頼んだ |
| 2026-12-21 04:50 | G0 の手順 5 と 6 の Windows 分 | Windows 側のセッションが、cmk-lab3 と cmk-lab4 に手順書のとおり cplatv1 と cplatv2 を作った (4 つとも新規)。ホスト側の構成は 4 台とも第 2 世代、8 CPU、起動時のメモリ 8,192 MB、動的メモリ (最小は Linux が 2,048 MB、Windows が 4,096 MB、最大 16,384 MB)。Windows の 2 台は Windows 11 Enterprise LTSC 評価版 (ビルド 26100.9457) で、`powercfg /a` に使える休止の状態がない。最終仕様の「休止の状態を使えない OS は機材待ちに残す」のとおり、Windows のゲストの中の休止は機材待ちとし、`Save-VM` と復元の観察だけを行う。cmk-lab1 から cmk-lab3 の 02-build-env はユーザーの作成より前の状態のため、復元した場合はユーザーを作り直す。cmk-lab4 の 02-build-env を頼んだ |
| 2026-12-21 04:51 | G0 の完了 | Windows 側のセッションが cmk-lab4 にチェックポイント 02-build-env を作成した (04:50:49。01-os-installed も残す)。4 台に基準のチェックポイントがそろい、G0 の合格の条件を確認した。cmk-lab2 は、成果物の複製ではなく VM の中でルートの make を行った (実行に要るパッケージを導入済みのため)。G1 に着手する |
| 2026-12-21 08:26 | G1 の除外範囲 (testfw の BL-002) の確認 | Windows 側のセッションが cmk-lab3 で確かめた。管理者が追加した除外範囲の番号への bind は、127.0.0.1 と 0.0.0.0 のどちらでも成功し、testfw の払い出しも避けなかった。範囲は削除済みで、検証機に残したものはない。結果を testfw の対策元の BL-002 に記録した。cmk-lab3 の作業ツリーをルート c0c00d77 に更新し、porter のビルドは mock_openssl と mock_zlib の不足で 1 回目が失敗したため、作り直している (テストの実行ファイルは起動していない) |
| 2026-12-21 11:57 | G1 の porter のビルドと cmk-lab4 への複製の完了 | Windows 側のセッションが、cmk-lab3 で mock_openssl と mock_zlib を作ってから make -C app/porter をやり直し、成功した (1,309 秒、警告 0 件、内容のある .warn なし、テストの実行ファイルは未起動)。作業ツリーを cmk-lab4 へ差分で複製し (約 2.9 時間)、2 台のファイルの名前、大きさ、更新日時が一致した。Firewall の規則は変えていない。確認画面の観察 (testfw の BL-003) の日時をユーザーと相談する |
| 2026-12-21 12:36 | G1 の確認画面の観察の開始 | ユーザーがいまから立ち会えると答えたため、Windows 側のセッションに cmk-lab3、続いて cmk-lab4 での観察を依頼した。確認画面は対話のデスクトップにだけ出るため、テストを対話のセッションで起動するよう求めた |
| 2026-12-21 17:38 | G1 の完了 | Windows 側のセッションが、cmk-lab3 と cmk-lab4 で確認画面を観察した (両方で表示され、既定のまま Allow で規則が Block から Allow に変わった)。結果を「反映と検証の記録」と testfw の対策元の BL-003 に記録した。Allow で変わった規則は、G2 の終了の基準のチェックポイントへの復元で戻るため、そのまま残す。G2 に進む |
| 2026-12-21 17:40 | G2 の着手前の確認と検討用 Markdown の版 8 | Windows 側のセッションから、基準のチェックポイント 02-build-env が G1 の準備より前の状態だと指摘があった。G2 以降の基準を Q-031 で確認する。G2 は回答を待って始める |
| 2026-12-21 17:42 | Q-031 の回答 | ユーザーが対話で A を選んだ。G1 で作られた規則を消してから、cmk-lab3 と cmk-lab4 で 03-g1-built を作り、以後の基準にする (LADR-019)。Windows 側のセッションに G2 の開始を伝えた |
| 2026-12-21 19:44 | G2 の完了 | Windows 側のセッションが、cmk-lab3 と cmk-lab4 で長いパスの段階 11 を確かめた。識別子の 2 関数の不具合が見つかり、長いパスの案件として直して、検証機で再確認した。設定と共有を戻し、2 台を 03-g1-built へ復元した。結果は長いパスの案件の全体管理文書の「反映と検証の記録」に記録した。G3 と G4 に進む |
| 2026-12-21 20:38 | G3 の開始と G4 の S2 | Windows 側のセッションが cmk-lab3 の作業ツリーを更新してビルドした。G3 の復元先として 04-g3-built を作るよう回答した (LADR-019 と同じ考え方)。G4 の画面での操作は、ユーザーが立ち会いの時刻を後で知らせる (対話の回答)。画面の要らない S2 を cmk-lab1 で実施し、「反映と検証の記録」に記録した。SELinux の気付きを残課題一覧の BL-003 に記録した |
| 2026-12-21 20:42 | G4 の Save-VM の観察 | Windows 側のセッションが cmk-lab1 の Save-VM と復元を行い、インヒビター ロックが保持され、PrepareForSleep が届かないことを確かめた。「反映と検証の記録」に記録した。G3 では、コンソールの再接続 (BL-013) が既存のコンソールで再現し、Windows 側のセッションが証拠を集めている |
| 2026-12-21 20:49 | G3 の中断と検討用 Markdown の版 9 | Windows 側のセッションが、コンソールの再接続 (BL-013) を 3 種の出力先で再現し、原因 (FreeConsole() の後に CRT の fd が持つ閉じ済みのハンドルの値を _close() で閉じ直す) を特定した。最終仕様のとおり G3 を中断し、修正の方法を Q-032 で確認する。G3 の残りの項目 (W0、W14、BL-007、BL-010、BL-014、SCM) は回答の後に再開する |
| 2026-12-21 22:57 | Q-032 の回答 | ユーザーが対話で A を選んだ。FreeConsole() の前に NUL へ付け替える修正を行う (LADR-020)。修正と単体テストを委譲する |
| 2026-12-21 23:07 | G3 の途中経過と検討用 Markdown の版 10 | BL-014 と BL-007 は期待どおり。W14 の準備中に、Windows の cplat_account_lookup_name() が常に失敗する不具合が見つかった。所管の残課題一覧に BL-004 として記録し、この案件で直すかを Q-033 で確認する |
| 2026-12-21 23:08 | Q-033 の回答 | ユーザーが対話で A を選んだ。名前からの識別子の取得の不具合をこの案件で直し、W14 の 3 項目をやり直す (LADR-021) |
| 2026-12-21 23:13 | 2 つの修正の push | コンソールの再接続 (app/cplat 19a49fca。agy が実装し、Linux の console のテスト 19 件が成功、行と分岐の網羅 100%、内容のある .warn なし) と、名前からの識別子の取得 (app/cplat a7c21d6c。まとめ役が実装) を push し、CI (実行 50819354568) を起動した。Windows 側のセッションに、ホストのテストと cmk-lab3 での反復と W14 の 3 項目のやり直しを頼んだ |
| 2026-12-21 23:32 | 修正の確認の結果と検討用 Markdown の版 11 | 名前からの識別子の取得の修正は、ホストの accountWindowsTest の 39 件と cmk-lab3 の M1、M2 で合格した。コンソールの再接続の修正は、ホストで 6 件が失敗し、反復の失敗も減らなかった (原因は、昇格したプロセスの FreeConsole() が最初の標準ハンドルの値を閉じ、_dup2() の NUL が同じ値に入るため)。付け替えの方法を Q-034 で、LocalSystem の whoami の往復が FAIL になる件を Q-035 で確認する |
| 2026-12-22 06:07 | Q-034 と Q-035 の回答 | ユーザーが対話でどちらも A を選んだ。コンソールの付け替えの手段を変え (LADR-020)、SYSTEM などの 3 つの識別子をユーザーとして扱う (LADR-021) |
| 2026-12-22 06:57 | コンソールの修正の完了と G4 の確認の終了 | コンソールの再接続の修正の作り直し (app/cplat 5f13808c) が、反復 300 回で失敗 0 回になった。ユーザーが立ち会い、cmk-lab1 で P8、P9、M8、M9、実際のサスペンドを確かめ、シャットダウンの取り消しも確かめた。結果と気付きを「反映と検証の記録」と各残課題一覧に記録した。G3 のユーザーの操作を、Windows 側のセッションが始める |
| 2026-12-22 07:17 | G3 のユーザーの操作の終了と検討用 Markdown の版 12 | W14 の M3、M5、M6、M7、M9、W0 の P6 (一般ユーザー)、P7、SCM の確認が合格した。別の管理者での昇格 (BL-010) だけが不合格で、原因 (パイプのアクセス制御の不足) を特定した。扱いを Q-036 で確認する。cmk-lab3 は、判断が決まるまで復元しない |
| 2026-12-22 07:20 | Q-036 の回答と修正 | ユーザーが対話で A を選んだ (LADR-022)。パイプのアクセス制御を直し、Windows 側のセッションにテストと手順 7、8 のやり直しの準備を頼む。BL-010 の手順 2 の「別のウインドウが出ない」は、ユーザーが覚えていないため、やり直しの際に確かめる |
| 2026-12-22 07:30 | G3 と G4 の終了 | 別の管理者での昇格の修正の後のやり直しが合格し、G3 のすべての項目を終えた。結果を手順書、対策元の残課題一覧、「反映と検証の記録」に記録した。cmk-lab1 と cmk-lab3 の復元を頼み、G5 (時計の休止) の準備に進む |
| 2026-12-22 08:39 | G5 の終了 | cmk-lab1 と cmk-lab3 で、4 種類の有限待機が休止の時間を除いて待つことを確かめた。Windows の複数回の休止だけは、ゲストの復帰の失敗で不成立。結果を「反映と検証の記録」に記録した。G6 の準備に進む |
| 2026-12-22 09:02 | G6 の準備と検討用 Markdown の版 13 | Opus 5.6 medium が、G6 の手順、設定、実行と集計のスクリプトを作り、WSL のループバックで動くことを確かめた。送信者は cmk-lab1、受信者は残りの 3 台に分ける。合否に使う件数を Q-037 で確認する。使う porter の版は、フェーズ 3 の修正をコミットした後の版とする |
| 2026-12-22 09:06 | Q-037 の回答 | ユーザーが対話で A を選んだ。G6 の合否は 1 回 100,000 件で判定し、10,000 件は参考とする (LADR-023)。測定は、porter のフェーズ 3 の修正をコミットした版を検証機に送ってから行う |
| 2026-12-22 10:53 | 修正を含む CI の成功 | コンソールの再接続、名前からの識別子の取得、サービスの実行ユーザーの扱いの修正を含む CI (実行 50904315865) が、すべてのジョブで成功した。別の管理者での昇格の修正 (app/cplat 5f42b0bd) は、次の CI で確かめる。G6 は、Linux の 2 台で送付、受信の許可、マルチキャストの到達を確かめ、Windows の 2 台の準備を待っている |
| 2026-12-22 12:26 | G6 の終了 | 4 台での `multicast` の測定は、2 つの条件とも不合格だった。Linux の受信者の受信バッファーのあふれが原因であることを、上限を広げた測定で確かめた。見直しを porter の残課題 BL-013 に起票した。残りは G8 と G7 |
| 2026-12-22 12:41 | G8 の相互接続試験 | Windows のホストと WSL の間の 12 組み合わせがすべて成功した。両方向とフロー制御を残課題一覧の BL-005 に起票した。G8 の残りの停止の時間の測定は、プログラムを準備中 |
| 2026-12-22 13:05 | G8 の準備と検討用 Markdown の版 14 | Opus 5.6 medium が、停止の時間の測定のプログラムと手順 (26 場面) を作った。準備の試行で、複数経路の TCP の `potr_service_close()` のデッドロックなど 4 件の不具合が見つかり、porter の棚卸しの残課題一覧の BL-014 から BL-017 に記録した。測定の前に直すかを Q-038、メモリの残留を見る道具を Q-039 で確認する |
| 2026-12-22 14:00 | G7 の開始 | G8 の停止の時間の測定が Q-038 と Q-039 の回答を待つため、ほかの重い作業のない時間帯を使い、G7 (cmk-lab3 での cplat の全体テスト) を先に始めた |
| 2026-12-22 18:15 | G7 の結果 | cmk-lab3 で cplat の全体テストを 8 並列で実行し、2,970 件のうち 6 件が失敗した。すべて ETW のセッションのテストで、検証機のユーザーに権限 (`Performance Log Users`) がないためだった。BL-001 の 2 件は再発しなかった。権限を加えて、このディレクトリだけをやり直す |
| 2026-12-22 18:21 | G7 の完了 | cmk-lab3 で、権限を加えた昇格なしのプロセスから `etwSessionIntegrationTest` だけをやり直し、9 件すべてが成功した。`accountLsaTest` の 22 件も、`PrintTo()` を加えた版で警告なしに成功した |
| 2026-12-22 19:29 | Q-038 と Q-039 の回答と検討用 Markdown の版 15 | どちらも A。TCP の停止の 2 件 (porter の棚卸しの BL-014 と BL-015) をこの案件で直してから測り、メモリの残留は valgrind で見る (LADR-024、LADR-025)。修正を Opus 5.6 xhigh に依頼した。ASan の記載は、valgrind で問題がないことを確かめた後に改める |
| 2026-12-22 20:39 | TCP の停止の 2 件の修正と検討用 Markdown の版 16 | Opus 5.6 xhigh が BL-014 と BL-015 を直し、関係する 410 件のテストと、修正の前後の再現の確認が成功した。2 経路の送信しながらの close は、修正の後の 5,334 回で止まらなかった。以前からある別の不具合 4 件を porter の棚卸しの残課題一覧の BL-018 から BL-021 に記録し、異常終了 (BL-018) を測定の前に直すかを Q-040 で確認する |
| 2026-12-22 20:48 | Q-040 の回答と検討用 Markdown の版 17 | A。異常終了 (BL-018) もこの案件で直してから測る (LADR-024)。BL-014 と BL-015 の修正は porter d6b9ab8 でコミットし、Windows での確認を依頼した。BL-018 の修正を、同じ担当 (Opus 5.6 xhigh) に依頼した |
| 2026-12-22 22:01 | TCP の停止の修正の Windows での確認 | cmk-lab3 で porter d6b9ab8 をビルドし、変更した 5 つのディレクトリの 92 件 (うち 1 件は Windows では対象外) と、閉じるテストの 10 回の繰り返しがすべて成功した。警告はなく、BL-018 の異常終了は、2 経路の送信側を 242 回閉じた範囲では起きなかった。2 経路の結合テストが Windows で動いていないことが分かり、porter の棚卸しの残課題一覧の BL-022 に記録した |
| 2026-12-22 22:36 | 異常終了の修正の受領と検討用 Markdown の版 18 | Opus 5.6 xhigh が BL-018 を直し、関係する 17 ディレクトリの 637 件が成功した。再現の条件での異常終了は、修正の前が 3,309 回で 21 回、修正の後が 5,760 回で 0 回だった。別の不具合 (先頭の経路がつながらない TCP でデータを送れない) が見つかり、BL-023 に記録し、扱いを Q-041 で確認する |
| 2026-12-22 22:40 | Q-041 の回答と検討用 Markdown の版 19 | A。先頭の経路がつながらない TCP でデータを送れない不具合 (BL-023) も、この案件で直す (LADR-024)。停止の時間の測定を先に行う |
| 2026-12-22 22:57 | 異常終了の修正のコミットと停止の時間の測定の開始 | BL-018 の修正を porter be90767 でコミットした (まとめ役が 6 つのディレクトリの 243 件を再実行して成功)。この版 (ルート 853fc696) で、4 台の検証機での停止の時間の測定を Opus 5.6 medium に依頼した |
| 2026-12-23 02:06 | 異常終了の修正の CI の失敗 | CI 51075547325 で、BL-018 の修正に伴うテストの直し漏れ (`potrFlowControlTest` の 2 件) が見つかった。担当の実行でも失敗していたが、報告が誤っており、まとめ役も変更したディレクトリしか確かめていなかった。製品の不具合ではない。同じ担当に、BL-023 とあわせて直すよう依頼した |
| 2026-12-23 02:46 | 停止の時間の測定の終了と検討用 Markdown の版 20 | 期限の超過は最大 4.6 ms で、戻らない close と異常終了は 0。Windows の残留の判定と BL-003 の完了を Q-042 で確認する。ASan の記載を valgrind に改めた (LADR-025)。接続が切れた後の close の戻り値を porter の棚卸しの残課題一覧の BL-024 に記録した |
| 2026-12-23 03:16 | Q-042 の回答、G8 の完了と検討用 Markdown の版 21 | A。停止の時間の測定の結果で、全体の棚卸しの BL-003 を完了とした (LADR-026)。残る作業は、BL-023 の修正と、porter の再編の追加の確認 (4.10) 以降 |
| 2026-12-23 06:09 | BL-023 の修正とテストの直し | Opus 5.6 xhigh が、先頭の経路がつながらない TCP でデータを送れない不具合 (BL-023) と、CI で失敗した `potrFlowControlTest` の 2 件を直した。まとめ役が、影響するディレクトリの結果をすべて集計し、残りのディレクトリも実行して、porter の Linux のテストのすべてのディレクトリで失敗 0 を確かめた。Windows での確認と、関係する停止の場面の確かめ直しが残る |
| 2026-12-23 08:44 | BL-018 と BL-023 の修正の Windows での確認 | cmk-lab3 でルート 7b08cda2 (porter e51c0a8) をビルドし、18 のディレクトリの 698 件 (うち 1 件は Windows では対象外) が成功した。結合テストの 10 回の繰り返しでも、失敗、停止、異常終了はなかった。CI で失敗した `potrFlowControlTest` の 168 件も成功した。続けて、TCP の停止の場面の確かめ直しを Opus 5.6 medium に依頼した |
| 2026-12-23 10:46 | BL-018 と BL-023 の修正の CI | CI 51170591528 (ルート 7b08cda2) の 25 のジョブがすべて成功した。前回失敗した `potrFlowControlTest` も成功し、警告の成果物はない。注釈は、公開サイトの成果物が 1 GB を超える既知の 1 件だけ |
| 2026-12-23 10:47 | BL-023 の修正の後の停止の場面の確かめ直し | cmk-lab1 と cmk-lab3 で、porter e51c0a8 の TCP の停止を 2,300 回測った。期限の超過は最大 5.2 ミリ秒 (許容 100 ミリ秒) で、戻らない close、異常終了、残留はなく、合格とした。先頭の経路だけがつながらない場面では、80 回すべてで全データが届いた。一方で、届かないデータがあるのに `POTR_OK` を返す既知の問題 (porter の棚卸しの残課題一覧の BL-024) が 214 回起き、重要度を高に改めた。まとめ役が、元のデータから回数と超過を数え直して一致を確かめた。検証機の設定は元に戻した |
| 2026-12-24 06:58 | porter の再編の追加の確認 (4.10) の完了 | cmk-lab1 と cmk-lab3 で、porter 349d8a9 の `unicast_raw_group` の 16 場面 (2 経路の 3 場面を含む) がすべて合格した。12 月 22 日に欠落した 5,000 バイトのメッセージも、既定の設定で全件届いた。詳細は porter の再編の案件に記録した。検証機は、cplat の Windows の MTU の修正の確認に続けて使う |
| 2026-12-24 08:02 | 結果の記録先への反映 (4.11) の完了と、検証環境の一覧の確認 (4.12) の開始 | 手順書に手順がある項目 (W14 の M1、M2、M3、M5 から M9、S2) の結果は、2 つの手順書の「結果の記録」にすでにあった。案件の文書と照合し、再実施の日、修正の後の版で確かめたこと、SELinux のラベルの変更などを 5 行に補った。経緯に出てくる不具合は、所管の案件の残課題か修正のコミットに記録されていることを確かめた。`accountLsaLogonFailureTest` の `PrintTo()` は cplat 10a74f34 で直っていたため、文字列の大きさの案件の残課題の BL-002 を対応済みにした。2026-12-21 08:26 の porter の 1 回目のビルドの失敗 (mock_openssl と mock_zlib の不足) は、依存先の app のモックを作る前に `app/porter` だけを make したためで、`app` の make は依存の順に作るため、不具合とはしない。検証環境の一覧は、チェックポイントの名前などを確かめて補う |
| 2026-12-24 08:03 | 検証環境の維持の確認 (4.12) の完了 | 4 台のチェックポイントが計 8 個で、一時的なものが残っていないことを、Windows 側のセッションが読み取りだけで確かめた。リポジトリの外の一覧に、チェックポイントの名前、確認に使った一式の場所、パスワードを含む複製の場所、大きさを加えた。検証機は、ユーザーが削除の時期を決めるまで維持する |
| 2026-12-24 08:03 | 簡易 ADR の最終確認 (4.13) と残課題の整理 (4.14) の完了 | 26 件の決定を最終仕様と照合し、porter の再編の Q-148 で変わった LADR-011 (AC-21 の判定に使う場面) だけを直した。残課題は 5 件で、どれも未着手のまま残す。2026-12-24 に見つけた porter の再送の問題と Windows の MTU の問題は、porter の再編の案件に記録した (後者は修正済み)。残りは成果物の承認 (第 3 ゲート) だけで、ほかの案件とまとめて求める |
| 2026-12-26 15:31 | 成果物の承認 (第 3 ゲート) | ユーザーが対話で「成果を承認します。」と回答し、24 件をまとめて承認した。案件を完了とした |

## 反映と検証の記録

作業後の対応箇所、検証結果、未完了項目を記録します。

### 検証機の事前準備 (環境だけ。2026-12-20 17:27 の時点、まとめ役の報告)

第 2 ゲートの前に、検証機の中の環境の準備だけを進めています。リポジトリの成果物は変えていません。作業 WBS の 4.1 は、第 2 ゲートの承認の後に、この準備の結果を確かめて進めます。

- **ソースの送付**: コミット済みの版 (ルート `007ca73a`) の bundle を作り、cmk-lab1 で復元しました。大きいリポジトリは浅い履歴で、入れ子のサブモジュール `framework/testfw/gtest` を加えました。復元の後に `git submodule init` と `absorbgitdirs` を行いました。
- **パッケージ**: cmk-lab1 に開発の道具 (ビルドに要るパッケージ)、cmk-lab2 に実行に要るパッケージを導入しました。
- **ビルド**: cmk-lab1 で全体の `make` を実行中です。
- **Windows のビルド環境**: cmk-lab3 で、別のエージェントが Visual Studio の Build Tools と Windows の道具を導入中です。
- **チェックポイント**: 最初のチェックポイント `01-os-installed` を cmk-lab1、cmk-lab2、cmk-lab4 で作成中です。cmk-lab3 は Build Tools の導入の後に作ります。
- **作成物と削除の情報**: リポジトリの外 (Claude Code のメモリと、WSL の作業ディレクトリの後片付けの一覧) に記録しています。

### G1 管理者が追加した除外範囲 (testfw の BL-002)

- **実施**: 2026-12-21、cmk-lab3 (Windows 11 Enterprise LTSC 評価版、ビルド 26100.9457)。Windows 側のセッションが、PowerShell Direct で、昇格した管理者として行いました。
- **手順**:
    1. `netsh int ipv4 show excludedportrange protocol=tcp` と `protocol=udp` で、追加前の範囲が 0 件であることと、29000〜29009 を使うエンドポイントがないことを確かめました。
    2. `netsh int ipv4 add excludedportrange protocol=tcp startport=29000 numberofports=10` と、`protocol=udp` の同じ範囲を追加しました (どちらも `Ok.`)。
    3. 追加後の表示で、TCP と UDP の両方に `29000  29009  *` の行が出ることを確かめました。
    4. `System.Net.Sockets.Socket.Bind` (listen なし) で、28999、29000、29009、29010 の各番号に、TCP と UDP、`127.0.0.1` と `0.0.0.0` の組み合わせで bind しました。
    5. testfw の `testPort.cc` と `testPort_windows.cc` を `cl /utf-8 /W4` で確認用のプログラムにリンクし (警告 0 件)、`probe_port` と `allocate_from` を呼びました。払い出しの記録は専用の一時ディレクトリに置きました。
    6. 追加した範囲を `netsh int ipv4 delete excludedportrange` で削除し、表示が追加前と同じ 0 件に戻ったことを確かめました。確認用のプログラムも削除しました。
- **結果**:
    - bind は 16 通りすべてで成功し (例外なし)、WSAEACCES (10013) になりませんでした。`0.0.0.0` への bind でも、除外範囲は検出できません。
    - `probe_port` は 28995〜29014 の 20 個をすべて AVAILABLE と判定しました。`allocate_from` は、除外範囲の番号を含めて払い出しました (20 個の払い出しで 29000〜29009 を含み、別の記録での 10 個の払い出しで 29000〜29005 を含む)。
    - 0.0.0.0 への bind の後も、Firewall の規則と確認画面は作られませんでした。
- **判定**: 観察の記録です。testfw の払い出しは、管理者が追加した除外範囲を避けません。対策 (除外範囲の一覧の取得) は、testfw の対策元の BL-002 に残しました。標準ユーザーでの bind は試していません。

### G1 最初の実行での Firewall の確認画面 (testfw の BL-003)

- **実施**: 2026-12-21、cmk-lab3 と cmk-lab4。Windows 側のセッションが準備し、ユーザーが VM のコンソールで画面を見て応答しました。
- **手順**:
    1. 起動前に、porter の実行ファイルの Firewall の規則が 0 件であることと、NIC のプロファイルを確かめました。cmk-lab3 の NIC2 は Public、cmk-lab4 の 2 つの NIC はどちらも Public でした。
    2. コンソールにログオンしている `cmk` の対話のセッションで、一時的なスケジュール タスク (対話のログオン、制限付きの権限) から、`porterSendRecvTest.exe --gtest_filter=porterSendRecvTest.n1_close_after_single_send_delivers_before_disconnect` を実行しました。このテストは、受信側の `porter-test.exe` を `0.0.0.0` で待ち受けさせます。cmk-lab4 はビルドの環境がないため、cmk-lab3 と同じ順で DLL の探索パスを加えてから起動しました。
    3. 確認画面が出たら写真を撮り、既定の選択のまま Allow で応答しました。
    4. 一時的なタスクと確認用のスクリプトを削除しました。
- **結果**:
    - 両方の検証機で、確認画面が出ました。タイトルは「Windows Security」、見出しは「Do you want to allow public and private networks to access this app?」、本文は「Windows Firewall has blocked some features of porter-test on all public and private networks.」です。アプリは porter-test、発行元は Unknown、パスは `C:\cmk\c-modernization-kit\app\porter\prod\cbin\porter-test.exe` です。ネットワークの種類の初期の選択は、Public だけでした。ボタンは Allow と Cancel です。
    - 確認画面が出た時点で、Windows が受信の規則 2 件 (TCP と UDP の「Query User」、表示名 porter-test、プロファイルは Public、動作は Block) を作りました。Allow の応答で、2 件の動作が Allow に変わりました。
    - テストは応答を待たずに成功しました (cmk-lab3 は 5,811 ms、cmk-lab4 は 4,147 ms)。Allow の応答で、UAC の確認は両方の検証機で出ませんでした (`ConsentPromptBehaviorAdmin` はどちらも 5)。
    - 待ち受けのアドレスとポートは、プロセスが短いため採取できませんでした。ソース上は `0.0.0.0` に結合します。
- **判定**: 観察の記録です。確認画面が出るため、対策 (テストの待ち受けのアドレスの見直し、または文書への記載) を testfw の対策元の BL-003 に残しました。

### G4 S2 の systemd 252 での観察 (systemd の BL-002)

- **環境**: cmk-lab1 (Oracle Linux Server 9.9、カーネル `5.14.0-741.37.1.el9_9.x86_64`、systemd 252 (`252-79.0.1.el9_9.1`)、SELinux は `Enforcing`)。app/cplat d51a6920 の `prod` を WSL から送って `prod/libsrc/cplat` を make し、手順書の付録の `svcverify.c` を一時ディレクトリでビルド (警告なし)。物理ホストで同時に動いた重い作業は、cmk-lab3 の G3 の準備のビルド。
- **結果**: systemd 239 と同じ結果 (一部不合格)。手順書の 4 つの判定ごとの観察した値は次のとおりです。
    - 停止までの時間: 起動は約 5.25 秒間隔で 5 回。最初の起動 (20:36:37.38) から約 26.2 秒 (20:37:03.62) で `Start request repeated too quickly.` が記録されて停止 (手順書の期待は約 20 秒)。
    - 起動の記録の数: 5 回 (`on_start returns 10`、`status=10/n/a`)。
    - `Result` の値: `exit-code` (`ActiveState=failed`、`NRestarts=5`)。`start-limit-hit` ではない。
    - 拒否と `reset-failed` の後の受け付け: 止まった状態の `systemctl start` は終了コード 1 で拒否され、起動の記録は 5 回のまま。`reset-failed` の後は受け付けられ、起動の記録が 6 回に増えた (同じ条件で失敗)。
- **気付き**: 1 回目は、SELinux のため systemd が `/tmp` の配下の実行ファイルを起動できず、`status=203/EXEC` になりました。`chcon -t bin_t` で実行ファイルのラベルを変えてやり直した結果が上の値です。この案件の残課題一覧の BL-003 に記録しました。
- **記録先**: systemd の実機検証手順の「結果の記録」、systemd の実機確認の残課題一覧の BL-002 (状態: 未着手。合否の指標の見直しは残る)。
- **後片付け**: unit の登録を解除し (`list-unit-files` は 0 件)、一時ディレクトリを削除しました。cmk-lab1 は、G4 の残りの項目の後に基準のチェックポイントへ復元します。

### G4 Save-VM と復元でのインヒビター ロック (systemd の BL-003)

- **環境**: cmk-lab1 (G4 の S2 と同じ)。手順書の付録の `svcverify.c` から作った `svcverify-normal` を `install` で登録し (実行ファイルは `/var/tmp` の配下、ラベルは `bin_t`)、`systemctl start` で起動しました。物理ホストで同時に動いた作業は、cmk-lab3 の G3 (コンソールの再接続の反復)。
- **手順**: 起動の後に `systemd-inhibit --list` で `sleep` と `shutdown` の `delay` ロックを確かめ、Windows 側のセッションが物理ホストで `Save-VM` (20:40:10 開始、20:40:15 完了、状態 Saved) と、60 秒の後に `Start-VM` (20:41:15 開始、20:41:21 完了、状態 Running) を行いました (時刻はホストの時計)。
- **結果**: 記録どおりでした。
    - `PrepareForSleep` と `PrepareForShutdown` は届きませんでした。サービスの journal に、ロックの解放や `Inhibit` の再実行の記録はありません (該当 0 件)。`on_event` の記録は、SSH のセッションの増減 (type=3、4) だけでした。
    - ロックはエラーなく保持されたままでした。復元の後も `systemd-inhibit --list` に同じ PID の `sleep` と `shutdown` の `delay` ロックが 2 件あり、サービスは `active`、`NRestarts=0`、メイン PID は不変でした。
    - ゲストのカーネルの記録は、保存の直前 (20:40:09) の次が復元の後 (20:41:23) で、休止の記録はありません。復元の後の chrony の `System time` は NTP との差 0 秒でした (時計の扱いの詳細は G5 で確かめます)。
- **後片付け**: サービスを停止して登録を解除し (`list-unit-files` は 0 件)、一時ディレクトリを削除しました。

### G4 セッションのイベントと、ログイン中のユーザーとしての GUI の起動 (W0 の P8、P9、W14 の M8、M9)

- **環境**: cmk-lab1 (G4 の S2 と同じ)。app/cplat d51a6920 の `prod`。ユーザーが仮想マシンの画面で操作しました (2026-12-22 06:40 から 06:46)。検証用のプログラムは `/var/tmp` の配下に置き、ラベルを `bin_t` にしました。
- **M9 と P8**: 合格。ロックの解除、仮想端末 3 への切り替え、cplatv1 のログインとログアウト、GNOME への復帰、ロック、解除の順に、対応するイベントが 1 行ずつ出ました。logind は `SessionNew`、`Active` と `LockedHint` の `PropertiesChanged`、`SessionRemoved` を出しました。`SessionRemoved` を受けた直後の `sd_session_get_uid()` は、毎回 `-ENXIO` (-6) で失敗しました。cplat は、ログオンの時点で記録したユーザーを `SESSION_LOGOFF` に載せるため、影響はありません。
- **M8 と P9 (Wayland)**: 合格。cplat が加える環境変数だけで `gnome-calculator` が画面に表示されました。
- **M8 と P9 (Xorg、GNOME Classic on Xorg)**: 合格 (変数を補った起動)。補わない場合は `cannot open display` で終わりました。logind の `Display` が空のためです。足りない変数は `DISPLAY` だけで、`XAUTHORITY` は不要でした。
- **気付き**: 手順書の付録のプログラムに `cplat_service_prepare_run()` の呼び出しがなく、M9 のサービスを開始できませんでした (この案件の残課題一覧の BL-004)。P9 の制約の文書への反映は、アカウントとセッションの残課題一覧の BL-005 に記録しました。

### G4 実際のサスペンドとシャットダウンの取り消し (systemd の BL-003)

- **環境と手順**: cmk-lab1。`svcverify-normal` をサービスとして動かし、`systemctl suspend` で s2idle に入れ、ユーザーが仮想マシンの画面でキーを押して復帰させました。RTC の時刻による復帰の予約は働きませんでした。
- **サスペンド (3 回目、約 26 秒)**: 合格。開始の通知 (06:55:16.198) の約 70 ミリ秒後に `systemd-sleep` が始まりました (遅延ロックの上限の 5 秒を待っていないため、ロックは解放済み)。終了の通知 (06:55:42.566) の直後に、サービスが `sleep` の `Inhibit` を呼び直し、`systemd-inhibit --list` に 2 つのロックが並びました。この回だけ、期限切れを避けるためウォッチドッグの期限を 600 秒にしました。
- **サスペンド (1 回目の約 143 秒、2 回目の約 31 秒)**: 復帰の直後に `Watchdog timeout (limit 30s)!` となり、サービスが `SIGABRT` で終了して再起動しました。サスペンドの間も `CLOCK_MONOTONIC` が進んだためです。systemd の実機確認の残課題一覧に BL-005 として記録しました。
- **シャットダウンの開始と取り消し**: 合格。別の遅延ロックを持たせて `systemctl poweroff` を実行し、待ちの 5 秒の間に `poweroff.target` を一時的に無効にして、logind に取り消させました。開始の通知の後、サービスの `shutdown` のロックだけがなくなり、取り消しの直後 (06:56:15.449) に `Inhibit` を呼び直して 2 つに戻りました。予約と取り消し (`shutdown` と `shutdown -c`) では、実行の時刻まで開始の通知が出ないため、この方法に替えました。
- **後片付け**: サービスの登録、一時的な設定、記録用のサービスを消しました。cmk-lab1 の基準のチェックポイントへの復元は、G3 の終了の後に Windows 側のセッションに頼みました。

### G3 コンソールの再接続、制御ハンドラー、一時ディレクトリ (棚卸しの BL-013、BL-007、BL-014)

- **環境**: cmk-lab3 (Windows 11 Enterprise LTSC の評価版、10.0.26100、ドメインの参加なし)。Windows 側のセッションの報告によります。
- **BL-013**: 修正の後、既存のコンソール、新規のコンソール、リダイレクトの 3 種 × 100 回で、呼び出しの失敗、0 以外の終了コード、表示の欠けがすべて 0 回でした (app/cplat 5f13808c)。表示まで確かめたのは `printf` と `cplat_console_write()` の標準出力で、標準エラー出力は戻り値の成功を確かめました。`_dup2()` を使った最初の修正 (19a49fca) は効果がありませんでした (67 から 72 回の失敗)。
- **BL-007**: `on_reload` の実行中 (20 秒) に送った `sc stop` は、完了まで処理されませんでした。状態は `RUNNING` のままで、`STOP_PENDING` の後に `RUNNING` は出ませんでした。
- **BL-014**: SYSTEM では、`SystemTemp` の設定のありとなしの両方で `GetTempPath2W` と同じ場所、SYSTEM 以外の昇格したプロセスでは利用者の一時ディレクトリでした。`GetTempPath2W` がない Windows の代替は確かめられません。
- **W0 の P1、P2、P4**: LocalSystem から、パスワードと S4U のトークンで、対象のセッションに別のユーザーのウィンドウを表示でき、S4U の `Network` のトークンでコンソールのプログラムを起動できました。`Batch` は、ログオンの権利がなく失敗しました (1385)。`notepad.exe` は、プロファイルと環境を読み込まずに起動すると約 3 秒で終了しました。
- **W0 の P5**: 再起動の直後の S4U では、別の機器の共有、DPAPI、EFS のすべてが失敗しました。パスワードのログオンの後は、DPAPI と EFS が成功し、別の機器の共有は失敗のままでした。
- **W0 の P6 (昇格した管理者)**: ログオン SID に `winsta0` と `default` へのアクセスを与えた場合だけ、子の出力を読めました。
- **W14 の M1 と M2**: 合格 (名前からの識別子の取得の修正 a7c21d6c と 82f4b567 の後)。
- **W0 の P6 (一般ユーザー)**: `CreateProcessWithLogonW` で起動した子の出力を、パイプから読めました。
- **W0 の P7**: `WTS_SESSION_LOGOFF` を受けた時点では、照会は成功しますが、ユーザー名とドメインは空でした (3 回とも)。
- **W0 の P3**: ドメインに参加した PC がないため、未確認です。
- **W14 の M3、M5、M6、M7、M9**: 合格。既定の UAC の設定で、標準ユーザー (cplatv2) と管理者 (cmk) が操作しました。観察した値は、手順書の「結果の記録」にあります。

### G3 SCM でのサービス基盤 API (systemd の BL-004)

- **登録**: 合格。`service-sample.exe` の `install` を UAC で承認し、自動起動、LocalSystem、シャットダウンの前の猶予 30,000 ミリ秒で登録されました。
- **起動と停止**: 合格。`sc start` で RUNNING (停止とシャットダウンの前の通知を受け付ける)、`sc stop` で STOPPED (終了コード 0)。
- **失敗時の動作**: `sc qfailure` は、再起動、遅延 5,000 ミリ秒、リセット 86,400 秒でした。実際に失敗させた再起動は試していません。
- **シャットダウンの前の通知**: 合格。仮想マシンのシャットダウンで通知を受け、同じ時刻に停止の処理を終え、再起動の後に自動で RUNNING になりました。猶予を使い切る場合は試していません。
- **登録の解除**: 合格。実行中のサービスを停止して削除し、登録は残りませんでした。

### G3 別のアカウントでの昇格の出力パイプ (棚卸しの BL-010)

- **同じ管理者での昇格**: 合格。登録、解除とリダイレクト、UAC の取り消し、終了直前の 400 KiB の出力、DLL がない場合の診断を確かめました。UAC の確認画面のほかに、別のウインドウは出ませんでした (ユーザーの目視)。
- **別の管理者での昇格**: 最初は、UAC の認証の後に 2 回とも失敗しました。パイプのアクセス制御が、管理者に `FILE_READ_ATTRIBUTES` を許していないためです。修正 (app/cplat 5f42b0bd、LADR-022) の後は、登録と解除の両方が終了コード 0 で、出力を呼び出し元で受け取れました。ホストの elevatedProcessTest は 30 件が成功し、内容のある `.warn` はありません。アクセス制御の実測値は、管理者が 0x120196 (`FILE_GENERIC_WRITE` と `FILE_READ_ATTRIBUTES`) です。
- **プロセス ID の照合**: 一致しない接続は製品が拒否するため、接続の成功で確かめました。
- **後片付け**: 証跡をホストに取り出し、cmk-lab3 の復元を Windows 側のセッションに頼みました。

### G5 時計の休止 (時計の型の BL-001)

- **方法**: 確認用のプログラムで、`cplat_sleep()`、通知しない条件変数、ほかのスレッドが保持するロック、終わらないスレッドの join の 4 種類の待機を同時に始め、cplat の単調時計、OS の休止を除く時計と含む時計、UTC を記録しました。30 秒と 120 秒などの 2 つの待機を並べ、復帰の後に残り時間があるようにしました。4 種類の待機の判定は、どの条件でも同じでした。
- **許容誤差**: 休止なしの 30 秒を 5 回測り、休止の測定の前に「100 ミリ秒と、遅れの最大の 5 倍の大きいほう」で決めました。Linux は 100 ミリ秒 (遅れの最大 0.351 ミリ秒)、Windows は 160 ミリ秒 (31.779 ミリ秒) です。

Table: G5 の結果

| 条件 | cmk-lab3 (Windows 11 24H2、仮想 CPU 8、メモリ 8 GB) | cmk-lab1 (Oracle Linux 9.9、仮想 CPU 8) |
| --- | --- | --- |
| 休止なし | 合格 (5 回) | 合格 (5 回) |
| 短い休止 | 合格。OS が除いた時間は約 12.1 秒で、cplat も除いて待った | s2idle で約 10.8 秒停止。OS が除いた時間は 0 で、cplat は OS の時計のとおりに待った |
| 60 秒の休止 | 合格。OS が除いた時間は約 61.8 秒で、30 秒の待機は休止を除いて 30.007 秒で満了 | s2idle で約 61.0 秒停止。同上 |
| 複数回の休止 | 不成立 (2 回の試行とも、2 回目の復帰で Windows が異常終了) | s2idle で約 21.0 秒と約 23.3 秒停止。同上 |
| 時計を止める休止 (1 回) | 上の 2 行で確認 | 合格。約 4.5 秒と約 4.8 秒を除いて待った (遅れは 0.3 ミリ秒以下) |
| 時計を止める休止 (2 回) | - | 合格。約 5.4 秒と約 4.1 秒を除いて待った |
| `Save-VM` と復元 | 合格。保存の間 (約 67 秒) を OS は休止とみなさず、ゲストの時計は止まり、cplat は OS の時計のとおりに待った | 合格。同上 (約 68 秒) |

- **`Save-VM` と復元の間の時計**: 両方の OS で、保存の間は、休止を除く時計も含む時計も進みませんでした。UTC だけが、復元の後の時刻の同期で実時間に追い付きました。
- **Linux の s2idle**: cmk-lab1 では、休止の間も `CLOCK_MONOTONIC` が進みます。CPU のアイドル用のドライバー (`cpuidle` の `current_driver`) が `none` で、カーネルが時計を止める処理に入らないためと考えられます。このため、休止を除くことの証拠は、カーネルのハイバネーションの試験機能 (`pm_test` の `core`。セキュア ブートを一時的に無効にして使用) で取りました。試験の休止の長さは約 5 秒で固定されており、長くできませんでした。
- **Windows の休止**: 使える休止の状態がなかったため、cmk-lab3 の動的メモリを無効にし、`EnableHibernation` を有効にして、休止状態 (S4) を使いました。復帰は 7 回のうち 3 回失敗しました (停止コード 0x7E、例外 0xC0000005、カーネルの中の同じ位置)。cplat のプロセスの不具合ではなく、機材の制約として扱い、繰り返しませんでした。
- **復帰の方法**: Linux は、物理ホストから Hyper-V の WMI (`Msvm_Keyboard` の `TypeKey`) でキー入力を送り、4 回とも復帰しました。
- **物理ホストの負荷**: Windows の休止なしの測定の間の CPU の使用率は、平均 3.7%、最大 7% でした。ほかの条件では、連続しては測っていません。WSL では、porter のビルドとテストが断続的に動いていました。
- **版**: Windows はルート cbf84d2a、app/cplat 486a6501。Linux は app/cplat 486a6501 の `prod` を送ってビルドしました。
- **後片付け**: cmk-lab3 は設定を元へ戻し、04-g3-built を適用しました。cmk-lab1 の復元と、一時的なチェックポイントの削除は、Windows 側のセッションに頼みました。記録とプログラムは、リポジトリの外に保存しました。

### G6 複数のホスト (porter の棚卸しの BL-005)

- **構成**: 送信者は cmk-lab1 の 1 個。受信者は cmk-lab2 (Linux)、cmk-lab3 と cmk-lab4 (Windows 11 24H2) に、16 個 (6、5、5) と 32 個 (12、10、10) を分けました。遅い受信者は、16 個で 1 個 (cmk-lab2)、32 個で 3 個 (3 台に 1 個ずつ) です。検証機の間の専用のネットワーク (NIC2) を使いました。各検証機の仮想 CPU は 8 個です。
- **条件**: `porter-test` の連続送信 (待ち合わせなし)、1,000 バイト、`window_size` は既定の 64。遅い受信者は 1 件ごとに 5 ミリ秒の遅れと、容量 1 MiB。合否は 100,000 件で判定し、10,000 件は参考としました (LADR-023)。遅い受信者のいない構成といる構成を交互に、5 回ずつ測りました。
- **版**: porter 1b1e06f、app/cplat fe4ae9f2。
- **物理ホストの負荷**: 測定の間、WSL の負荷の平均は 0.1 から 1.4 で、ビルドやテストは止めていました。

Table: G6 の結果

| 測定 | 受信者 | 遅い受信者なし: 欠落のあった回 | 遅い受信者あり: 健全な受信者に欠落のあった回 | 処理件数の比 (中央値) | 判定 |
| --- | --- | --- | --- | --- | --- |
| 100,000 件 (判定) | 16 | 5 回のうち 5 回 | 5 回のうち 5 回 (1 回は制限の 300 秒で未完了) | 0.77 | 不合格 |
| 100,000 件 (判定) | 32 | 5 回のうち 5 回 | 5 回のうち 5 回 | 1.00 | 不合格 |
| 10,000 件 (参考) | 16 | 5 回のうち 4 回 | 5 回のうち 2 回 | 1.03 | - |
| 10,000 件 (参考) | 32 | 5 回のうち 1 回 | 5 回のうち 2 回 | 0.91 | - |
| 100,000 件、Linux の `net.core.rmem_max` を 8 MiB に変更 (原因の確認) | 16 | 3 回のうち 0 回 | 3 回のうち 0 回 | 1.02 | - |
| 同上 | 32 | 3 回のうち 0 回 | 3 回のうち 0 回 | 1.05 | - |

- **判定**: 受入条件 5 と 6 は、どちらも不合格です。欠落は、ほぼ Linux の受信者で起きました。原因は、Linux の既定の受信バッファーの上限が小さく、送信者が監視していない受信者の受信バッファーがあふれることです。上限を広げると、すべての回で欠落と切断がなくなりました。
- **極端に遅い回**: 遅い受信者のいる 16 個の 5 回目は、全体の送出が抑制され続け、送信に 334 秒かかりました。
- **起票**: 既定値と方式の見直しを、porter の棚卸しの残課題一覧の BL-013 に記録しました。
- **後片付け**: 4 台の受信の許可、送ったファイル、変更した `net.core.rmem_max` を元へ戻しました。記録とスクリプトは、リポジトリの外に保存しました。

### G8 相互接続試験のスクリプトの Windows での実行 (porter の棚卸しの BL-001)

- **環境と版**: Windows の物理ホストと、同じ機械の WSL (Oracle Linux 8.10)。ルート 986154df、porter 7292c82、app/cplat d135e5b8。ほかの負荷はほぼない状態でした (ホストの CPU 約 2%、WSL の負荷の平均 0.2 以下)。
- **手順**: Windows の Python で `app/porter/bin/interop_matrix.py` を、`--scenario basic`、既定の向き (`windows-to-wsl`) で 1 回実行しました。Firewall の規則は加えていません。
- **結果**: 合格。`psk` と `cert` のそれぞれで、`unicast`、`unicast_bidir`、`unicast_bidir_n1`、`tcp`、`tcp_bidir`、`multicast` の 12 組み合わせがすべて PASS でした (24 秒、終了コード 0)。`unicast_bidir` は逆向きの受信も成功しました。`cert/unicast` と `cert/multicast` は、鍵の確立の前の 1 回目の送信が未接続となり、1 秒後の 2 回目で届きました (手順書の判定の方法のとおり)。警告とエラーのトレースはありません。
- **起票**: 両方向とフロー制御のシナリオを、この案件の残課題一覧の BL-005 に記録しました。

### G8 負荷下での停止の時間 (全体の棚卸しの BL-003、2026-12-22 から 23)

- **環境と版**: Linux は cmk-lab1 (測る側) と cmk-lab2、Windows は cmk-lab3 (測る側)、N 対 1 のクライアントの一部に cmk-lab4。すべて Hyper-V の仮想 NIC。ルート 853fc696 (porter be90767)。
- **方法**: 公開 API だけを使う測定のプログラムを出荷するライブラリにリンクし、26 の場面を、帯域の条件 3 とおり (絞りなし、10 Mbit/s と 25 ms、1 Mbit/s と 100 ms) で 20 回ずつ測りました。`tcp_close_timeout` は 2 秒で、相手が読まない場面は 0 秒と 5 秒でも測りました。絞ったのは Linux の 1 つの NIC の送信だけです。
- **期限**: 超過の許容は、測定の前に決めた 100 ms です。

Table: 停止の時間の測定の結果

| 項目 | Linux | Windows |
| --- | --- | --- |
| TCP の期限の超過の最大 | 2.3 ms | 4.6 ms |
| 戻らない close、異常終了 | 0 回 | 0 回 |
| 期限に達したのに `POTR_OK` を返した回 | 0 回 | 0 回 |
| ハンドルとスレッドの残留 | 増加なし | 測り直しの後、増え続ける場面なし |
| メモリの残留 | 1 回あたり最大 3,188 バイト。valgrind の確定した漏れは 0 | `n1-stall` が 1 回あたり 4,151 バイト (基準 4,096) で要確認。ほかは測り直しの後に合格 |

- **回数**: 試しを除いて 8,250 回です。
- **Windows の残留の測り直し**: 最初の 20 回で、`tcp1-hold` のハンドルが 1 個増えて不合格、19 場面のメモリが要確認になりました。回数を 60 回から 600 回に増やし、ハンドルは増減を繰り返すだけで、増え続けないことを確かめました。判定の基準は変えていません。
- **製品の動作の観察**: 2 経路の TCP で、閉じる前に接続が切れる回が多くありました (既知の BL-016)。
- **含まれない条件**: 証明書方式の TCP の認証中に送信を呼んだ場合の close (BL-019)、両方の経路を絞った状態、実機の NIC。
- **後片付け**: 帯域の絞り、受信の許可、送ったファイルを消したことを確かめました。
