#include <WiFi.h>
#include <PubSubClient.h>
#include <LiquidCrystal_I2C.h>
#include "DHTesp.h"

// ----- Pins -----
const int DHT_PIN = 15;

// ----- Wi-Fi: Wokwi's built-in network -----
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";

// ----- MQTT: public broker, so keep your topic unique -----
const char* MQTT_SERVER = "broker.hivemq.com";
const int   MQTT_PORT   = 1883;
const char* MQTT_TOPIC  = "vicblaq17/weather/data";

// ----- Timing -----
const unsigned long DISPLAY_EVERY = 2000;   // refresh LCD every 2 s
const unsigned long PUBLISH_EVERY = 10000;  // send to MQTT every 10 s
unsigned long lastDisplay = 0;
unsigned long lastPublish = 0;

LiquidCrystal_I2C lcd(0x27, 16, 2);
DHTesp dht;
WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

void connectWiFi() {
  lcd.clear();
  lcd.print("Connecting WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASS, 6);  // channel 6 connects faster in Wokwi
  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
  }
  Serial.print("WiFi connected. IP: ");
  Serial.println(WiFi.localIP());
}

void connectMQTT() {
  lcd.clear();
  lcd.print("Connecting MQTT");
  while (!mqtt.connected()) {
    String clientId = "esp32-weather-" + String(random(0xffff), HEX);
    if (mqtt.connect(clientId.c_str())) {
      Serial.println("MQTT connected");
    } else {
      delay(2000);
    }
  }
}

void showOnLcd(float temp, float hum) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temp, 1);
  lcd.print(" C");
  lcd.setCursor(0, 1);
  lcd.print("Humidity: ");
  lcd.print(hum, 0);
  lcd.print("%");
}

void publishReading(float temp, float hum) {
  char msg[64];
  snprintf(msg, sizeof(msg), "{\"temp\":%.1f,\"humidity\":%.0f}", temp, hum);
  mqtt.publish(MQTT_TOPIC, msg);
  Serial.print("Published: ");
  Serial.println(msg);
}

void setup() {
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  dht.setup(DHT_PIN, DHTesp::DHT22);
  connectWiFi();
  mqtt.setServer(MQTT_SERVER, MQTT_PORT);
  mqtt.setKeepAlive(300);
  connectMQTT();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();
  if (!mqtt.connected()) connectMQTT();
  mqtt.loop();

  unsigned long now = millis();
  if (now - lastDisplay >= DISPLAY_EVERY) {
    lastDisplay = now;
    TempAndHumidity data = dht.getTempAndHumidity();
    if (dht.getStatus() != DHTesp::ERROR_NONE) {
      lcd.clear();
      lcd.print("Sensor error");
      return;
    }
    showOnLcd(data.temperature, data.humidity);
    if (now - lastPublish >= PUBLISH_EVERY) {
      lastPublish = now;
      publishReading(data.temperature, data.humidity);
    }
  }
}
