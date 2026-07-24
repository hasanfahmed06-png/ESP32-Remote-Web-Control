#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Ahmed Family";
const char* password = "2066138185758";

// Most ESP32 WROOM dev boards use GPIO2 for the onboard LED
const int LED_PIN = 2;

WebServer server(80);

const char htmlPage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>ESP32 LED Control</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body { font-family: sans-serif; text-align: center; margin-top: 50px; }
    button {
      font-size: 24px;
      padding: 20px 40px;
      margin: 10px;
      border-radius: 10px;
      border: none;
      color: white;
    }
    .on { background-color: #2ecc71; }
    .off { background-color: #e74c3c; }
  </style>
</head>
<body>
  <h1>ESP32 LED Control</h1>
  <button class="on" onclick="fetch('/on')">ON</button>
  <button class="off" onclick="fetch('/off')">OFF</button>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", htmlPage);
}

void handleOn() {
  digitalWrite(LED_PIN, HIGH);
  server.send(200, "text/plain", "LED ON");
}

void handleOff() {
  digitalWrite(LED_PIN, LOW);
  server.send(200, "text/plain", "LED OFF");
}

void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! IP address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);

  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}