#include <Servo.h>

// --- IR Flame Sensor Pins ---
#define LEFT_IR_PIN   2
#define RIGHT_IR_PIN  3

// --- Relay & Servo Pins ---
#define RELAY_PIN     8
#define SERVO_PIN     9

// --- Servo Angles ---
const int SERVO_CENTER = 90;   // Neutral position
const int SERVO_LEFT   = 150;  // Spray towards left
const int SERVO_RIGHT  = 30;   // Spray towards right

// Most relay modules are active LOW
// LOW  = Pump ON
// HIGH = Pump OFF
void pumpOn()  { digitalWrite(RELAY_PIN, LOW); }
void pumpOff() { digitalWrite(RELAY_PIN, HIGH); }

Servo nozzle;

void setup() {
  Serial.begin(9600);

  // IR sensor inputs
  pinMode(LEFT_IR_PIN, INPUT);
  pinMode(RIGHT_IR_PIN, INPUT);

  // Relay output
  pinMode(RELAY_PIN, OUTPUT);
  pumpOff();   // Ensure pump is OFF at startup

  // Servo setup
  nozzle.attach(SERVO_PIN);
  nozzle.write(SERVO_CENTER);

  Serial.println("UNO Fire Unit Ready");
}

void loop() {
  // Most IR flame sensors output LOW when fire is detected
  bool leftDetected  = (digitalRead(LEFT_IR_PIN) == LOW);
  bool rightDetected = (digitalRead(RIGHT_IR_PIN) == LOW);

  if (leftDetected || rightDetected) {
    pumpOn();          // Start water pump
    delay(200);        // Short stabilization delay

    // Decide spray direction
    if (leftDetected && !rightDetected)
      nozzle.write(SERVO_LEFT);
    else if (rightDetected && !leftDetected)
      nozzle.write(SERVO_RIGHT);
    else
      nozzle.write(SERVO_CENTER); // Fire detected on both sides
  } 
  else {
    pumpOff();                 // No fire detected
    nozzle.write(SERVO_CENTER);
  }

  delay(80);  // Loop delay for stability
}
