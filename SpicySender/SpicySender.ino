#include <WiFi.h>
#include <esp_now.h>

// 🔁 Replace with RECEIVER MAC (from WiFi.macAddress())
uint8_t receiverMAC[] = {0xB4,0xBF,0xE9,0x16,0x7B,0x1C};

String input = "";

// Callback: send status
void onDataSent(const uint8_t *mac_addr, esp_now_send_status_t status)
{
  Serial.print("Send Status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success ✅" : "Fail ❌");
}

void setup()
{
  Serial.begin(115200);
  delay(500);

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  delay(200);

  Serial.println("=== SENDER START ===");
  Serial.print("My MAC: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK)
  {
    Serial.println("ESP-NOW init FAILED ❌");
    return;
  }
  Serial.println("ESP-NOW init OK ✅");

  esp_now_register_send_cb(esp_now_send_cb_t(onDataSent));

  // Register receiver as peer
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, receiverMAC, 6);
  peerInfo.channel = 0;     // auto
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK)
  {
    Serial.println("Failed to add peer ❌");
    return;
  }

  Serial.println("Peer added ✅");
  Serial.println("Type a message and press ENTER:");
}

void loop()
{
  while (Serial.available())
  {
    char c = Serial.read();

    if (c == '\n')
    {
      if (input.length() > 0)
      {
        Serial.print("Sending: ");
        Serial.println(input);

        esp_err_t result = esp_now_send(
          receiverMAC,
          (uint8_t*)input.c_str(),
          input.length() + 1
        );

        if (result != ESP_OK)
        {
          Serial.println("Send call failed ❌");
        }

        input = "";
      }
    }
    else if (c != '\r')
    {
      input += c;
    }
  }
}