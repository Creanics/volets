#ifndef SCREEN_MANAGER_H
#define SCREEN_MANAGER_H

class ScreenManager {
public:
    void init();             // à appeler dans setup()
    void update();           // à appeler dans loop()
    void onButtonPress();    // à appeler quand le bouton est pressé

    bool isOn() const;

private:
    enum ScreenState {
        SCREEN_OFF,
        SCREEN_HOME,
        SCREEN_MENU
    };

    ScreenState state = SCREEN_OFF;
    unsigned long stateStart = 0;

    void showHome();
    void showMenu();
    void turnOff();

    // raccourcis vers la config (screenTime, menuTime)
    unsigned long getScreenTime();
    unsigned long getMenuTime();
};

ScreenManager screen;

#endif
