
#ifndef MENU_ITEM_H
#define MENU_ITEM_H

class MenuItem {
  private:
    char _label[20];
    void (*callbackFn)();   // pointeur vers fonction void f()
  public:
    bool hasCallBckFnAction;
    MenuItem();
    MenuItem(const char* label, void (*cBackFn)(), bool hasCallBckFnAction = false);

    char* getLabel();
    void execute();
};

#endif