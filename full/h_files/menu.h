#ifndef MENU_H
#define MENU_H

bool waitRelease;

class Menu {
private:
  MenuItem* items;  // Tableau des items
  int size;         // Nombre d'items
  int index;        // Index courant
  int lastIndex;        // Index précédent
  unsigned long lastMillis;
  int menuTime;  // Durée d'affichage du menu en ms
  bool show;

public:
  Menu(MenuItem* itemsArray, int arraySize, int displayTime)
    : items(itemsArray), size(arraySize), index(0), menuTime(displayTime), lastMillis(0), lastIndex(-1) {}

  void setItems(MenuItem* itemsArray){
    items = itemsArray
    size = sizeof(itemsArray) / sizeof(MenuItem)
  }

  void next() {
    if (index + 1 < size) index += 1;
    else index = 0;
  }

  void prev() {
    if (index - 1 >= 0) index -= 1;
    else index = size - 1;
  }

  void draw() {
    if (index != lastIndex) {   // redessine uniquement si l'index a changé
      display.list(items, size, index);
      display.display();        // envoie seulement si besoin
      lastIndex = index;
    }
  }

  void runAction() {
    items[index].action();
  }

  void open() {
    index = 0;
    lastIndex = -1;
    show = true;
    waitRelease = true;
    lastMillis = millis();
  }
  void close() { 
    show = false;
  }

  bool handleClicks() {
    bool backStatus = !digitalRead(PIN_BACK);
    bool pushStatus = !digitalRead(PIN_PUSH);
    bool conStatus = !digitalRead(PIN_CON);

    bool anyPressed = backStatus || pushStatus || conStatus;

    // ⛔ Tant que le bouton utilisé pour ouvrir le menu n'est pas relâché
    if (waitRelease) {
      if (!anyPressed) {
        waitRelease = false;  // 👍 Débloqué
      }
      return true;  // continuer l'affichage, mais IGNORER les clics
    }

    // BACK → quitter
    if (backStatus) {
      return false;
    }

    // PUSH / CONF → exécuter action
    if (pushStatus || conStatus) {
      runAction();
    }

    return true;
  }

  void update() {
    if (!show) return;

    draw();

    if (!handleClicks()) {
        close();
        return;
    }

    if (millis() - lastMillis > menuTime) {
        close();
        return;
    }
  }

  void setMenuTime(int t) {
    menuTime = t;
  }
  void setLastMillis() {
    lastMillis = millis();
  }

  int getIndex() {
    return index;
  }

  bool isDisplayed() {
    return show;
  }
};

Menu myMenu([], 0, 5000);


#endif