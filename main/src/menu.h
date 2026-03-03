#ifndef MENU_H
#define MENU_H

#include "Button2.h"
#include "Rotary.h"
#include "./display.h"

class Menu {
private:
  static Menu* instance;

  int selected;

  Button2 BckBtn;
  Button2 PshBtn;
  Button2 ConBtn;

  void click(Button2 &btn);
  void checkVars();

  Rotary rotary;
  static void RotaryRotate(Rotary& rot);
  
  Display& display;
  void show();

public:
  Menu(Display& display);
  void init();
  void handle();
};

#endif