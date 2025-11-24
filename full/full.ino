#include <Wire.h>
#include <U8g2lib.h>
#include <Rotary.h>
#include <math.h>

int pinLed1 = 8;
int pinLed2 = 9;
int pinLed3 = 10;


#include "vars.h"
#include "config.h"

unsigned long lastMillis = 0;
bool screenOn = true;  // Écran est allumé
bool menuOn = false;   // Menu est allumé
bool wasPressed = false;

#include "display.h"
#include "menu.h"
#include "menuActions.h"

Rotary r = Rotary(PIN_TRB, PIN_TRA);

volatile bool rotated = false;

int limits[] = { 0, 180 };

int rotaryPos = 0;
int rotarySteps = 5;
int rotarySens = 5;

bool screenWoken = false;
bool waitReleaseAfterWake = false;

//  ===== MENU ==========

MenuItem menuItems[] = {
  { "Bascule", blink1 },
  { "Favoris", blink2 },
  { "Parametres", blink3 },
  { "Usine", configReset },
};

Menu myMenu(menuItems, sizeof(menuItems)/sizeof(MenuItem), 5000 ); 

ActionFn actionHandlers[] = {
  actionNone,
  actionOpenClose,
  actionPreferred,
  [](){ myMenu.handle(); } // lambda pour inclure handleMenu
};

//  ===== MENU ==========

bool actionned() {
  return (!digitalRead(PIN_BACK) || !digitalRead(PIN_PUSH) || !digitalRead(PIN_CON) || rotated);
}

bool justPressed() {
  bool pressed = actionned();
  bool event = pressed && !wasPressed;  // transition
  wasPressed = pressed;
  return event;
}

void setup() {
  #ifdef DEBUG
    Serial.begin(9600);
    while (!Serial)
      ;
  #endif

  configManager.init();
  myMenu.setMenuTime(configManager.get().menuTime.value);

  pinMode(PIN_BACK, INPUT);
  pinMode(PIN_PUSH, INPUT);
  pinMode(PIN_CON, INPUT);

  pinMode(pinLed1, OUTPUT);
  pinMode(pinLed2, OUTPUT);
  pinMode(pinLed3, OUTPUT);
  #ifdef DEBUG
    Serial.println("INPUT OK");
  #endif

  u8g2.begin();        // initialisation de l'afficheur
  u8g2.clearBuffer();  // ça efface à la fois le buffer et l'écran

  attachInterrupt(digitalPinToInterrupt(PIN_TRA), rotateISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_TRB), rotateISR, CHANGE);

  #ifdef DEBUG
    Serial.println("Res");
    char txt[20];  // buffer pour stocker le texte
    sprintf(txt, "%dx%d", LCDWIDTH, LCDHEIGHT);

    Serial.print("SCREEN => ");
    Serial.println(txt);

    int lineL = 50;

    u8g2.clearBuffer();
    drawRect(0, 0, 123, 63);
    Serial.println("drawRect");
    centerText(txt);
    u8g2.sendBuffer();
    delay(2000);
  #endif


  #ifdef DEBUG
    u8g2.clearBuffer();
    Serial.println("Config");
    char textBuffer[10];
    itoa(configManager.get().screenTime.value, textBuffer, 10);
    centerText(textBuffer);
    u8g2.sendBuffer();

    int newTime = random(1000, 10000);
    Serial.print("old time => ");
    Serial.println(configManager.get().screenTime.value);
    Serial.print("new time => ");
    Serial.println(newTime);
    configManager.get().screenTime.value = newTime;
    configManager.saveUserConfig();

    delay(2000);
  #endif

  delay(1000);
}

void handleClicks() {
  bool backStatus = !digitalRead(PIN_BACK);
  bool pushStatus = !digitalRead(PIN_PUSH);
  bool conStatus = !digitalRead(PIN_CON);

  BtnAction action = NONE;  // 🔒 sécurité
  bool act = actionned();

  if (backStatus) {
    action = configManager.get().back.btnAction;
  } else if (pushStatus && screenOn) {
    action = configManager.get().push.btnAction;
  } else if (conStatus) {
    action = configManager.get().confirm.btnAction;
  }

  if (action != NONE) {
    actionHandlers[action]();
  }

  #ifdef DEBUG
    if (backStatus) Serial.println("BACK");
    if (pushStatus) Serial.println("PUSH");
    if (conStatus) Serial.println("CON");
  #endif
}

