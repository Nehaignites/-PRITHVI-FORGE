/*
   HYDROTECH
   Automated Water-Surface Waste Collection Robot

   Controller: NodeMCU ESP8266
   Motor Drivers: 2 x L298N
   Sensor: HC-SR04

   Reconstructed Prototype Firmware
*/

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ======================================
// 1. WIFI CONFIGURATION
// ======================================

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

ESP8266WebServer server(80);


// ======================================
// 2. MOTOR PIN CONFIGURATION
// ======================================

// L298N DRIVER 1: PADDLE WHEELS

#define LEFT_IN1 D1
#define LEFT_IN2 D2

#define RIGHT_IN1 D5
#define RIGHT_IN2 D6


// L298N DRIVER 2: CONVEYOR

#define CONVEYOR_IN1 D7
#define CONVEYOR_IN2 D0


// ======================================
// 3. ULTRASONIC SENSOR
// ======================================

// GPIO15 is used for TRIG.
// GPIO3 (RX) is used for ECHO.

#define TRIG_PIN D8
#define ECHO_PIN 3

const int DETECTION_DISTANCE = 15;
const int RESET_DISTANCE = 20;


// ======================================
// 4. SYSTEM VARIABLES
// ======================================

bool conveyorState = false;
bool objectPreviouslyDetected = false;

String currentMovement = "STOP";


// ======================================
// 5. PADDLE MOTOR CONTROL
// ======================================

void leftForward() {
  digitalWrite(LEFT_IN1, HIGH);
  digitalWrite(LEFT_IN2, LOW);
}

void leftBackward() {
  digitalWrite(LEFT_IN1, LOW);
  digitalWrite(LEFT_IN2, HIGH);
}

void leftStop() {
  digitalWrite(LEFT_IN1, LOW);
  digitalWrite(LEFT_IN2, LOW);
}


void rightForward() {
  digitalWrite(RIGHT_IN1, HIGH);
  digitalWrite(RIGHT_IN2, LOW);
}

void rightBackward() {
  digitalWrite(RIGHT_IN1, LOW);
  digitalWrite(RIGHT_IN2, HIGH);
}

void rightStop() {
  digitalWrite(RIGHT_IN1, LOW);
  digitalWrite(RIGHT_IN2, LOW);
}


// ======================================
// 6. CONVEYOR CONTROL
// ======================================

void conveyorOn() {

  digitalWrite(CONVEYOR_IN1, HIGH);
  digitalWrite(CONVEYOR_IN2, LOW);

  conveyorState = true;
}

void conveyorOff() {

  digitalWrite(CONVEYOR_IN1, LOW);
  digitalWrite(CONVEYOR_IN2, LOW);

  conveyorState = false;
}


// ======================================
// 7. ROBOT MOVEMENT
// ======================================

void moveForward() {

  leftForward();
  rightForward();

  currentMovement = "FORWARD";
}

void moveBackward() {

  leftBackward();
  rightBackward();

  currentMovement = "BACKWARD";
}

void turnLeft() {

  leftStop();
  rightForward();

  currentMovement = "LEFT";
}

void turnRight() {

  leftForward();
  rightStop();

  currentMovement = "RIGHT";
}

void stopRobot() {

  leftStop();
  rightStop();

  currentMovement = "STOP";
}


// ======================================
// 8. ULTRASONIC DISTANCE MEASUREMENT
// ======================================

float getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 25000);

  if (duration == 0) {
    return -1;
  }

  float distance = duration * 0.0343 / 2;

  return distance;
}


// ======================================
// 9. AUTOMATIC OBJECT DETECTION
// ======================================

void checkForObjects() {

  float distance = getDistance();

  if (distance > 0 && distance <= DETECTION_DISTANCE) {

    if (!objectPreviouslyDetected) {

      conveyorOn();

      Serial.println("Object detected!");
      Serial.println("Conveyor activated automatically.");

      objectPreviouslyDetected = true;
    }
  }

  else if (distance < 0 || distance > RESET_DISTANCE) {

    objectPreviouslyDetected = false;
  }
}


// ======================================
// 10. REMOTE CONTROL WEBPAGE
// ======================================

