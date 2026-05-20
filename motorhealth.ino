#include <ESP8266WiFi.h>
#include <WebSocketsClient.h>

#include <OneWire.h>
#include <DallasTemperature.h>

#include <ArduinoJson.h>

// ==========================================
// WIFI
// ==========================================

const char* ssid = "SyMbioTe";
const char* password = "rishaban";

// ==========================================
// SERVER
// ==========================================

const char* host =
  "10.155.29.34";

const uint16_t port = 5050;

// ==========================================
// DS18B20
// ==========================================

#define ONE_WIRE_BUS D4

OneWire oneWire(ONE_WIRE_BUS);

DallasTemperature sensors(&oneWire);

// ==========================================
// WEBSOCKET
// ==========================================

WebSocketsClient webSocket;

// ==========================================
// TIMER
// ==========================================

unsigned long lastSend = 0;

// ==========================================
// WEBSOCKET EVENTS
// ==========================================

void webSocketEvent(
  WStype_t type,
  uint8_t * payload,
  size_t length
) {

  switch(type) {

    case WStype_CONNECTED:

      Serial.println(
        "CONNECTED TO SERVER"
      );

      break;

    case WStype_DISCONNECTED:

      Serial.println(
        "DISCONNECTED"
      );

      break;

    default:
      break;
  }
}

// ==========================================
// SETUP
// ==========================================

void setup() {

  Serial.begin(115200);

  delay(1000);

  // DS18B20

  sensors.begin();

  // WIFI

  WiFi.mode(WIFI_STA);

  WiFi.begin(ssid, password);

  Serial.print("Connecting WiFi");

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);

    Serial.print(".");
  }

  Serial.println();
  Serial.println("WIFI CONNECTED");

  Serial.println(WiFi.localIP());

  // WEBSOCKET

  webSocket.begin(host, port, "/");

  webSocket.onEvent(webSocketEvent);

  webSocket.setReconnectInterval(5000);
}

// ==========================================
// LOOP
// ==========================================

void loop() {

  webSocket.loop();

  if (millis() - lastSend > 3000) {

    lastSend = millis();

    // ==========================
    // READ TEMPERATURE
    // ==========================

    sensors.requestTemperatures();

    float temp =
      sensors.getTempCByIndex(0);

    // ==========================
    // JSON
    // ==========================

    StaticJsonDocument<128> doc;

    doc["temperature"] = temp;

    char buffer[128];

    serializeJson(doc, buffer);

    // ==========================
    // SEND
    // ==========================

    webSocket.sendTXT(buffer);

    Serial.println(buffer);
  }
}