void loop() {

  bool pressed = justPressed();  // détecte un appui même écran OFF
  screenOn = millis() < lastMillis + configManager.get().screenTime.value;

  // 1️⃣ ÉCRAN OFF → un appui le rallume mais NE FAIT RIEN D’AUTRE
  if (!screenOn) {
    if (pressed) {
      lastMillis = millis();  // rallume l’écran
      screenWoken = true;     // indique qu'on vient de réveiller l'écran
      waitReleaseAfterWake = true;   // 🆕 bloque les interactions
    }

    // afficher écran OFF
    u8g2.clearBuffer();
    u8g2.sendBuffer();
    return;  // ⛔ STOP, ne pas gérer handleClicks() !
  }

  // 2️⃣ ÉCRAN ON depuis ce loop ?

  // si on vient juste de rallumer l'écran :
  if (screenWoken) {
    screenWoken = false;  // reset
    return;               // ⛔ NE PAS EXECUTER handleClicks ce tour-ci
  }
  if (waitReleaseAfterWake) {
    if (!actionned()) {
        waitReleaseAfterWake = false;  // on débloque quand TOUT est relâché
    } else {
        return;  // ⛔ NE PAS GÉRER LES CLICS
    }
  }

  // 3️⃣ ÉCRAN ON depuis un moment → ici seulement on gère les actions
  handleClicks();

  // ---- AFFICHAGE ----
  u8g2.clearBuffer();

  int left = 0;
  int right = 0;
  #ifdef AUTORUN
    if (rotaryPos + rotarySens > limits[1] || rotaryPos + rotarySens < limits[0]) {
      rotarySens *= -1;
    }
    rotaryPos += rotarySens;
  #endif
  #ifdef RANDOM
    left = random(left - rotarySens, left + rotarySens);     // position aléatoire entre 0 et rotaryPos
    right = random(right - rotarySens, right - rotarySens);  // position aléatoire entre 0 et rotaryPos
  #endif
  #ifndef RANDOM
    left = -rotaryPos;
    right = -180 + rotaryPos;
  #endif


  char bufferRot[3];
  char bufferLeft[3];
  char bufferRight[3];
  int rightPos = LCDWIDTH - 2;
  rightPos -= fontsDim[FONT_SIZE][1];
  if ((180 - abs(right)) >= 10) {
    rightPos -= fontsDim[FONT_SIZE][1];
  }
  if ((180 - abs(right)) >= 100) {
    rightPos -= fontsDim[FONT_SIZE][1];
  }

  #ifdef DEBUG
    // Serial.print("rotaryPos => ");
    // Serial.println(rotaryPos);
    // Serial.print("left => ");
    // Serial.println(left);
    // Serial.print("right => ");
    // Serial.println(right);
  #endif
  itoa(abs(left), bufferLeft, 10);
  text(bufferLeft, 1, 1);  // affichage position Left
  itoa((180 - abs(right)), bufferRight, 10);
  text(bufferRight, rightPos, 1);  // affichage position Right
  itoa(rotaryPos, bufferRot, 10);
  centerText(bufferRot);  // affichage position générale

  drawLineAngle_trig(33, 63, left, 30);   // ligne Left
  drawLineAngle_trig(95, 63, right, 30);  // ligne Right

  u8g2.sendBuffer();

  if (pressed) {
    lastMillis = millis();
  }

  rotated = false;
  #ifdef AUTORUN
    delay(100);
  #else
    delay(10);
  #endif
}

void rotateISR() {
  unsigned char result = r.process();
  if (result) {
    rotated = true;
    if (result == DIR_CW) {
      if(myMenu.isDisplayed()){
        myMenu.next();
      }else{
        if (rotaryPos + rotarySteps <= limits[1]) {
          rotaryPos += rotarySteps;
        }
      }
    } else {
      if(myMenu.isDisplayed()){
        myMenu.prev();
      }else{
      if (rotaryPos - rotarySteps >= limits[0]) {
        rotaryPos -= rotarySteps;
      }
      }
    }
    lastMillis = millis();
    if (myMenu.isDisplayed()) {
      myMenu.setLastMillis();
    }
  }
}