#include <Arduino.h>
#include <cstring>
#include <EEPROM.h>

#include "./menuItem.h"
#include "../config.h"

MenuItem::MenuItem(const char* label, void (*cBackFn)(), bool hasSecondAction, void (*cBackFn2)(int), int defaultValueSecondAction)
  : hasSecondAction(hasSecondAction), callbackFn(cBackFn), secondActionFn(cBackFn2), defaultValueSecondAction(defaultValueSecondAction) {
  std::strncpy(_label, label ? label : "", sizeof(_label) - 1);
  _label[sizeof(_label) - 1] = '\0';

}

void MenuItem::execute() {
  if (callbackFn) callbackFn();
}
void MenuItem::executeSecondAction(int value) {
  if (secondActionFn) secondActionFn(value);
}
char* MenuItem::getLabel() {
  return this->_label;
}

void MenuItem::saveConfig() {
  int addr = 0;
  EEPROM.write(addr, defaultValueSecondAction);
}
void MenuItem::loadConfig() {
  if(EEPROM.length() > 0){
    int addr = 0;
    if(EEPROM.read(addr) != 0 )
    defaultValueSecondAction = EEPROM.read(addr);
  }
}