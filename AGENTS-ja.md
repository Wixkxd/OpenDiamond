# AGENTS.md

## プロジェクト概要
- **プロジェクト名**: OpenDiamond
- **略称**: OpenD
- **目的**: Minecraft WiiU Editionのプラグインシステム（主にMinecraft WiiU Editionの拡張を目的とする）

## 開発ルール
- `OpenDiamondConfig.h`はコミットしない
- コミット時は`AGENTS-README.md`に変更内容を追加する（読み込みは不要、変更内容の追加のみ）

## ライブラリシステム

### mcHeaderライブラリ
- **概要**: Minecraft WiiU Editionのハードコードされた関数を扱うためのライブラリ
- **特徴**: Minecraft Java Editionに類似した機能が多い
- **注意事項**: 
  - 未解析で使用方法、引数、返り値が不明な関数が多数存在
  - プロジェクト内で未使用の関数が多い
  - 初めて使う関数/クラスは既存の使用箇所や定義を確認、またはユーザーに使い方を確認する必要がある
- **定義場所**: `src/libs/mc`

### mstdライブラリ
- **概要**: mcHeader関係で使用される、この環境専用のstdライブラリを模倣した特殊なライブラリ
- **定義場所**: `src/libs/mc/internal/std`
- **使用方針**:
  - 基本的に使用を避け、必ずstdライブラリで使えるよう変換すべき
  - 特にmstdの文字列関係は不安定なため、必ず`src/utils/strUtils.h`を使用してstdの文字列に変換
  - wstringは扱わず、必ずstd::stringに変換して扱う

### mc_boostライブラリ
- **定義場所**: `src/libs/mc/internal/boost`
- **実装内容**: shared_ptrのみ実装
- **特徴**: 
  - mc_boost::shared_ptrはmcHeaderで使われる特殊なshared_ptr
  - mcHeaderから取得するshared_ptrは基本的にmc_boost::shared_ptr
  - mcHeader以外でshared_ptrを使用する際はboostではなくstdライブラリのshared_ptrを使用

## 描画システム

### 使用ライブラリ
1. **GHUI**: ImGuiのフォーク（一部独自機能あり）
   - 定義場所: `src/opend/ui/ghui`
2. **OpenGL**: Minecraft WiiU Edition内蔵
   - mcHeaderで管理、Minecraft WiiU Editionの内部関数を呼び出して使用
   - 定義場所: `src/libs/mc/rendering`

## リソース管理

### 文字列リソース
- **保存場所**: `res/Languages`フォルダ
- **言語ファイル**:
  - 英語: `res/Languages/english.lng`
  - 日本語: `res/Languages/japanese.lng`
- **使用方法**: `src/opend/ui/string/EOpenDMessageTable.h`のMessageTableを使用
- **注意事項**:
  - MessageTableと.lngファイルの文字列は同じ行数にあるとは限らない（ズレている場合がほとんど）
  - MessageTable追加時は周辺の文字列を取得し、MessageTableの定数名と一致しているか確認
  - 確信が持てない場合はユーザーに確認を求める
- **文字列取得方法**:
  ```cpp
  char *text = opend->getOpenDMsgTable()[OPEN_D_MESSAGE_OPEN_DIAMOND];
  ```
  - `OpenD::getOpenDMsgTable()`を使用（OpenDMessageTableクラスを返す）
  - OpenDMessageTableの定義: `src/opend/ui/string/OpenDMessageTable.h`

### 画像リソース
- **保存場所**: `res/Icons`（インターフェイス用画像）
- **定義ファイル**:
  - TextureId定義: `src/opend/ui/texture/EOpenDTextureId.h`
  - パス定義: `src/opend/ui/texture/EOpenDTexturePath.cpp`
- **使用方法**:
  - `OpenD::getTextureList()`を使用（OpenDTextureListクラスを返す）
  - OpenDTextureListの定義: `src/opend/ui/texture/OpenDTextureList.h`
- **制限**: GHUIでのみ使用可能（OpenGLでは直接使用不可）

### OpenGLでの画像使用

#### ファイル読み込み
- ライブラリ: `src/opend/ui/minecraft/MCFileReader.h`
- `loadFileAsync`関数使用（ファイルパス、成功時コールバック、エラー時コールバックを渡す）
- メインスレッドをブロックせずに非同期読み込み可能

#### 画像オブジェクト作成
- バイナリデータを`Image::create()`や`BufferedImage::Ctor()`に渡して生成
- 画像分割: `getSubimage()`メソッドで部分画像を切り出し

#### 描画処理
1. `GlStateManager::genTexture()`でテクスチャID生成
2. `Textures::loadTexture()`でGPUテクスチャ作成
3. BufferBuilderで頂点バッファ構築:
   - `BufferBuilder::begin()`で描画開始
   - `BufferBuilder::vertexUV()`で頂点座標とテクスチャ座標設定
   - `BufferBuilder::end()`で描画完了
4. `Textures::bind()`でテクスチャバインド
5. 3D空間では座標変換関数で位置、回転、スケール設定

#### リソース管理
- 画像オブジェクト解放: `BufferedImage::Dtor`
- GPUテクスチャ削除: `Textures::releaseTexture()`
- メモリリーク防止のため、生成と解放を適切にペアで実行

## Hookシステム

### 関連ファイル
- `src/opend/ui/minecraft/MCHookEvent.cpp`
- `src/opend/ui/minecraft/MCHookEvent.h`
- `src/opend/ui/minecraft/MCHookEventMacro.h`
- `src/opend/ui/MCHookEvents.hpp`

### 重要ルール
- **絶対に`MCHookEvents.hpp`のみを変更すること**
- Hook方法は`MCHookEvents.hpp`と`MCHookEventMacro.h`のコードを学習して実装
- 学習内容は`AGENTS.md`に記録
- Hook使用時は必ず`MCHookEvent`クラスを継承

## Moduleシステム

### Module定義
- **保存場所**: `src/opend/ui/minecraft/module`の特定カテゴリーフォルダ内
- **命名規則**: `MC{Module名}`形式（例: `MCExample`）
- **サンプル**: `src/opend/ui/minecraft/module/MCExample.h`

### Module機能
- `IsEnable()`: 特定Moduleの有効/無効フラグ
- `IsActive()`: 特定Moduleの有効/無効切り替わりフラグ
- `ModuleConfigMenu()`: ConfigMenuで表示されるUI、Config保存を定義
- `SyncConfig()`: Configの同期処理（基本的に起動時の最初のみ実行）

### Module登録手順
1. `src/opend/ui/minecraft/MCModules.h`にInclude追加
2. `src/opend/ui/OpenDModules.hpp`にコンストラクタ実行追加
   - 有料プランと無料プランの2種類存在
   - 新規追加時は基本的に`OPEND_EDITION_DEV`のみの制限にする