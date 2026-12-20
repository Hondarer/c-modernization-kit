<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-20 16:42:37 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53TUGH5Ji1XgS4Kgsn6
稼働 OS: Linux (WSL)
上流文書: `261211-remaining-backlog-plan-design.md` (推進計画)、`261203-past-backlog-inventory-backlog.md`、`../../../../cplat/docs/prompts/current/261130-cplat-account-session-backlog.md`、`../../../../cplat/docs/prompts/current/261205-systemd-live-verification-backlog.md`、`../../../../cplat/docs/prompts/current/261201-clock-time-types-followup-backlog.md`、`../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-overview.md`、`../../../../cplat/docs/prompts/current/261220-cplat-timing-test-flakes-backlog.md`、`../../../../porter/docs/prompts/current/261203-past-backlog-inventory-backlog.md`、`../../../../porter/docs/prompts/current/261219-porter-service-reorganization-overview.md`、`../../../../../framework/testfw/docs/prompts/current/261211-testfw-signature-memory-backlog.md` (削除あり)
下流文書: `261220-lab-vm-verification-discussion.md`、`261220-lab-vm-verification-lightadr.md`、`261220-lab-vm-verification-design.md`、`261220-lab-vm-verification-backlog.md` (未作成・削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。この文書と最新の検討用 Markdown、対象成果物の実態を照合し、作業 WBS の `← **CURRENT**` (並行待機時は `🔁️`) から再開します。
-->

# 261220 4 台の検証機での残件消化 全体管理

## 案件の識別

検討 ID: 261220-lab-vm-verification

検討用 Markdown の版: 1

状態: 検討中

## 作業 WBS と進捗管理

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる末端項目の末尾に `← **CURRENT**` を付けます。

- 🔁️ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件の調査と確認項目 ([Q-001](261220-lab-vm-verification-discussion.md#q-001-検証機で前倒しして消化する推進計画の案件の範囲) から [Q-015](261220-lab-vm-verification-discussion.md#q-015-結果の記録先と案件の構成)) の作成 (対策元の各文書の該当箇所を読み、候補の項目、確かめる内容、未確認の事実を洗い出した)
    - 🔁️ 1.2. ユーザー回答の受付と記録 (版 1 の Q-001 から Q-015) ← **CURRENT**
    - ⏸️ 1.3. 回答検証、簡易 ADR (`261220-lab-vm-verification-lightadr.md`) 反映、WBS 見直し
    - ⏸️ 1.4. 対策元の文書の更新 (Q-015 の回答に従い、対策元の残課題一覧の状態と下流文書、推進計画と各案件の簡易 ADR への変更の記録)
- ⏸️ 2. 前提合意と残懸念の解消 (第 1 ゲート: 自動通過)
    - ⏸️ 2.1. 全論点の未解決事項・質問の解消確認
    - ⏸️ 2.2. 方針確定・簡易 ADR 一致確認・合意版記録
- ⏸️ 3. 最終仕様 (`design.md`) の作成と承認の受付 (第 2 ゲート)
    - ⏸️ 3.1. 最終仕様 (`261220-lab-vm-verification-design.md`) の作成 (確かめる項目と合否の基準、検証機ごとの準備、順序、記録先、作成物の一覧と後片付け)
    - ⏸️ 3.2. 受入条件と整合性の確認
    - ⏸️ 3.3. 最終仕様の承認の受付 (第 2 ゲート)
- ⏸️ 4. 承認された最終仕様に従った作業の実施 (まとまりの記号は [Q-014](261220-lab-vm-verification-discussion.md#q-014-実施の順序) の表。順序は回答に従って並べ替える)
    - ⏸️ 4.1. G0: 検証機の準備 (作成物の一覧の作成、ソースの送付、ビルド環境の導入とビルド、検証用のユーザー、基準のチェックポイント)
    - ⏸️ 4.2. G1: testfw の BL-003 (最初の実行での Firewall の確認画面) と BL-002 (管理者が追加した除外範囲)
    - ⏸️ 4.3. G2: 長いパスの段階 11 (P04。porter の行は段階 8 の後)
    - ⏸️ 4.4. G3: Windows の管理者権限 (P15 の Windows の項目: F01 の BL-002 の W0 と W14、F06 の BL-004、F07 の BL-007、BL-010、BL-013、BL-014)
    - ⏸️ 4.5. G4: Linux のセッションとサスペンド (P15 の Linux の項目、F06 の BL-003)
    - ⏸️ 4.6. G5: 時計の休止 (F02 の BL-001)
    - ⏸️ 4.7. G6: 複数のホスト (F10 の BL-005)
    - ⏸️ 4.8. G7: cplat の全体テスト (時間判定のテストの不安定の BL-001)
    - ⏸️ 4.9. 結果の記録先への反映 (Q-015 の回答に従う) と、見つかった不具合の所管の案件の残課題への記録
    - ⏸️ 4.10. 検証環境の後片付け (作成物の一覧に基づく削除と報告)
    - ⏸️ 4.11. 簡易 ADR (`lightadr.md`) の最終確認
    - ⏸️ 4.12. 残課題一覧 (`261220-lab-vm-verification-backlog.md`) の再構築と整理
- ⏸️ 5. 成果物の承認の受付 (第 3 ゲート)
    - ⏸️ 5.1. 成果物・検証結果・残課題の提示
    - ⏸️ 5.2. 成果物の承認の受付 (第 3 ゲート・終了処理)

## 対象と参照資料

対象成果物: 検証機での確認の実施と、その結果の記録 (対策元の残課題一覧、進行中の各案件の全体管理文書、手順書の「結果の記録」。記録先は Q-015 で決めます)。検証機の中の準備 (ソースの送付、ビルド、ユーザー、チェックポイント) を含みます。

今回の対象範囲: ユーザーが Hyper-V に用意した 4 台の検証機 (Linux 2 台、Windows 2 台) で、複数のホストや実際の OS の環境が要る残件を消化するための、項目の選定、順序、受入の解釈、準備、結果の記録。この案件は製品のコードを変えません。確認で見つかった製品の不具合は、所管の案件の残課題に送ります。

書き込み可能な検討文書: この文書、検討用 Markdown (`261220-lab-vm-verification-discussion.md`)、簡易 ADR (`261220-lab-vm-verification-lightadr.md`)、残課題一覧 (`261220-lab-vm-verification-backlog.md`、必要時・対策元過去分を含む)

参照資料と版 (2026-12-20 時点の作業ツリー):

- [推進計画の最終仕様](261211-remaining-backlog-plan-design.md) と [簡易 ADR](261211-remaining-backlog-plan-lightadr.md) (LADR-012: 検証機の操作の方法)
- [棚卸しの残課題一覧](261203-past-backlog-inventory-backlog.md) (BL-002、BL-003、BL-007、BL-010、BL-013、BL-014)
- [長いパスの全体管理文書](../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-overview.md) と [最終仕様](../../../../cplat/docs/prompts/current/261213-windows-long-path-cplat-design.md) (段階 11、検証機での確認の表)
- [アカウントとセッションの残課題一覧](../../../../cplat/docs/prompts/current/261130-cplat-account-session-backlog.md) (BL-002)、[最終仕様](../../../../cplat/docs/prompts/current/261130-cplat-account-session-design.md) (W0 の P1 から P9)、[実機検証手順](../../../../cplat/docs/account-session-manual-verification.md) (M1 から M9)
- [systemd の実機確認の残課題一覧](../../../../cplat/docs/prompts/current/261205-systemd-live-verification-backlog.md) (BL-001 から BL-004) と [手順書](../../../../cplat/docs/service-systemd-manual-verification.md)
- [時計の型の残課題一覧](../../../../cplat/docs/prompts/current/261201-clock-time-types-followup-backlog.md) (BL-001)
- [時間判定のテストの不安定の残課題一覧](../../../../cplat/docs/prompts/current/261220-cplat-timing-test-flakes-backlog.md) (BL-001)
- [porter の棚卸しの残課題一覧](../../../../porter/docs/prompts/current/261203-past-backlog-inventory-backlog.md) (BL-005)、[porter の再編の最終仕様](../../../../porter/docs/prompts/current/261219-porter-service-reorganization-design.md) (AC-04、AC-20 から AC-23、AC-27) と [全体管理文書](../../../../porter/docs/prompts/current/261219-porter-service-reorganization-overview.md) (4.1)
- [testfw の署名のメモリの残課題一覧](../../../../../framework/testfw/docs/prompts/current/261211-testfw-signature-memory-backlog.md) (BL-002、BL-003)
- [makefw の prepare.mk](../../../../../framework/makefw/makefiles/prepare.mk) (`CONFIG` と `MSVC_CRT` の既定)
- 検証機の構成 (ユーザーの提示): 検討用 Markdown の冒頭の表。機械と共有の名前は、正本の文書とコードに残しません。

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 未解決 | [Q-001](261220-lab-vm-verification-discussion.md#q-001-検証機で前倒しして消化する推進計画の案件の範囲)、[Q-015](261220-lab-vm-verification-discussion.md#q-015-結果の記録先と案件の構成) |
| 範囲・境界 | 未解決 | [Q-001](261220-lab-vm-verification-discussion.md#q-001-検証機で前倒しして消化する推進計画の案件の範囲)、[Q-009](261220-lab-vm-verification-discussion.md#q-009-ドメインのアカウントの確認-p3-の扱い)、[Q-011](261220-lab-vm-verification-discussion.md#q-011-時計の休止の確認の範囲) |
| 入力・根拠 | 未解決 | [Q-004](261220-lab-vm-verification-discussion.md#q-004-検証機へ送るソースの版)、[Q-005](261220-lab-vm-verification-discussion.md#q-005-ビルドの置き場所) |
| 整合性・依存関係 | 未解決 | [Q-003](261220-lab-vm-verification-discussion.md#q-003-検証機の操作の方法)、[Q-008](261220-lab-vm-verification-discussion.md#q-008-長いパスの段階-11-の検証機)、[Q-012](261220-lab-vm-verification-discussion.md#q-012-porter-の-ac-21-の-2-台間の確認の環境)、[Q-015](261220-lab-vm-verification-discussion.md#q-015-結果の記録先と案件の構成) |
| 実現性・例外 | 未解決 | [Q-005](261220-lab-vm-verification-discussion.md#q-005-ビルドの置き場所)、[Q-006](261220-lab-vm-verification-discussion.md#q-006-チェックポイントの運用)、[Q-007](261220-lab-vm-verification-discussion.md#q-007-uac-の確認画面の扱い)、[Q-010](261220-lab-vm-verification-discussion.md#q-010-ゲストの中の休止の扱い)、[Q-014](261220-lab-vm-verification-discussion.md#q-014-実施の順序) |
| 受入条件・検証 | 未解決 | [Q-002](261220-lab-vm-verification-discussion.md#q-002-同じ物理ホストの-vm-を独立したホストとみなすか)、[Q-010](261220-lab-vm-verification-discussion.md#q-010-ゲストの中の休止の扱い)、[Q-012](261220-lab-vm-verification-discussion.md#q-012-porter-の-ac-21-の-2-台間の確認の環境)、[Q-013](261220-lab-vm-verification-discussion.md#q-013-時間判定の不安定の閉じる条件への算入) |

## 質問一覧

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261220-lab-vm-verification-discussion.md#q-001-検証機で前倒しして消化する推進計画の案件の範囲) | 検証機で前倒しして消化する推進計画の案件の範囲 | 未回答 | Q-014、Q-015 | 未反映 |
| [Q-002](261220-lab-vm-verification-discussion.md#q-002-同じ物理ホストの-vm-を独立したホストとみなすか) | 同じ物理ホストの VM を独立したホストとみなすか | 未回答 | Q-012 | 未反映 |
| [Q-003](261220-lab-vm-verification-discussion.md#q-003-検証機の操作の方法) | 検証機の操作の方法 | 未回答 | Q-007 | 未反映 |
| [Q-004](261220-lab-vm-verification-discussion.md#q-004-検証機へ送るソースの版) | 検証機へ送るソースの版 | 未回答 | Q-005 | 未反映 |
| [Q-005](261220-lab-vm-verification-discussion.md#q-005-ビルドの置き場所) | ビルドの置き場所 | 未回答 | Q-004、Q-013 | 未反映 |
| [Q-006](261220-lab-vm-verification-discussion.md#q-006-チェックポイントの運用) | チェックポイントの運用 | 未回答 | Q-014 | 未反映 |
| [Q-007](261220-lab-vm-verification-discussion.md#q-007-uac-の確認画面の扱い) | UAC の確認画面の扱い | 未回答 | Q-003、Q-008 | 未反映 |
| [Q-008](261220-lab-vm-verification-discussion.md#q-008-長いパスの段階-11-の検証機) | 長いパスの段階 11 の検証機 | 未回答 | Q-007 | 未反映 |
| [Q-009](261220-lab-vm-verification-discussion.md#q-009-ドメインのアカウントの確認-p3-の扱い) | ドメインのアカウントの確認 P3 の扱い | 未回答 | なし | 未反映 |
| [Q-010](261220-lab-vm-verification-discussion.md#q-010-ゲストの中の休止の扱い) | ゲストの中の休止の扱い | 未回答 | Q-011 | 未反映 |
| [Q-011](261220-lab-vm-verification-discussion.md#q-011-時計の休止の確認の範囲) | 時計の休止の確認の範囲 | 未回答 | Q-010 | 未反映 |
| [Q-012](261220-lab-vm-verification-discussion.md#q-012-porter-の-ac-21-の-2-台間の確認の環境) | porter の AC-21 の 2 台間の確認の環境 | 未回答 | Q-002 | 未反映 |
| [Q-013](261220-lab-vm-verification-discussion.md#q-013-時間判定の不安定の閉じる条件への算入) | 時間判定の不安定の閉じる条件への算入 | 未回答 | Q-005 | 未反映 |
| [Q-014](261220-lab-vm-verification-discussion.md#q-014-実施の順序) | 実施の順序 | 未回答 | Q-001、Q-006 | 未反映 |
| [Q-015](261220-lab-vm-verification-discussion.md#q-015-結果の記録先と案件の構成) | 結果の記録先と案件の構成 | 未回答 | Q-001 | 未反映 |

## 対象成果物と合意版

最終仕様の設計書: `261220-lab-vm-verification-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 未確定

最終仕様の合意版 (第 2 ゲート): 未承認

更新予定の成果物: 未確定

受入条件: 未確定

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-20 16:42 | 案件の開始 | 全体管理文書と検討用 Markdown (版 1、Q-001 から Q-015) を作成。対策元の文書の更新は、Q-015 の回答の後に行う |

## 反映と検証の記録

未着手。作業後の対応箇所、検証結果、未完了項目を記録します。
