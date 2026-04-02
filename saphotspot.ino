#include <WiFi.h>
#include <WebServer.h>

WebServer server(80);

const int ledPin = 2;

const char* ssid = "ESP32_LED";
const char* password = "12345678";

// HTML page with ON/OFF buttons
String webpage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>ESP32 LED</title>
</head>
<body style="text-align:center; font-family:sans-serif;">
  <h2>ESP32 LED Control</h2>

  <button onclick="ledOn()" style="padding:20px; font-size:20px; margin:10px;">ON</button>
  <button onclick="ledOff()" style="padding:20px; font-size:20px; margin:10px;">OFF</button>

  <script>
    function ledOn() {
      fetch('/on');
    }

    function ledOff() {
      fetch('/off');
    }
  </script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", webpage);
}

void handleOn() {
  digitalWrite(ledPin, HIGH);
  server.send(200, "text/plain", "LED ON");
}

void handleOff() {
  digitalWrite(ledPin, LOW);
  server.send(200, "text/plain", "LED OFF");
}

void setup() {
  Serial.begin(115200);

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  WiFi.softAP(ssid, password);
  Serial.println("Hotspot Started");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);

  server.begin();
}

void loop() {
  server.handleClient();
}
