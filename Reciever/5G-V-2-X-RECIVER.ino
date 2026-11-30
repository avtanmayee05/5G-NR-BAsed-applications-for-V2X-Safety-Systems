#include <ESP8266WiFi.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

extern "C" {
  #include <espnow.h>
}

LiquidCrystal_I2C lcd(0x27, 16, 2);
uint8_t lastState = 255;

void onReceive(uint8_t *mac, uint8_t *data, uint8_t len) {
  uint8_t state = data[0];
  if (state == lastState) return;
  lastState = state;

  lcd.clear();

  switch (state) {
    case 0:
      lcd.print("STATUS");
      lcd.setCursor(0,1);
      lcd.print("NORMAL");
      break;

    case 1:
      lcd.print("WARNING");
      lcd.setCursor(0,1);
      lcd.print("ANIMAL AHEAD");
      break;

    case 2:
      lcd.print("ALERT");
      lcd.setCursor(0,1);
      lcd.print("OVER SPEED");
      break;

    case 3:
      lcd.print("CAUTION");
      lcd.setCursor(0,1);
      lcd.print("HEAVY TRAFFIC");
      break;

    case 4:
      lcd.print("EMERGENCY");
      lcd.setCursor(0,1);
      lcd.print("ACCIDENT");
      break;

    case 5:
      lcd.print("INDICATOR");
      lcd.setCursor(0,1);
      lcd.print("LEFT TAKING");
      break;

    case 6:
      lcd.print("INDICATOR");
      lcd.setCursor(0,1);
      lcd.print("RIGHT TAKING");
      break;

    case 7:
      lcd.print("DANGER");
      lcd.setCursor(0,1);
      lcd.print("BRAKE FAILURE");
      break;
  }
}

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  lcd.init();
  lcd.backlight();
  lcd.print("WAITING...");

  if (esp_now_init() != 0) {
    lcd.clear();
    lcd.print("ESP-NOW FAIL");
    return;
  }

  esp_now_set_self_role(ESP_NOW_ROLE_SLAVE);
  esp_now_register_recv_cb(onReceive);

  Serial.println("RECEIVER READY");
}

void loop() {
  // handled by ESP-NOW callback
}
