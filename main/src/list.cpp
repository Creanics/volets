#include <Arduino.h>
#include "list.h"

void ListItem::select(bool selected){
  this->_selected = selected;
}

ListItem::ListItem() { // Constructeur par défaut
  this->_selected = false;
  this->_label[0] = '\0';
}
ListItem::ListItem(const char* name, bool selected){
  this->_selected = selected;

  strncpy(this->_label, name, sizeof(this->_label) - 1);
  this->_label[sizeof(this->_label) - 1] = '\0'; // sécurité
}
bool ListItem::isSelected(){
  return this->_selected;
}
char* ListItem::getLabel(){
  return this->_label;
}