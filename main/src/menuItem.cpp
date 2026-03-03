#include <Arduino.h>
#include <cstring>

#include "./menuItem.h"
#include "../config.h"


MenuItem::MenuItem(const char* label, void (*cBackFn)(), bool selected)
  : _selected(selected), callbackFn(cBackFn) {
  std::strncpy(_label, label ? label : "", sizeof(_label) - 1);
  _label[sizeof(_label) - 1] = '\0';

}

void MenuItem::execute() {
  if (callbackFn) callbackFn();
}
void MenuItem::select(bool selected) {
  this->_selected = selected;
}
bool MenuItem::isSelected() {
  return this->_selected;
}
char* MenuItem::getLabel() {
  return this->_label;
}
