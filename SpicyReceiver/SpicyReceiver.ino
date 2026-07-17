#pragma region Namespaces
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#pragma endregion

//================================ VARIABLES

const int ledPin = 2;

//================================ DEBUG MODE

bool debugMode = false;

//================================


// Callback: data received
void onDataRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  if (debugMode) {
    Serial.println("📥 Message received!");

    Serial.print("From MAC: ");
    for (int i = 0; i < 6; i++) {
      if (info->src_addr[i] < 16) Serial.print("0");
      Serial.print(info->src_addr[i], HEX);
      if (i < 5) Serial.print(":");
    }
    Serial.println();

    Serial.print("Length: ");
    Serial.println(len);

    Serial.print("Message: ");
  }

  String _temp = ((char *)data);

  if (debugMode) {

    Serial.println(_temp);
    Serial.println("---");
  } else {
    CheckIncomingMessage(_temp);
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  delay(200);

  Serial.println("=== RECEIVER START ===");
  Serial.print("My MAC: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init FAILED ❌");
    return;
  }

  Serial.println("ESP-NOW init OK ✅");

  esp_now_register_recv_cb(onDataRecv);

  Serial.println("Waiting for messages...");

  //================================ STARTUP
  ledcAttach(ledPin, 5000, 8);
  StartUp();
}

void StartUp()
{

}

void loop() {
  // nothing needed
}

void CheckIncomingMessage(String _message) {
  // Remove any whitespace/newlines
  _message.trim();

  int commaIndex = _message.indexOf(',');

  // Split into key and value
  String _key = _message.substring(0, commaIndex);
  String valueStr = _message.substring(commaIndex + 1);

  float _value = valueStr.toFloat();

  Serial.print("Key: ");
  Serial.print(_key);
  Serial.print(" | Value: ");
  Serial.println(_value);

  ActuateControl(_key, _value);

}

void ActuateControl(String _key, float _value)
{
  // 🔥 Your control logic
  if (_key == "LED") {
    // digitalWrite(2, _value > 0.5 ? HIGH : LOW);
    int duty = _value * 255;
    ledcWrite(ledPin, duty);
  }
}