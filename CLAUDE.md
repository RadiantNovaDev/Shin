# Shin（芯シューティング）

リンゴ同士が種を撃ち合う1対1のシューティング。被弾すると果肉が削れて芯が露出し、追い詰められるほど強くなる「ピンチかつチャンス」が軸。バンダイナムコスタジオ杯 Siv3Dゲームジャム 2025（お題「シン」）の提出作で、2026-11-27から改良している。

- 改良候補と制作時のメモ: GameDevの `Shin.md`（`C:\Users\RyotaNakahama\AI_Workspace\GameDev\Shin.md`）と `Shin_notion_memo.md`。このリポジトリに設計書はない
- 共通の作業規則（コミット、動作確認、GameDevへの記録、開発の進め方）: `.claude/rules/gamedev/` から自動で読み込まれる。正本はGameDevの `shared/` で、このリポジトリでは直さない

## 技術とビルド

Siv3D 0.6.16（C++）、Visual Studio。プロジェクトは環境変数 `SIV3D_0_6_16` を参照する。

- Siv3D 0.6.16はMSVC 14.40以降を要求する。この環境のコマンドラインのMSBuildは既定で14.38を選んで止まるため、`/p:VCToolsVersion=14.44.35207` を付けてビルドする（2026-11-27に確認）
- 実行時のアセットは `App/` 配下

## 構成

- `Main.cpp`: シーンの登録と全体の設定。難易度ごとの背景色もここ
- `*Scene.cpp/h`: タイトル、遊び方、設定、プレイ、ポーズ、リザルトの各シーン
- `Player`、`Enemy`、`Ball`（自機の弾）、`EnemyBall`（敵の弾）: 1人用。`Scene::DeltaTime()` で進む
- `VersusMatch`: 2人対戦の計算。通信で2台の結果をそろえるため、入力は引数だけから受け取り、キー、時刻、乱数、Siv3Dの機能、小数を使わない。1秒60回の固定刻みで、位置はピクセル、時間は刻みの数で持つ
- `FixedStepInput`: 描画フレームごとの入力を、固定刻みごとの入力に直す
- `VersusScene`: PC1台での2人対戦の画面。`VersusView`: 対戦の描画と効果音（オンラインと共有。2Pの青リンゴは `player*.png` の赤を起動時に置き換えて作る）
- `LockstepSession`: オンラインの同期。互いの入力だけを送り合い、両者の入力がそろった刻みだけ進める（入力の遅延は6刻み）。毎回ハッシュも送り、2台の計算結果の食い違いを検出する
- `OnlineScene`: オンライン対戦の画面。通信は `OnlineConnection` 越しに使い、実体は `PhotonConnection.cpp`
- `Tests/VersusMatchTest.cpp`: 対戦の計算の再現性、公平さ、勝敗、入力の取りこぼしの確認。Siv3Dなしで単体でビルドする（手順はファイルの冒頭）。`VersusMatch`、`FixedStepInput`、`LockstepSession` を変えたら実行する

## オンライン対戦（Photon）

- Photon SDKと `PHOTON_APP_ID.SECRET` の両方がある環境でビルドした時だけ有効になる。なければタイトルのボタンが押せない状態になる
- SDKは6.0.4 LTS。`D:\ProgrammingLibrary\Photon\6.0.4`（環境変数 `PHOTON_SDK` で変更可）に「Realtime Core SDK」の `RealtimeCore` と「Legacy Realtime Headers」の `Realtime` を並べて置く
- `Multiplayer_Photon.hpp/.cpp` はSiv3D 0.6.16のアドオンのコピー。hppのリンクするライブラリ名だけを6.x用に変えてある
- `PHOTON_APP_ID.SECRET` はGitの管理外。このリポジトリは公開なので、App IDをコミットしない。有効な時の実行ファイルは `App/Shin_online.exe`（Gitの管理外）に出る。コミットする `App/Shin.exe` は、MSBuildに `/p:ShinOffline=true` を付けた時だけ更新される
- 接続先は日本（`jp`）に固定。使える地域はPhotonのダッシュボードにあるアプリの「Regions Filter」で決まり、無料プランは3つまで。`jp` が選ばれていないと接続せずにその旨を表示する
- `VersusMatch` の計算や `LockstepSession` の形式を変えたら、`PhotonConnection.cpp` の `ProtocolVersion` を上げる

## 作業のしかた

- アセットを差し替え・追加する時は、GameDevの `Shin.md` のアセット表と、タイトル画面の「Licenses」表示（`TitleScene.cpp` の `LicenseManager`）を両方更新する。CC BY 4.0の素材がある
- 紹介動画 `芯シューティング紹介ビデオ.mp4` はGitの管理外のまま置いてある。コミットの時に巻き込まない
- このリポジトリは作成日が自動コミットのフックの基準日より古い。ターンごとのコミットは共通の作業規則どおり自分で行う
