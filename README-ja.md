# OpenDiamond

[English README is here](README.md)

OpenDiamond は **Minecraft: Wii U Edition** 向けのオープンソース [WUPS](https://github.com/wiiu-env/WiiUPluginSystem) プラグインです。ビルド対象は WUPS プラグインターゲットのみであり、Cemu エミュレータ向けターゲットや単体 ELF ターゲットは本プロジェクトには存在しません。

## スコープと削除された機能

このリポジトリにはローカルのゲーム機能とユーザーインターフェース機能のみが含まれています。本プロジェクトの派生元コードベースにあった、以下のプロプライエタリ機能やホスト型サービス連携は削除済みです。

- ライセンスアクティベーションおよびユーザーごとの製品設定
- ベンダーサーバー・ホスト型サーバーとの通信、クラッシュレポートのアップロード
- アカウント/プロフィール連携
- フォーラム、公開ゲーム、フレンドサービス連携
- Lua スクリプティング機能
- コード難読化

Minecraft 本体が持つゲームプレイ用ネットワーク機能(プレイヤー間のマルチプレイセッション)は、OpenDiamond が提供するホスト型サービスではなくゲーム自体の機能であるため、そのまま利用可能です。

本プロジェクトには、[TCPGecko](https://github.com/wiiu-env/tcpgecko) 由来のローカル(コンソール上で完結する)低レベル・デバッグ関連コンポーネント(`src/tcpgecko`)も含まれています。これはカーネルシステムコール、ファイルシステム/文字列ヘルパー、GX2 テクスチャヘルパー、RPX/RPL メモリ領域サポート、例外/ブレークポイント/デバッグサポートをカバーします。これは上記で削除されたベンダー/ホスト型サービス通信とは異なるものです。これらはあくまでローカルなプロセス内ヘルパーであり、ネットワークリスナーやホスト型 TCPGecko サーバーではありません。

## 製作者・コントリビューター

OpenDiamond の作者・プロジェクトリーダーは **Katope**(プロジェクト/プラグイン作者、Lead Developer / UI Designer)です。プラグイン内の About/設定画面(`OpenDSettingsCategory::DrawAboutSettings()`)には、以下のクレジットも表示されます。

- **Katope** — Lead Developer / UI Designer
- **kaoru767** — Developer
- **BeeSoup / Zora** — Developer

## 必要環境

- `devkitPPC`、[WUT](https://github.com/devkitPro/wut)、[WiiUPluginSystem](https://github.com/wiiu-env/WiiUPluginSystem) を導入済みの devkitPro 環境、**または**
- 下記の再現可能なコンテナビルドを行うための Docker

## ビルド方法

### Docker(再現可能なビルド、推奨)

```sh
docker build -t opendiamond-builder .
docker run --rm -v "${PWD}:/project" -w /project opendiamond-builder make -j2
```

### ローカルビルド

環境変数 `DEVKITPRO`(および `DEVKITPPC`)を設定し、WUT と WiiUPluginSystem をインストール済みの状態で:

```sh
make
```

いずれの方法でも、プラグインは以下のパスに生成されます。

```
wups/OpenDiamond.wps
```

### インストール

生成された `wups/OpenDiamond.wps` を、お使いの Aroma/WUPS 環境の WUPS プラグインディレクトリ(通常は SD カード上の `wiiu/environments/<environment>/plugins` のようなパス)へコピーしてください。正確なパスは環境ごとに異なるため、お使いの WUPS/Aroma 環境のドキュメントを参照してください。本プロジェクトはこのパスの設置・管理を代行しません。

このリポジトリには、非公開の SDK、埋め込みの認証情報、devkitPro 環境そのものは含まれていません。

## サードパーティライブラリ

OpenDiamond 独自のソースコードは GPL-3.0-only の下でライセンスされています。本プロジェクトは以下のサードパーティコンポーネントを利用しており、それぞれ元のライセンスの下に置かれたままです。

| ライブラリ | 用途 | ライセンス / 注記 |
|---|---|---|
| [WiiUPluginSystem (WUPS)](https://github.com/wiiu-env/WiiUPluginSystem) | 本プロジェクトが対象とするプラグインローダー/API | [LGPL-3.0](libs/WiiUPluginSystem-main/LICENSE) |
| [wut](https://github.com/devkitPro/wut) | Wii U ホームブリュー用ツールチェーンのヘッダ/ランタイム | [zlib 系ライセンス](libs/wut-1.9.1/LICENSE.txt) |
| OpenDiamond mc ヘッダライブラリ(`src/libs/mc`) | プロジェクト固有の Minecraft: Wii U Edition ABI 宣言およびヘルパー | 出所・再配布に関する注意事項は [OPEND_VENDOR.md](src/libs/mc/OPEND_VENDOR.md) と [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) を参照 |
| GHUI(`src/opend/ui/ghui`) | プロジェクト独自の UI ツールキット(ImGui からのフォーク) | ライセンス表記はソース内に保持。本書では個別に再検証していません |
| Boost.Preprocessor(`src/boost`) | プリプロセッサメタプログラミングユーティリティ | Boost Software License 1.0 |
| [nlohmann/json](https://github.com/nlohmann/json)(`src/libs/json.hpp`) | JSON パース | MIT |
| [toml++](https://github.com/marzer/tomlplusplus)(`src/libs/toml.hpp`, `src/libs/toml`) | TOML パース | MIT |
| [zstd](https://github.com/facebook/zstd)(`src/libs/zstd`) | 圧縮 | 同梱ヘッダに基づく BSD 系 / GPLv2 デュアルライセンス |
| [stb_image / stb_image_write](https://github.com/nothings/stb) | 画像の読み込み/書き出し | MIT / パブリックドメインのデュアルライセンス |
| [TinyXML-2](https://github.com/leethomason/tinyxml2)(`src/libs/tinyxml2.*`) | XML パース | zlib ライセンス |
| [opengametools ogt_vox](https://github.com/jpaver/opengametools) | ボクセル(`.vox`)ファイルの読み書き | MIT |
| [BS::thread_pool](https://github.com/bshoshany/thread-pool)(`src/libs/thread_pool.hpp`) | スレッドプール | MIT |
| ハッシュ実装群(`src/libs/hash_lib`) | 各種ハッシュアルゴリズム | 個別ファイルの実装ごとに表記が異なる。各ファイルヘッダの注記を参照 |
| TCPGecko 由来コンポーネント(`src/tcpgecko`) | ローカルなカーネルシステムコール、ファイルシステム/文字列ヘルパー、GX2 テクスチャヘルパー、RPX/RPL メモリ領域サポート、例外/ブレークポイント/デバッグサポート | 出所は各ファイルヘッダを参照。本プロジェクトではネットワークリスナーやホスト型 TCPGecko サーバーとしては動作しません |

公開用バイナリリリース前に検証が必要な項目を含む、現時点での再配布レビュー一覧は [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) を参照してください。

## ライセンス

OpenDiamond のプロジェクトコードは **GNU General Public License, version 3 only(GPL-3.0-only)** の下でライセンスされています。詳細は [LICENSE](LICENSE) を参照してください。

上記のサードパーティコンポーネントはそれぞれ元のライセンスの下に置かれたままであり、プロジェクトレベルの GPL によって置き換えられるものではありません。再配布の前に、該当するライセンスファイルを確認してください。

## 法的事項 / 非提携について

OpenDiamond は Mojang、Microsoft、Nintendo のいずれとも提携、承認、後援関係にありません。本リポジトリには Minecraft のゲームバイナリ、プロプライエタリなコンソール SDK コンポーネント、認証情報は含まれていません。ご自身のローカルビルドに必要なゲームバイナリ、シンボル、プラットフォーム SDK コンポーネントを利用する権利があることの確認は、利用者ご自身の責任で行ってください。
