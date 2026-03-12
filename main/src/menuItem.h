
#ifndef MENU_ITEM_H
#define MENU_ITEM_H

class MenuItem {
  private:
    char _label[20];
    void (*callbackFn)();   // pointeur vers fonction void f()
    void (*secondActionFn)(int);   // pointeur vers fonction void f()
  public:
    int defaultValueSecondAction;
    bool hasSecondAction;
    MenuItem();
    MenuItem(const char* label, void (*cBackFn)(), bool hasSecondAction = false, void (*cBackFn2)(int) = nullptr, int defaultValueSecondAction = 0);

    char* getLabel();
    void execute();
    void executeSecondAction(int value);

    void saveConfig();
    void loadConfig();
};

#endif