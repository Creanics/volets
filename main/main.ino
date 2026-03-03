/////////////////////////////////////////////////////////////////

// #include "Button2.h"; //  https://github.com/LennartHennigs/Button2
// #include "Rotary.h";

/////////////////////////////////////////////////////////////////


/////////////////////////////////////////////////////////////////

// Rotary rot;
// Button2 PUSH;    // https://github.com/LennartHennigs/Button2

/////////////////////////////////////////////////////////////////

#include "./config.h";
#include "./src/menu.h";

Menu menu;

void setup() {
  #ifdef DEBUG
    Serial.begin(9600);
    while(!Serial);
  #endif

  // PUSH.begin(BUTTON_PIN);
  // PUSH.setTapHandler(click);
  // b.setLongClickHandler(resetPosition);

  // rot.begin(ROTARY_PIN1, ROTARY_PIN2, CLICKS_PER_STEP, MIN_POS, MAX_POS, START_POS, INCREMENT);

  // rot.setChangedHandler(rotate);
  // rot.setLeftRotationHandler(showDirection);
  // rot.setRightRotationHandler(showDirection);
}

void loop() {
  menu.handle();
  // rot.loop();
  // PUSH.loop();
}

/////////////////////////////////////////////////////////////////

// on change
// void rotate(Rotary& rot) {
//   Serial.print("===== ");
//   Serial.print(rot.getPosition());
//   Serial.println(" =====");

//   if(rot.getPosition() == rot.getUpperBound()) rot.resetPosition(rot.getLowerBound() + 1);
//   else if(rot.getPosition() == rot.getLowerBound()) rot.resetPosition(rot.getUpperBound() - 1);
// }

// // on left or right rotation
// void showDirection(Rotary& rot) {
//   Serial.println(rot.directionToString(rot.getDirection()));
// }

// // single click
// void click(Button2& btn) {
//   Serial.println("Click!");
// }

// // long click
// void resetPosition(Button2& btn) {
//   rot.resetPosition();
//   Serial.println("Reset!");
// }

/////////////////////////////////////////////////////////////////