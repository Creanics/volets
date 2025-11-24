typedef void (*ActionFn)(); // Type pour les fonctions d'action
bool waitRelease;

struct MenuItem {
  const char* label;
  ActionFn action;
};

class Menu {
  private:
    MenuItem* items;     // Tableau des items
    int size;            // Nombre d'items
    int index;           // Index courant
    unsigned long lastMillis;
    int menuTime;        // Durée d'affichage du menu en ms
    bool show;

  public:
    Menu(MenuItem* itemsArray, int arraySize, int displayTime)
      : items(itemsArray), size(arraySize), index(0), menuTime(displayTime), lastMillis(0) {}

    void next() {
      if (index + 1 < size) index += 1;
      else index = 0;
    }

    void prev() {
      if (index - 1 >= 0) index -= 1;
      else index = size - 1;
    }

    void draw() {
      u8g2.clearBuffer();
      for (int i = 0; i < size; i++) {
        if (i == index) {
          u8g2.setDrawColor(1);  // texte sélectionné
          u8g2.drawBox(0, i * (fontsDim[FONT_SIZE][0]+1), LCDWIDTH - 2, fontsDim[FONT_SIZE][0]+1);
          u8g2.setDrawColor(0);  // texte sur fond blanc
        } else {
          u8g2.setDrawColor(1);  // texte normal
        }
        u8g2.setCursor(2, i * (fontsDim[FONT_SIZE][0]+1) + fontsDim[FONT_SIZE][0]);
        u8g2.print(items[i].label);
      }
      u8g2.sendBuffer();
    }

    void runAction() {
      items[index].action();
    }

    void handle() {
      index = 0;
      lastMillis = millis();
      waitRelease = true;   // ⛔ Bloquer les clics tant que pas relâché
      displayMenuLoop();
      lastMillis = millis() - 1;
    }
    
    bool handleClicks() {
      bool backStatus = !digitalRead(PIN_BACK);
      bool pushStatus = !digitalRead(PIN_PUSH);
      bool conStatus  = !digitalRead(PIN_CON);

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
    
    void displayMenuLoop() {
      show = true;

      while (show && millis() - lastMillis < menuTime) {
        draw();
        delay(50);

        // 👉 Appel interne de la méthode handleClicks()
        show = handleClicks();
      }
      show = false;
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

    bool isDisplayed(){
      return show;
    }
};
