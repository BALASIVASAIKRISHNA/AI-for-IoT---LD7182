#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";

String apiKey = "7M3W451LJAPP8JIX";

const char* server = "http://api.thingspeak.com/update";

int sensorPin = 34;

void setup() {

  Serial.begin(115200);

  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected!");
}

void loop() {

  int sensorValue = analogRead(sensorPin);

  int bpm = map(sensorValue, 0, 4095, 60, 140);

  Serial.print("Heart Rate: ");
  Serial.print(bpm);
  Serial.println(" BPM");

  if (WiFi.status() == WL_CONNECTED) {

    HTTPClient http;

    String url = String(server) +
                 "?api_key=" + apiKey +
                 "&field1=" + String(bpm);

    http.begin(url);

    int httpResponseCode = http.GET();

    Serial.print("HTTP Response code: ");
    Serial.println(httpResponseCode);

    http.end();
  }

  delay(15000);
}