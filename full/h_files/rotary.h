#ifndef ROTARY_H
#define ROTARY_H

#include <Rotary.h>

Rotary r = Rotary(PIN_TRB, PIN_TRA);

int rotaryPos = 0;
int rotarySteps = 5;

void rotateISR() {
  unsigned char result = r.process();
  if (result) {
    if (result == DIR_CW) {
      if(myMenu.isDisplayed()) myMenu.next();
      else rotaryPos += rotarySteps;
    } else {
      if(myMenu.isDisplayed()) myMenu.prev();
      else if (rotaryPos - rotarySteps >= 0){
        rotaryPos -= rotarySteps;
      }
    }
  }
}

#endif