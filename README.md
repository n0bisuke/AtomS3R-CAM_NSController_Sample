# ATOMS3-CAM Switch Controller

M5Stack ATOMS3 CAMをNintendo Switchの有線コントローラー（Proコン互換）として動作させるサンプルプロジェクトです。

## 概要

ESP32-S3のUSB HID機能を使用して、ATOMS3-CAMをNintendo Switchのコントローラーとして認識させます。このサンプルでは、起動時に自動でL+Rボタンを押してコントローラーを登録し、1秒ごとにAボタンを自動で押し続けます。

## 必要なハードウェア

- M5Stack ATOMS3 CAM × 1台
- USB-Cケーブル × 1本（書き込み用）
- Nintendo Switch本体
- Switchドック（または直接本体のUSB-Cポートに接続）

## 開発環境

- PlatformIO
- ESP32 Arduino Framework (3.20017以降)

## セットアップ

### 1. リポジトリのクローン

```bash
git clone <このリポジトリのURL>
cd atoms3r-for-con
```

### 2. ライブラリのインストール

PlatformIOが自動的に必要なライブラリ（SwitchControllerESP32）をダウンロードします。`platformio.ini`に以下の設定があります：

```ini
lib_deps =
    https://github.com/sorasen2020/SwitchControllerESP32.git
```

### 3. ビルド

```bash
platformio run --environment m5stack-atoms3r
```

初回ビルド時に自動的にライブラリがダウンロードされます。

### 4. 書き込み

ATOMS3-CAMはボタン長押しで書き込みモードに入る必要があります：

1. ATOMS3-CAMの本体ボタンを押しながらUSB-Cケーブルを接続
2. 以下のコマンドで書き込み

```bash
platformio run --target upload --upload-port /dev/cu.usbmodem1101 --environment m5stack-atoms3r
```

※ポート名は環境に応じて変更してください

## 使い方

### Nintendo Switchでの設定

1. Switch本体の「設定」→「コントローラーとセンサー」→「Proコントローラーの有線通信」を**ON**にする
2. ATOMS3-CAMをSwitchのドックまたはUSB-Cポートに接続
3. 約3秒後、自動でL+Rボタンが押され、コントローラーとして登録されます
4. 「コントローラー」→「持ちかた/順番を変える」画面で、USBコントローラーが表示されることを確認

### 動作

- 起動時：USB HID初期化
- 3秒後：L+Rボタン自動押下 → コントローラー登録
- その後：1秒ごとにAボタンを自動で押し続ける

**注意：** このファームウェアではLED表示による起動確認はありません。Switchに接続して動作確認してください。

## カスタマイズ

`src/main.cpp`を編集することで、ボタン操作をカスタマイズできます。

### 使用可能なボタン

- `Button::A`, `Button::B`, `Button::X`, `Button::Y`
- `Button::L`, `Button::R`, `Button::ZL`, `Button::ZR`
- `Button::PLUS`, `Button::MINUS`
- `Button::HOME`, `Button::CAPTURE`
- `Hat::UP`, `Hat::DOWN`, `Hat::LEFT`, `Hat::RIGHT`（十字キー）

### ボタン操作の例

```cpp
// Aボタンを100ms押す
pushButton(Button::A, 100, 1);

// L+Rを同時押し
pushButton2(Button::L, 200, 0, 1);
pushButton2(Button::R, 200, 0, 1);

// 十字キー上を押す
pushHatButton(Hat::UP, 100, 1);

// スティック操作（左X%, 左Y%, 右X%, 右Y%, 時間ms, 待機ms）
tiltJoystick(50, 50, 50, 50, 1000, 0);
```

## 重要な設定

### platformio.ini

```ini
build_flags =
    -DARDUINO_USB_CDC_ON_BOOT=0  # USB CDCを無効化（重要！）
    -DARDUINO_USB_MODE=1         # USB HIDモード有効化
```

`ARDUINO_USB_CDC_ON_BOOT=0`の設定により、USB CDCとUSB HIDの競合を回避しています。この設定では起動後のシリアルデバッグ出力は見えません。

## トラブルシューティング

### Switchに認識されない場合

- 「Proコントローラーの有線通信」がONになっているか確認
- ATOMS3-CAMを一度USB接続し直してみる
- Switchを再起動してみる
- USB-Cケーブルをデータ転送対応のものに変更してみる
- ファームウェアを書き込み直してみる

### 書き込みができない場合

- ATOMS3-CAMのボタンを押しながらUSB接続する
- ポート名が正しいか確認（`ls /dev/cu.*`で確認）

## 参考資料

このプロジェクトは以下のライブラリを使用しています：

- [SwitchControllerESP32](https://github.com/sorasen2020/SwitchControllerESP32) by sorasen2020

## ライセンス

MIT License

## 作者

このサンプルプロジェクトは、ATOMS3-CAMをNintendo Switchコントローラーとして使用するための最小構成です。
