#ifndef MOTOR_MANAGER_H
#define MOTOR_MANAGER_H

enum Position {
  LEFT,
  RIGHT,
  ALL
};

int pinLeft = A0;
int pinRight = A1;


class MotorManager {
  private:
    int position[2]; // [12,13]

  public:
    MotorManager() : position{0, 0} {
      pins.addInput(pinLeft);
      pins.addInput(pinRight);
    }

    void init() {}

    
    int left() const {
      updatePos(LEFT);
      return position[0];
    }
    int right() const {
      updatePos(RIGHT);
      return position[1];
    }

    void updatePos(Position pos){
      int value = 0;
      #ifdef RANDOM
        if(rotaryPos > 0){
          int direction = random(0, 2) ? 1 : -1;
          int current = position[pos];
          int amplitude = 10;
          int step = random(0, amplitude +1); 
          while (current + (direction * step) < 0 || rotaryPos < current + (direction * step) ){
            step = random(0, amplitude +1); 
          }

          value = current + (direction * step);
        }
      #else
        if(pos == LEFT) value = analogRead(pinLeft);
        else value = analogRead(pinRight);
      #endif
      position[pos] = value;
    }
};

MotorManager motorManager;

#endif