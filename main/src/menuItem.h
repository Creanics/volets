
#ifndef MENU_ITEM_H
#define MENU_ITEM_H

#include <string.h>

class MenuItem {
private:
  void callbackFn();

  char name[];
  bool selected = false;
public:
  MenuItem();

  void execute();
};

#endif