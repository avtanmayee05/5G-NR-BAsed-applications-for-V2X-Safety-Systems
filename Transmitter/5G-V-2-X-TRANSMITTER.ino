#include <ESP8266WiFi.h>

extern "C" {
  #include <espnow.h>
}

// ===== BUTTON PINS =====
#define BTN1 14   // D5
#define BTN2 12   // D6
#define BTN3 13   // D7

// ===== RECEIVER MAC ADDRESSES =====
uint8_t receiver1[] = {0xD8, 0xBF, 0xC0, 0xFB, 0x12, 0x3D};
uint8_t receiver2[] = {0x68, 0xC6, 0x3A, 0xF1, 0x54, 0xC4};
uint8_t receiver3[] = {0x08, 0xF9, 0xE0, 0x11, 0x22, 0x33}; // replace if needed

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  pinMode(BTN1, INPUT_PULLUP);
  pinMode(BTN2, INPUT_PULLUP);
  pinMode(BTN3, INPUT_PULLUP);

  if (esp_now_init() != 0) {
    Serial.println("ESP-NOW INIT FAILED");
    return;
  }

  esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);

  esp_now_add_peer(receiver1, ESP_NOW_ROLE_SLAVE, 1, NULL, 0);
  esp_now_add_peer(receiver2, ESP_NOW_ROLE_SLAVE, 1, NULL, 0);
  esp_now_add_peer(receiver3, ESP_NOW_ROLE_SLAVE, 1, NULL, 0);

  Serial.println("TRANSMITTER READY");
}

void loop() {
  uint8_t state = 0;

  if (digitalRead(BTN1) == LOW) state |= 1;  // Bit 0
  if (digitalRead(BTN2) == LOW) state |= 2;  // Bit 1
  if (digitalRead(BTN3) == LOW) state |= 4;  // Bit 2

  esp_now_send(receiver1, &state, sizeof(state));
  esp_now_send(receiver2, &state, sizeof(state));
  esp_now_send(receiver3, &state, sizeof(state));

  Serial.print("STATE SENT: ");
  Serial.println(state);

  delay(300);
}
