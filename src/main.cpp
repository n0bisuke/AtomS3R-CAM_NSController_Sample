#include <Arduino.h>
#include "SwitchControllerESP32.h"

#define LED_PIN 35  // ATOMS3のLEDピン

void setup() {
  Serial.begin(115200);
  delay(1000);

  // LEDピンを出力として設定
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);  // LED点灯（起動確認用）

  Serial.println("\n=================================");
  Serial.println("ATOMS3-CAM Switch Controller");
  Serial.println("=================================\n");

  // Switch コントローラーとして初期化
  switchcontrolleresp32_init();
  USB.begin();  // USBデバイスを開始（重要！）
  switchcontrolleresp32_reset();

  Serial.println("Switch controller initialized!");

  // USB列挙を待つ
  delay(3000);

  // L+Rを同時押し（Switchに認識させる）
  Serial.println("Pressing L+R buttons...");
  pushButton2(Button::L, 200, 0, 1);
  pushButton2(Button::R, 200, 0, 1);
  delay(3000);

  // Aボタンを押して確定
  Serial.println("Pressing A button to confirm...");
  pushButton(Button::A, 100, 1);

  Serial.println("Connect to Nintendo Switch...");
  Serial.println("LED ON - Device is ready!");
}

void loop() {
  // 1秒ごとにAボタンを押す
  Serial.println("Pressing A button...");
  pushButton(Button::A, 100, 1);  // Aボタンを100ms押して離す
  delay(1000);
}
