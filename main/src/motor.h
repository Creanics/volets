
#ifndef MOTOR_H
#define MOTOR_H

#include "enums.h"

class Motor {
  private:
    int pinMag;
    int pinIN1;
    int pinIN2;
    int pinMagDir;

    int speed;
    int margin = 10;

    motorSens sens;
    motorSens magSens;

    void runMotor();
    void setSens(motorSens sens);
  public:
    Motor();
    Motor(int pinIN1, int pinIN2, int speed, int pinMag, int pinMagDir, motorSens magSens = CW);
    
    int getPosition();
    
    void stop();
    void setSpeed(int speed);
    void moveTo(int targetPos);
};

#endif