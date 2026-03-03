
#ifndef MENU_H
#define MENU_H

#include "Button2.h"
#include "Rotary.h"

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

  void display();
public:
  Menu();
  void handle();
};

#endif