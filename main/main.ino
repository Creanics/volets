#include "./config.h";
#include "./src/menu.h";
#include "./src/motor.h";
#include "./src/display.h"
#include "./src/utils.h"
#include <U8g2lib.h>
#include <EEPROM.h>

#include "bsp_api.h"

U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2Base(U8G2_R0);
Display display(u8g2Base);

Menu* menu = nullptr;

int motSpeed = 255;

Motor motLeft(5, 6, motSpeed, A0, 7);
// Motor motRight(8, 9, motSpeed, A1, 10);

void stopMotor(){
  motLeft.stop();
  // motRight.stop();
}

void resetEeprom(){
  for (int i = 0 ; i < EEPROM.length() ; i++) {
    EEPROM.update(i, 0);
  }
  display.clear();
  display.text("Appuyez sur RESET", 0, 0);
  display.display();
  
}

void changeSpeed(int value){
  motSpeed = value;
  
  display.clear();
  display.text("mot speed :", 0, 0);
  display.text(value, 0, (display.getFontH()+1));
  display.display();
}
void speedChanged(){
  motLeft.setSpeed(motSpeed);
  // motRight.setSpeed(motSpeed);
}

int leftPos = motLeft.getPosition();
void setLeft(int value){
  leftPos = value;
  
  display.clear();
  display.text("position gauche :", 0, 0);
  display.text(value, 0, (display.getFontH()+1));
  display.display();
}
void leftSetted(){
  motLeft.moveTo(leftPos);
}

// int rightPos = motRight.getPosition();
// void setRight(int value){
//   rightPos = value;
  
//   display.clear();
//   display.text("position gauche :", 0, 0);
//   display.text(value, 0, (display.getFontH()+1));
//   display.display();
// }
// void rightSetted(){
//   motRight.moveTo(rightPos);
// }

// MenuItem("set right", rightSetted, true, setRight, rightPos),
MenuItem menuItems[] = {
  
  MenuItem("set speed", speedChanged, true, changeSpeed, motSpeed),

  MenuItem("set left", leftSetted, true, setLeft, leftPos),

  MenuItem("Reset EEPROM", resetEeprom),
};


constexpr int MENU_ITEM_COUNT = sizeof(menuItems) / sizeof(menuItems[0]);

void setup() {
  #ifdef DEBUG
    unsigned long base = millis();
    Serial.begin(9600);
    while(!Serial){
      if(millis() > base + 2000 ) break;
    };
  SerialPrintLn("setup");
  #endif

  display.init();

  // SerialPrintLn(MENU_ITEM_COUNT);
  menuItems[11].loadConfig();
  menu = new Menu(display, menuItems, MENU_ITEM_COUNT);
}

void loop() {
  menu->handle();
}