const char webpage[] PROGMEM = R"rawliteral(

<!DOCTYPE html>
<html>

<head>

<meta name="viewport" content="width=device-width, initial-scale=1">

<title>HydroTech Control</title>

<style>

body {
  font-family: Arial, sans-serif;
  background: #eaf4f4;
  text-align: center;
  padding: 20px;
}

.container {
  max-width: 400px;
  margin: auto;
  padding: 20px;
  background: white;
  border-radius: 15px;
}

h1 {
  color: #087e8b;
}

button {
  width: 105px;
  height: 55px;
  margin: 5px;
  border: none;
  border-radius: 9px;
  font-size: 15px;
  font-weight: bold;
}

.movement {
  background: #087e8b;
  color: white;
}

.stop {
  background: #d62828;
  color: white;
}

.conveyor {
  background: #f4a261;
  color: black;
}

</style>

</head>

<body>

<div class="container">

<h1>HYDROTECH</h1>

<h3>Robot Movement</h3>

<div>
<button class="movement"
onclick="sendCommand('forward')">
Forward
</button>
</div>

<div>

<button class="movement"
onclick="sendCommand('left')">
Left
</button>

<button class="stop"
onclick="sendCommand('stop')">
Stop
</button>

<button class="movement"
onclick="sendCommand('right')">
Right
</button>

</div>

<div>

<button class="movement"
onclick="sendCommand('backward')">
Backward
</button>

</div>

<h3>Conveyor Control</h3>

<button class="conveyor"
onclick="sendCommand('conveyor/on')">
Conveyor ON
</button>

<button class="stop"
onclick="sendCommand('conveyor/off')">
Conveyor OFF
</button>

</div>

<script>

function sendCommand(command) {

  fetch('/' + command)
    .catch(error => console.log(error));

}

</script>

</body>

</html>

)rawliteral";


// ======================================
// 11. WEB SERVER COMMANDS
// ======================================

void setupWebServer() {

  server.on("/", []() {

    server.send_P(200, "text/html", webpage);

  });


  server.on("/forward", []() {

    moveForward();

    server.send(200, "text/plain", "Moving Forward");

  });


  server.on("/backward", []() {

    moveBackward();

    server.send(200, "text/plain", "Moving Backward");

  });


  server.on("/left", []() {

    turnLeft();

    server.send(200, "text/plain", "Turning Left");

  });


  server.on("/right", []() {

    turnRight();

    server.send(200, "text/plain", "Turning Right");

  });


  server.on("/stop", []() {

    stopRobot();

    server.send(200, "text/plain", "Robot Stopped");

  });


  server.on("/conveyor/on", []() {

    conveyorOn();

    server.send(200, "text/plain", "Conveyor ON");

  });


  server.on("/conveyor/off", []() {

    conveyorOff();

    server.send(200, "text/plain", "Conveyor OFF");

  });


  server.onNotFound([]() {

    server.send(404, "text/plain", "Command Not Found");

  });


  server.begin();

  Serial.println("Web server started.");

}


// ======================================
// 12. SETUP
// ======================================

void setup() {

  Serial.begin(115200);


  // Configure paddle motor pins

  pinMode(LEFT_IN1, OUTPUT);
  pinMode(LEFT_IN2, OUTPUT);

  pinMode(RIGHT_IN1, OUTPUT);
  pinMode(RIGHT_IN2, OUTPUT);


  // Configure conveyor pins

  pinMode(CONVEYOR_IN1, OUTPUT);
  pinMode(CONVEYOR_IN2, OUTPUT);


  // Configure ultrasonic sensor

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);


  // Stop all motors initially

  stopRobot();
  conveyorOff();


  // Connect to Wi-Fi

  WiFi.begin(ssid, password);

  Serial.println("Connecting to Wi-Fi...");

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);

    Serial.print(".");

  }

  Serial.println();

  Serial.println("Wi-Fi Connected!");


  // Display IP address

  Serial.print("IP Address: ");

  Serial.println(WiFi.localIP());


  // Start web server

  setupWebServer();

}


// ======================================
// 13. MAIN LOOP
// ======================================

void loop() {

  server.handleClient();

  checkForObjects();

}