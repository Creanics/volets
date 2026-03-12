#include "./config.h";
#include "./src/menu.h";
#include "./src/display.h"
#include "./src/utils.h"
#include <U8g2lib.h>
#include <EEPROM.h>

#include "bsp_api.h"

U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2Base(U8G2_R0);
Display display(u8g2Base);

Menu* menu = nullptr;
const int nbPinsLeds = 9;
byte pinsLeds[nbPinsLeds][2] = {{0, 1},{1, 0},{5, 0},{6, 1},{7, 1},{8, 1},{11, 0},{13, 1}};

void cBackTest(){
  SerialPrintLn("Test fonction callback");
}
void toggle(int pinIndex){
  pinIndex--;
  if(pinsLeds[pinIndex][1] == 0) pinsLeds[pinIndex][1] = 1;
  else pinsLeds[pinIndex][1] = 0;
  digitalWrite(pinsLeds[pinIndex][0], pinsLeds[pinIndex][1] == 0 ? LOW : HIGH);
}
void toggle1(){
  toggle(1);
}
void toggle2(){
  toggle(2);
}
void toggle3(){
  toggle(3);
}
void toggle4(){
  toggle(4);
}
void toggle5(){
  toggle(5);
}
void toggle6(){
  toggle(6);
}
void toggle7(){
  toggle(7);
}
void toggle8(){
  toggle(8);
}
void toggle9(){
  toggle(9);
}

void randomToggle(){
  unsigned long start = millis();
  int time = 10 * 1000;
  while(millis() < start + time){
    toggle(random(1,nbPinsLeds+1));
    delay(100);
  }
}
void randomToggleSimple(){
  unsigned long start = millis();
  int time = 10 * 1000;
  for(int i = 0; i<nbPinsLeds ; i++){
    bool state = random(20) >= 10;
    digitalWrite(pinsLeds[i][0], state ? HIGH : LOW);
    pinsLeds[i][1] = state ? 1 : 0;
    delay(50);
  }
}

int waveNbLeds = 4;
void wave(){
  for(int i = 0; i<nbPinsLeds ; i++){
    digitalWrite(pinsLeds[i][0], LOW);
    delay(50);
  }
  unsigned long start = millis();
  int time = 10 * 1000;
  while(millis() < start + time){
    for (int i = 0; i < nbPinsLeds + waveNbLeds + 1; i++){
      for (int j = 0; j < nbPinsLeds; j++){
        if (i - waveNbLeds <= j && j < i) digitalWrite(pinsLeds[j][0], HIGH);
        else digitalWrite(pinsLeds[j][0], LOW);
      }
      delay(100);
    }
    
    delay(150);
  }
  
  for(int i = nbPinsLeds-1; i>=0 ; i--){
    digitalWrite(pinsLeds[i][0], pinsLeds[i][1] == 0 ? LOW : HIGH);
    delay(25);
  }
}

void secondAction(int value){
  waveNbLeds = value;
  SerialPrint("waveNbLeds: ");
  SerialPrint(waveNbLeds);
  SerialPrint(" | value: ");
  SerialPrintLn(value);
  display.clear();
  display.text("Nb Leds :", 0, 0);
  display.text(value, 0, (display.getFontH()+1));
  display.display();
}

int pinReset = 12;
void restartArduino() {
  digitalWrite(pinReset, HIGH);
  delay(50);      // appui ~50 ms
  digitalWrite(pinReset, LOW);
}

void resetEeprom(){
  for (int i = 0 ; i < EEPROM.length() ; i++) {
    EEPROM.update(i, 0);
  }
  // reboot
  restartArduino();
  
}
MenuItem menuItems[] = {
  MenuItem("Led n1", toggle1),
  MenuItem("Led n2", toggle2),
  MenuItem("Led n3", toggle3),
  MenuItem("Led n4", toggle4),
  MenuItem("Led n5", toggle5),
  MenuItem("Led n6", toggle6),
  MenuItem("Led n7", toggle7),
  MenuItem("Led n8", toggle8),
  MenuItem("Led n9", toggle9),
  MenuItem("Random 1+", randomToggle),
  MenuItem("Random 1", randomToggleSimple),
  MenuItem("Vague", wave, true, secondAction, waveNbLeds),
  MenuItem("Reset EEPROM", resetEeprom)
};

// MenuItem menuItems[nbPinsLeds];

constexpr int MENU_ITEM_COUNT = sizeof(menuItems) / sizeof(menuItems[0]);
// constexpr int MENU_ITEM_COUNT = nbPinsLeds;

void setup() {
  digitalWrite(pinReset, LOW); 
  pinMode(pinReset, OUTPUT);
  #ifdef DEBUG
    unsigned long base = millis();
    Serial.begin(9600);
    while(!Serial){
      if(millis() > base + 2000 ) break;
    };
  SerialPrintLn("setup");
  #endif

  for(int i = 0; i< nbPinsLeds; i++){
    pinMode(pinsLeds[i][0], OUTPUT);
    digitalWrite(pinsLeds[i][0], pinsLeds[i][1] == 0 ? LOW : HIGH);
  }
  display.init();

  // SerialPrintLn(MENU_ITEM_COUNT);
  menuItems[11].loadConfig();
  menu = new Menu(display, menuItems, MENU_ITEM_COUNT);
}

void loop() {
  menu->handle();
}
