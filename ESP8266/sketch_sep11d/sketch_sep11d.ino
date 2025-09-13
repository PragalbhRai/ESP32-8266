#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

ESP8266WebServer server(80);

const char* ssid = "pragalbh";
const char* password = "12345678";

void handleRoot() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    server.send(200, "text/html", "<h2>Failed to read from DHT sensor!</h2>");
    return;
  }

  String html = "<!DOCTYPE html><html>";
  html += "<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">";
  html += "<style>body{font-family:Arial;text-align:center;background:#f0f0f0;} ";
  html += "h1{color:#333;} .card{background:#fff;padding:20px;margin:20px auto;border-radius:15px;box-shadow:0 4px 8px rgba(0,0,0,0.1);width:300px;}</style></head>";
  html += "<body><h1>ESP8266 Weather Station</h1>";
  html += "<div class='card'><h2>🌡 Temperature: " + String(temperature) + " °C</h2>";
  html += "<h2>💧 Humidity: " + String(humidity) + " %</h2></div>";
  html += "</body></html>";

  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.softAP(ssid, password);

  Serial.println("Access Point Started!");
  Serial.print("Connect your phone to WiFi: ");
  Serial.println(ssid);
  Serial.print("Password: ");
  Serial.println(password);

  Serial.print("ESP IP Address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);

  server.begin();
  Serial.println("Web server started!");
}

void loop() {
  server.handleClient();
}