#define CUSTOM_SETTINGS
#define INCLUDE_GAMEPAD_MODULE
#define INCLUDE_TERMINAL_MODULE
#include <DabbleESP32.h>

// --- Motor Pin Configuration ---
int enableRightMotor = 22; 
int rightMotorPin1 = 16;
int rightMotorPin2 = 17;

int enableLeftMotor = 23;
int leftMotorPin1 = 18;
int leftMotorPin2 = 19;

#define MAX_MOTOR_SPEED 180  
const int PWMFreq = 1000;
const int PWMResolution = 8;
const int rightMotorPWMSpeedChannel = 4;
const int leftMotorPWMSpeedChannel = 5;

// --- Sensor Pins ---
#define TRIG_PIN 4      
#define ECHO_PIN 2      
#define PIR_PIN 26      
#define GAS_PIN 34      

// ✅ Only one IR fire sensor is used (Pin 32)
#define FIRE_IR_PIN 32   

unsigned long previousMillis = 0;
const long interval = 500; 

void setup() {
  Serial.begin(115200);

  // Motor setup
  pinMode(enableRightMotor, OUTPUT);
  pinMode(rightMotorPin1, OUTPUT);
  pinMode(rightMotorPin2, OUTPUT);
  pinMode(enableLeftMotor, OUTPUT);
  pinMode(leftMotorPin1, OUTPUT);
  pinMode(leftMotorPin2, OUTPUT);

  ledcSetup(rightMotorPWMSpeedChannel, PWMFreq, PWMResolution);
  ledcSetup(leftMotorPWMSpeedChannel, PWMFreq, PWMResolution);
  ledcAttachPin(enableRightMotor, rightMotorPWMSpeedChannel);
  ledcAttachPin(enableLeftMotor, leftMotorPWMSpeedChannel);

  // Sensor setup
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(PIR_PIN, INPUT);
  pinMode(GAS_PIN, INPUT);
  
  // ✅ Fire sensor setup
  pinMode(FIRE_IR_PIN, INPUT);

  Dabble.begin("RescueRobot"); 
  Serial.println("Robot Started (Single Fire Sensor)...");
}

void loop() {
  Dabble.processInput(); 

  // --- Motor Control ---
  int rightSpeed = 0;
  int leftSpeed = 0;

  if (GamePad.isUpPressed()) {
    rightSpeed = MAX_MOTOR_SPEED;
    leftSpeed = MAX_MOTOR_SPEED;
  } 
  else if (GamePad.isDownPressed()) {
    rightSpeed = -MAX_MOTOR_SPEED;
    leftSpeed = -MAX_MOTOR_SPEED;
  } 
  else if (GamePad.isLeftPressed()) {
    rightSpeed = MAX_MOTOR_SPEED;
    leftSpeed = -MAX_MOTOR_SPEED;
  } 
  else if (GamePad.isRightPressed()) {
    rightSpeed = -MAX_MOTOR_SPEED;
    leftSpeed = MAX_MOTOR_SPEED;
  }

  rotateMotor(rightSpeed, leftSpeed);

  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    sendSensorsToApp(); 
  }
}

// --- Sensor Data Display ---
void sendSensorsToApp() {
  // 1. Measure distance
  digitalWrite(TRIG_PIN, LOW); 
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); 
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  long duration = pulseIn(ECHO_PIN, HIGH, 30000); 
  
  Terminal.print("D:");
  if (duration == 0) {
    Terminal.print("Err"); 
  } else {
    long distance = duration / 58.2;
    Terminal.print(distance);
    Terminal.print("cm");
  }

  // ✅ 2. Fire detection (only checks pin 32)
  if (digitalRead(FIRE_IR_PIN) == LOW) {
    Terminal.print(" | 🔥 FIRE!");
  }

  // 3. Other sensors
  if (analogRead(GAS_PIN) > 2000) Terminal.print(" | ☣️ GAS!");
  if (digitalRead(PIR_PIN) == HIGH) Terminal.print(" | 🏃 HUMAN!");
  
  Terminal.println(); 
}

void rotateMotor(int rightMotorSpeed, int leftMotorSpeed) {
  if (rightMotorSpeed < 0) {
    digitalWrite(rightMotorPin1, LOW); 
    digitalWrite(rightMotorPin2, HIGH);    
  } 
  else if (rightMotorSpeed > 0) {
    digitalWrite(rightMotorPin1, HIGH); 
    digitalWrite(rightMotorPin2, LOW);       
  } 
  else {
    digitalWrite(rightMotorPin1, LOW); 
    digitalWrite(rightMotorPin2, LOW);       
  }
  
  if (leftMotorSpeed < 0) {
    digitalWrite(leftMotorPin1, LOW); 
    digitalWrite(leftMotorPin2, HIGH);    
  } 
  else if (leftMotorSpeed > 0) {
    digitalWrite(leftMotorPin1, HIGH); 
    digitalWrite(leftMotorPin2, LOW);       
  } 
  else {
    digitalWrite(leftMotorPin1, LOW); 
    digitalWrite(leftMotorPin2, LOW);       
  }
  
  ledcWrite(rightMotorPWMSpeedChannel, abs(rightMotorSpeed));
  ledcWrite(leftMotorPWMSpeedChannel, abs(leftMotorSpeed));  
}
