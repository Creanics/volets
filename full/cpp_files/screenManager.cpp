
#ifndef SCREEN_MANAGER_CPP
#define SCREEN_MANAGER_CPP

#include "../h_files/screenManager.h"

// ------------------------------------------------------
// INITIALISATION
// ------------------------------------------------------
void ScreenManager::init() {
    showHome();  // démarre sur l'écran d’accueil (équivalent de ton turnOn)
}

// ------------------------------------------------------
// APPELÉ LORS D’UN APPUI BOUTON
// ------------------------------------------------------
void ScreenManager::onButtonPress() {
    switch (state) {
        case SCREEN_OFF:
            showHome();
            break;

        case SCREEN_HOME:
            showMenu();
            break;

        case SCREEN_MENU:
            showHome();
            break;
    }
}

// ------------------------------------------------------
// APPELÉ DANS LOOP POUR GÉRER LES TIMERS
// ------------------------------------------------------
void ScreenManager::update() {
    unsigned long now = millis();

    switch (state) {
        case SCREEN_HOME:
            if (now - stateStart > getScreenTime()) {
                turnOff();
            }
            break;

        case SCREEN_MENU:
            if (now - stateStart > getMenuTime()) {
                showHome();
            }
            break;

        default:
            break;
    }
}

// ------------------------------------------------------
// RENVOIE SI L’ÉCRAN EST ALLUMÉ
// ------------------------------------------------------
bool ScreenManager::isOn() const {
    return state != SCREEN_OFF;
}

// ------------------------------------------------------
// FONCTIONS PRIVÉES POUR CHANGER D’ÉTAT
// ------------------------------------------------------
void ScreenManager::showHome() {
    display.on();        // à adapter selon ton lib d'écran
    display.showHome();  // idem
    state = SCREEN_HOME;
    stateStart = millis();
}

void ScreenManager::showMenu() {
    display.on();        // garantit que l’écran est allumé
    display.showMenu();  // affiche ton menu
    state = SCREEN_MENU;
    stateStart = millis();
}

void ScreenManager::turnOff() {
    display.off();
    state = SCREEN_OFF;
}

// ------------------------------------------------------
// RACCOURCIS POUR LA CONFIG
// ------------------------------------------------------
unsigned long ScreenManager::getScreenTime() {
    return configManager.get().screenTime.value;  // screentime
}

unsigned long ScreenManager::getMenuTime() {
    return configManager.get().menuTime.value;    // menutime
}

#endif
