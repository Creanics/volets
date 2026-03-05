#ifndef MENU_H
#define MENU_H

#include "Button2.h"
#include "Rotary.h"
#include "./display.h"
#include "./menuItem.h"

class Menu {
private:
  static Menu* instance;
  MenuItem* _items;

  int _itemsCount;
  int _selected;

  int _indexMin = -1;
  int _indexMax = 0;
  int _inputValue = 0;
  int _saveIndex = 0;

  bool _inCbkFn = false;

  Button2 BckBtn;
  Button2 PshBtn;
  Button2 ConBtn;

  void click(Button2 &btn);
  void checkVars();

  Rotary rotary;
  static void RotaryRotate(Rotary& rot);
  
  Display& display;
  void displayList();

public:
  Menu(Display& display, MenuItem* items, int itemsCount);
  void init();
  void handle();
  static int getInputValue();
};

#endif
