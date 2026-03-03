
#ifndef MENU_ITEM_H
#define MENU_ITEM_H

class MenuItem {
  private:
    bool _selected;
    char _label[20];
    void (*callbackFn)();   // pointeur vers fonction void f()
  public:
    void select(bool selected = true);
    MenuItem();
    MenuItem(const char* label, void (*cBackFn)(), bool selected = false);

    bool isSelected();
    char* getLabel();
    void execute();
};

#endif