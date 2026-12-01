#include <ESP8266WiFi.h>
#include <KiwisIoT.h>

#define VIBRATION_PIN D5
#define BUZZER_PIN D6

// WiFi credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// KiwisIoT Topic ID
const char* topic = "YOUR_TOPIC_ID";

KiwisIoT kiwisiot(ssid, pass, topic);

// Change to false if your sensor outputs LOW
// when vibration is detected.
const bool VIBRATION_ACTIVE_HIGH = true;

void setup() {
  Serial.begin(115200);

  pinMode(VIBRATION_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  kiwisiot.begin();

  Serial.println("Smart Backpack Monitoring Started");
}

void loop() {
  kiwisiot.run();

  int sensorValue = digitalRead(VIBRATION_PIN);

  bool vibrationDetected;

  if (VIBRATION_ACTIVE_HIGH) {
    vibrationDetected = (sensorValue == HIGH);
  } else {
    vibrationDetected = (sensorValue == LOW);
  }

  String status;

  if (vibrationDetected) {
    status = "VIBRATION DETECTED";
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    status = "BACKPACK NORMAL";
    digitalWrite(BUZZER_PIN, LOW);
  }

  // Send data to KiwisIoT
  kiwisiot.send("0", String(vibrationDetected ? 1 : 0));
  kiwisiot.send("1", status);

  // Serial Monitor
  Serial.println("----------------------------");

  Serial.print("Vibration Sensor: ");
  Serial.println(vibrationDetected ? "DETECTED" : "NORMAL");

  Serial.print("Backpack Status: ");
  Serial.println(status);

  Serial.println("----------------------------");

  delay(500);
}