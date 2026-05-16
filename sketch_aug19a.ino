#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "your wifi names";
const char* password = "your password";

// Your backend endpoint
const char* serverUrl = "http://172.31.153.23:5173/api/distance";

// Ultrasonic pins
#define TRIG_PIN 26   // Changed from 5 to 26
#define ECHO_PIN 33   // Changed from 4 to 33

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Connect WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  Serial.println(WiFi.localIP());
}

void loop() {
  // Send trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2000);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(2000);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo time
  long duration = pulseIn(ECHO_PIN, HIGH);

  // Calculate distance in cm
  // Math: Distance = (Time * Speed of Sound) / 2
  float distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Send data to backend
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    http.begin(serverUrl); // ESP32 version doesn't strictly need the 'client' object here
    http.addHeader("Content-Type", "application/json");

    String jsonData = "{\"distance\":" + String(distance) + "}";

    int httpResponseCode = http.POST(jsonData);

    if (httpResponseCode > 0) {
      Serial.print("HTTP Response code: ");
      Serial.println(httpResponseCode);
      String response = http.getString();
      Serial.println(response);
    } else {
      Serial.print("Error code: ");
      Serial.println(httpResponseCode);
    }

    http.end();
  }

  delay(5000);
}
