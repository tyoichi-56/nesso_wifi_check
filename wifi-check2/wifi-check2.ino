#include <WiFi.h>
#include <M5Unified.h>

const char* ssid     = "yopen-me";
const char* password = "!koDAKgoLD200";

unsigned long lastUpdate = 0;
const unsigned long intervalMs = 1000;

enum ViewMode {
  VIEW_GAUGE,
  VIEW_TEXT
};

ViewMode viewMode = VIEW_GAUGE;

int rssiToPercent(int rssi) {
  int p = map(rssi, -90, -30, 0, 100);
  return constrain(p, 0, 100);
}

String levelText(int rssi) {
  if (rssi >= -50) return "Excellent";
  if (rssi >= -60) return "Good";
  if (rssi >= -70) return "Fair";
  if (rssi >= -80) return "Weak";
  return "Very weak";
}

void drawHeader(const char* title) {
  M5.Display.fillScreen(TFT_BLACK);
  M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
  M5.Display.setFont(&fonts::Font2);
  M5.Display.setTextSize(1);
  M5.Display.setCursor(5, 5);
  M5.Display.println(title);
}

void drawGaugeView() {
  drawHeader("WiFi Gauge");

  if (WiFi.status() != WL_CONNECTED) {
    M5.Display.setCursor(5, 35);
    M5.Display.println("WiFi disconnected");
    WiFi.reconnect();
    return;
  }

  int rssi = WiFi.RSSI();
  int percent = rssiToPercent(rssi);

  M5.Display.setTextDatum(middle_center);

  M5.Display.setFont(&fonts::Font4);
  M5.Display.drawString(String(percent) + "%", 80, 45);

  M5.Display.setFont(&fonts::Font2);
  M5.Display.drawString(String(rssi) + " dBm", 80, 75);
  M5.Display.drawString(levelText(rssi), 80, 95);

  int x = 15;
  int y = 115;
  int w = 130;
  int h = 18;

  M5.Display.drawRect(x, y, w, h, TFT_WHITE);
  M5.Display.fillRect(x + 2, y + 2, (w - 4) * percent / 100, h - 4, TFT_WHITE);

  M5.Display.setTextDatum(top_left);
  M5.Display.setFont(&fonts::Font2);
  M5.Display.setCursor(5, 145);
  M5.Display.println("BtnA: change view");
}

void drawTextView() {
  drawHeader("WiFi Info");

  if (WiFi.status() != WL_CONNECTED) {
    M5.Display.setCursor(5, 35);
    M5.Display.println("WiFi disconnected");
    WiFi.reconnect();
    return;
  }

  int rssi = WiFi.RSSI();
  int percent = rssiToPercent(rssi);

  M5.Display.setFont(&fonts::Font2);
  M5.Display.setTextSize(1);
  M5.Display.setCursor(5, 30);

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

  M5.Display.println();
  M5.Display.println("BtnA: change view");
}

void drawCurrentView() {
  if (viewMode == VIEW_GAUGE) {
    drawGaugeView();
  } else {
    drawTextView();
  }
}

void setup() {
  Serial.begin(115200);

  M5.begin();
  M5.Display.setRotation(1);
  M5.Display.fillScreen(TFT_BLACK);

  M5.Display.setFont(&fonts::Font2);
  M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
  M5.Display.setCursor(5, 5);
  M5.Display.println("Connecting WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  drawCurrentView();
}

void loop() {
  M5.update();

  if (M5.BtnA.wasPressed()) {
    if (viewMode == VIEW_GAUGE) {
      viewMode = VIEW_TEXT;
    } else {
      viewMode = VIEW_GAUGE;
    }

    drawCurrentView();
  }

  if (millis() - lastUpdate >= intervalMs) {
    lastUpdate = millis();
    drawCurrentView();

    if (WiFi.status() == WL_CONNECTED) {
      Serial.print("RSSI: ");
      Serial.print(WiFi.RSSI());
      Serial.println(" dBm");
    }
  }
}