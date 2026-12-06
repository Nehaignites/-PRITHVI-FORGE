#include <Servo.h>

Servo lidServo;

// Pin configuration
const int SERVO_PIN = 9;

// Servo positions
const int LID_OPEN = 90;
const int LID_CLOSED = 0;

// Lid timing
const unsigned long OPEN_TIME = 5000;

// Household identification
String householdIDs[] = {
  "HOUSE1",
  "HOUSE2",
  "HOUSE3",
  "HOUSE4"
};

const int totalHouses = 4;

void setup() {
  Serial.begin(9600);

  lidServo.attach(SERVO_PIN);
  lidServo.write(LID_CLOSED);

  Serial.println("COMMUNITY DUSTBIN READY");
}

void loop() {

  if (Serial.available() > 0) {

    String scannedID = Serial.readStringUntil('\n');
    scannedID.trim();

    int houseIndex = findHouse(scannedID);

    if (houseIndex != -1) {

      Serial.print("ACCESS_GRANTED:");
      Serial.println(scannedID);

      openLid();

      delay(OPEN_TIME);

      closeLid();

      Serial.print("STATUS_DONE:");
      Serial.println(scannedID);

    } else {

      Serial.println("ACCESS_DENIED:UNKNOWN_HOUSE");

    }
  }
}

int findHouse(String scannedID) {

  for (int i = 0; i < totalHouses; i++) {

    if (scannedID == householdIDs[i]) {
      return i;
    }
  }

  return -1;
}

void openLid() {
  lidServo.write(LID_OPEN);
}

void closeLid() {
  lidServo.write(LID_CLOSED);
}