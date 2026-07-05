#include <WiFi.h>
#include <M5Unified.h>

const char* ssid     = "yopen-me";
const char* password = "!koDAKgoLD200";

unsigned long lastUpdate = 0;
const unsigned long intervalMs = 1000;

String levelText(int rssi) {
  if (rssi >= -50) return "Excellent";
  if (rssi >= -60) return "Good";
  if (rssi >= -70) return "Fair";
  if (rssi >= -80) return "Weak";
  return "Very weak";
}

int rssiToPercent(int rssi) {
  // 目安: -90dBm=0%, -30dBm=100%
  int p = map(rssi, -90, -30, 0, 100);
  return constrain(p, 0, 100);
}

void drawWifiStatus() {
  M5.Display.fillScreen(TFT_BLACK);
  M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
  M5.Display.setTextSize(2);
  M5.Display.setCursor(5, 5);

  if (WiFi.status() != WL_CONNECTED) {
    M5.Display.println("WiFi disconnected");
    M5.Display.println("Reconnecting...");
    WiFi.reconnect();
    return;
  }

  int rssi = WiFi.RSSI();
  int percent = rssiToPercent(rssi);

  M5.Display.println("WiFi Monitor");
  M5.Display.println();

  M5.Display.print("SSID: ");
  M5.Display.println(WiFi.SSID());

  M5.Display.print("IP: ");
  M5.Display.println(WiFi.localIP());

  M5.Display.print("RSSI: ");
  M5.Display.print(rssi);
  M5.Display.println(" dBm");

  M5.Display.print("Level: ");
  M5.Display.println(levelText(rssi));

  M5.Display.print("Power: ");
  M5.Display.print(percent);
  M5.Display.println(" %");

  // バー表示
  int x = 10;
  int y = 105;
  int w = 120;
  int h = 12;

  M5.Display.drawRect(x, y, w, h, TFT_WHITE);
  M5.Display.fillRect(x + 2, y + 2, (w - 4) * percent / 100, h - 4, TFT_WHITE);
}

void setup() {
  Serial.begin(115200);

  M5.begin();
  M5.Display.setRotation(1);
  M5.Display.fillScreen(TFT_BLACK);
  M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
  M5.Display.setTextSize(1);

  M5.Display.setCursor(5, 5);
  M5.Display.println("Connecting WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected");
  Serial.println(WiFi.localIP());

  drawWifiStatus();
}

void loop() {
  M5.update();

  if (millis() - lastUpdate >= intervalMs) {
    lastUpdate = millis();
    drawWifiStatus();

    if (WiFi.status() == WL_CONNECTED) {
      Serial.print("RSSI: ");
      Serial.print(WiFi.RSSI());
      Serial.println(" dBm");
    }
  }
}