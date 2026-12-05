/*
  Eco Sorter — NodeMCU firmware

  Role in the system:
  - Detects when waste has been placed in the bin (ultrasonic sensor)
  - Tells the laptop (script.py) when to run classification, via /status
  - Receives the classification result from the laptop, via /update
  - Opens the lid toward the correct compartment based on that result

  This is the missing link between:
    waste_classification.keras -> waste_classification.tflite -> script.py -> [THIS FILE] -> physical lid
*/

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Servo.h>

// ---- Wi-Fi credentials: fill these in ----
const char* ssid     = "Test";
const char* password = "12345678";

// ---- Pin setup ----
// NodeMCU pin labels (D1, D2, D4 etc.) map to GPIO numbers differently —
// double check against your actual board's pinout before wiring.
#define TRIG_PIN     5   // D1
#define ECHO_PIN     4   // D2
#define LID_SERVO_PIN 14 // D5 -- NOT D4/GPIO2: that pin has boot-time restrictions
                          // (must be HIGH at boot, shared with onboard LED) and can
                          // cause the servo to twitch on power-up/reset.

Servo lidServo;
ESP8266WebServer server(80);

bool objectDetected = false;   // set true when ultrasonic sensor sees waste near the opening

// ---- Ultrasonic distance measurement ----
long measureDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout avoids infinite wait
  long distanceCm = duration * 0.034 / 2;
  return distanceCm;
}

// ---- /status : script.py polls this every 2s ----
// Tells the laptop whether an object is currently waiting to be classified.
void handleStatus() {
  if (objectDetected) {
    server.send(200, "text/plain", "*U");   // *U = "unit has waste, please classify"
    objectDetected = false;                 // reset so we only trigger once per detection
  } else {
    server.send(200, "text/plain", "*I");   // *I = idle, nothing to do
  }
}

// ---- /update : script.py sends the classification result here ----
void handleUpdate() {
  if (!server.hasArg("status")) {
    server.send(400, "text/plain", "Missing status param");
    return;
  }
  String status = server.arg("status");
  server.send(200, "text/plain", "OK: " + status);

  if (status == "*B") {
    openLidToward(30);    // biodegradable side — adjust angle to match your actual build
  } else if (status == "*N") {
    openLidToward(150);   // non-biodegradable side — adjust angle to match your actual build
  }
  // *O (no object) -> do nothing, lid stays shut
}

// ---- Move lid open, pause, then close ----
void openLidToward(int angle) {
  for (int pos = 0; pos <= angle; pos += 2) {
    lidServo.write(pos);
    delay(20);
  }
  delay(1500); // hold open so waste can fall through
  for (int pos = angle; pos >= 0; pos -= 2) {
    lidServo.write(pos);
    delay(20);
  }
}

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  lidServo.attach(LID_SERVO_PIN);
  lidServo.write(0);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! IP address: ");
  Serial.println(WiFi.localIP());   // <-- copy this IP into script.py's IOT_DEVICE_IP

  server.on("/status", handleStatus);
  server.on("/update", handleUpdate);
  server.begin();
}

void loop() {
  server.handleClient();

  long dist = measureDistanceCm();
  if (dist > 2 && dist < 15) {   // waste placed near the opening
    objectDetected = true;
  }

  delay(200);
}
