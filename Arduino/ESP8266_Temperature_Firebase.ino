
#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <ESP8266HTTPClient.h>
#include <DHT.h>

// WiFi credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// Firebase Database URL
const char* firebaseURL = "YOUR_FIREBASE_DATABASE_URL";

// DHT11 configuration
#define DHTPIN D4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();

  Serial.println();
  Serial.println("Connecting to WiFi...");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected!");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  Serial.println("Starting...");
}

void loop() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT11!");
    delay(2000);
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" °C | Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  if (WiFi.status() == WL_CONNECTED) {
    WiFiClientSecure client;
    HTTPClient http;

    client.setInsecure();

    String url = String(firebaseURL) + "/sensor.json";

    http.begin(client, url);
    http.addHeader("Content-Type", "application/json");

    String data = "{\"temperature\":" + String(temperature) +
                  ",\"humidity\":" + String(humidity) + "}";

    int httpCode = http.PUT(data);

    Serial.print("Firebase response: ");
    Serial.println(httpCode);

    String response = http.getString();

    Serial.print("Firebase message: ");
    Serial.println(response);

    http.end();
  } else {
    Serial.println("WiFi disconnected!");
  }

  delay(5000);
}
