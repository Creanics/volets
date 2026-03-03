#include <Arduino.h>
#include "Button2.h"
#include "Rotary.h"

#include "menu.h"
#include "./utils.h"
#include "./display.h"
#include "../config.h"


Menu* Menu::instance = nullptr; // Pour pouvoir accéder aux valeurs depuis RotaryRotate à cause de la lib Rotary

void Menu::checkVars(){
  #ifndef ROTARY_PIN1
    #error("No ROTARY_PIN1")
  #endif
  #ifndef ROTARY_PIN2
    #error("No ROTARY_PIN2")
  #endif
  #ifndef CLICKS_PER_STEP
    #error("No CLICKS_PER_STEP")
  #endif
  #ifndef MIN_POS
    #error("No MIN_POS")
  #endif
  #ifndef MAX_POS
    #error("No MAX_POS")
  #endif
  #ifndef START_POS
    #error("No START_POS")
  #endif
  #ifndef INCREMENT
    #error("No INCREMENT")
  #endif
  #ifndef BACK_BTN_PIN
    #error("No BACK_BTN_PIN")
  #endif
  #ifndef PUSH_BTN_PIN
    #error("No PUSH_BTN_PIN")
  #endif
  #ifndef CONFIRM_BTN_PIN
    #error("No CONFIRM_BTN_PIN")
  #endif
}

void Menu::click(Button2 &btn) {
  if (&btn == &BckBtn) {
    Serial.println("Action BACK");
  } else if (&btn == &PshBtn) {
    Serial.println("Action PUSH");
  } else if (&btn == &ConBtn) {
    Serial.println("Action CONFIRM");
  }
}

void Menu::RotaryRotate(Rotary& rot){
  if (!instance) return;

  int position = rot.getPosition();
  const int minPos = rot.getLowerBound();
  const int maxPos = rot.getUpperBound();

  if (position == maxPos) {
    position = minPos + 1;
    rot.resetPosition(position, false);
  }
  else if (position == minPos) {
    position = maxPos - 1;
    rot.resetPosition(position, false);
  }

  SerialPrint("===== ");
  SerialPrint(position);
  SerialPrintLn(" =====");

  instance->selected = position;
}

void Menu::show(){
  display.clear();
  display.centerText(selected);
  display.display();
}

void Menu::handle(){
  // BckBtn.loop();
  // PshBtn.loop();
  // ConBtn.loop();
  rotary.loop();
  show();
}

Menu::Menu(Display& disp)  // reçoit un Display
  : display(disp)           // initialise la référence
{
  instance = this;

  checkVars();

  selected = 0;

  // == Handle Buttons ====

  BckBtn.begin(BACK_BTN_PIN);
  PshBtn.begin(PUSH_BTN_PIN);
  ConBtn.begin(CONFIRM_BTN_PIN);

  BckBtn.setTapHandler([this](Button2 &btn){
    this->click(btn);
  });
  PshBtn.setTapHandler([this](Button2 &btn){
    this->click(btn);
  });
  ConBtn.setTapHandler([this](Button2 &btn){
    this->click(btn);
  });

  // == Handle Rotary ====

  rotary.begin(ROTARY_PIN1, ROTARY_PIN2, CLICKS_PER_STEP, MIN_POS, MAX_POS, START_POS, INCREMENT);
  rotary.setChangedHandler(RotaryRotate);
}
