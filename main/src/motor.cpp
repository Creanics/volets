#include <Arduino.h>

#include "./motor.h"

// ===== PRIVATE ======================

void Motor::runMotor() {
  switch (sens) {
    case CW:
      analogWrite(pinIN1, 0);
      analogWrite(pinIN2, speed);
    case STOP:
      analogWrite(pinIN1, 0);
      analogWrite(pinIN2, 0);
    case CCW:
      analogWrite(pinIN1, speed);
      analogWrite(pinIN2, 0);
  }
}
void Motor::setSens(motorSens newSens) {
  sens = newSens;
}

// ===== PUBLIC =======================
void Motor::setSpeed(int newSpeed) {
  speed = newSpeed;
  runMotor();
}
void Motor::moveTo(int targetPos) {
  
  int currentPos = analogRead(A0);

  if (targetPos - margin < currentPos && currentPos < targetPos + margin) return;

  if(currentPos > targetPos) sens = CW;
  else sens = CCW;

  runMotor();

  while(currentPos < targetPos - margin || targetPos + margin < currentPos){
    currentPos = analogRead(pinMag);
  }

  stop();
}
void Motor::stop() {
  sens = STOP;
  runMotor();
}

int Motor::getPosition() {
  int val = analogRead(pinMag);
  return val;
}


// ===== CONSTRUCTEUR =================
Motor::Motor(int pinIN1, int pinIN2, int speed, int pinMag, int pinMagDir, motorSens magSens)
  : pinIN1(pinIN1), pinIN2(pinIN2), speed(speed), pinMag(pinMag), pinMagDir(pinMagDir), magSens(magSens) {
    pinMode(pinMag, INPUT);
    pinMode(pinIN1, OUTPUT);
    pinMode(pinIN2, OUTPUT);
    pinMode(pinMagDir, OUTPUT);

    if(magSens = CW) digitalWrite(pinMagDir, HIGH);
    else digitalWrite(pinMagDir, LOW);
  }
