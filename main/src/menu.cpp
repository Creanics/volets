#include <Arduino.h>
#include "Button2.h"
#include "Rotary.h"

#include "menu.h"
#include "./utils.h"
#include "./display.h"
#include "./list.h"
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

  if(!instance->_inCbkFn){
    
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

    instance->_selected = position;
    instance->displayList();
    return;
  }else{
    if (position == -1) {
      instance->_inputValue--;
    }
    else if (position == 1) {
      instance->_inputValue++;
    }
    position = 0;
    rot.resetPosition(position, false);

    instance->_items[instance->_selected].executeSecondAction(instance->_inputValue);
    
    // SerialPrint("Value: ");
    // SerialPrintLn(instance->_inputValue);
  }


}

void Menu::displayList(){
  int limit = 4;

  int min = (_selected / limit) * limit;
  int max = min + limit - 1;
  if (max >= _itemsCount) max = _itemsCount - 1;

  ListItem list[4];
  int n = 0;
  for (int i = min; i <= max; i++) {
    list[n++] = ListItem(_items[i].getLabel()); // n = 0..3
  }

  display.list(list, n, _selected - min); // index sélectionné local

  
}

void Menu::handle(){
  // BckBtn.loop();
  PshBtn.loop();
  // ConBtn.loop();
  rotary.loop();
}

Menu::Menu(Display& disp, MenuItem* items, int itemCount)  // reçoit un Display
  : display(disp), _items(items), _itemsCount(itemCount)
{
  instance = this;

  checkVars();

  _selected = 0;
  _indexMax = _itemsCount;

  // == Handle Buttons ====

  // BckBtn.begin(BACK_BTN_PIN);
  PshBtn.begin(PUSH_BTN_PIN);
  // ConBtn.begin(CONFIRM_BTN_PIN);

  // BckBtn.setTapHandler([this](Button2 &btn){
  //   this->click(btn);
  // });
  PshBtn.setTapHandler([this](Button2 &btn){
    SerialPrintLn("PshBtn");
    // MenuItem& Item = !this->_inCbkFn ? this->_items[_selected] : this->_items[_saveIndex];
    MenuItem& Item = this->_items[_selected];

    if(!Item.hasSecondAction){
      Item.execute();
    }else{
      if(!_inCbkFn){
        _inCbkFn = true;
        _inputValue = Item.defaultValueSecondAction;
        _items[_selected].executeSecondAction(_inputValue);
      }else{
        Item.defaultValueSecondAction = _inputValue;
        Item.saveConfig();
        Item.execute();

        _inCbkFn = false;
        displayList();
      }
    }

    // if(!Item.hasCallBckFnAction){
    //   Item.execute();
    // }else{

    //   if(!this->_inCbkFn){
    //     this->_saveIndex = _selected;
    //     this->_selected = 0;
        
    //     this->_inCbkFn = true;
    //     this->_inputValue = this->rotary.getPosition();
    //     SerialPrint("Mode input ON, value=");
    //     SerialPrintLn(this->_inputValue);
    //     return;
    //   }

    //   Item.execute();
    //   this->_inCbkFn = false;
    //   this->_selected = _saveIndex;
    //   this->rotary.resetPosition(this->_selected, false);
    //   this->displayList();
    // }
  });
  // ConBtn.setTapHandler([this](Button2 &btn){
  //   this->click(btn);
  // });

  // == Handle Rotary ====

  SerialPrintLn(_indexMin);
  SerialPrintLn(_indexMax);
  rotary.begin(ROTARY_PIN1, ROTARY_PIN2, CLICKS_PER_STEP, _indexMin, _indexMax, START_POS, INCREMENT);
  rotary.setChangedHandler(RotaryRotate);
  displayList();
}

int Menu::getInputValue(){
  if (!instance) return 0;
  return instance->_inputValue;
}
