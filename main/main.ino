#include "./config.h";
#include "./src/menu.h";
#include "./src/display.h"
#include "./src/utils.h"
#include <U8g2lib.h>

U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2Base(U8G2_R0);
Display display(u8g2Base);

Menu* menu = nullptr;
void cBackTest1(){
  SerialPrintLn("Test fonction callback 1");
}
void cBackTest2(){
  SerialPrintLn("Test fonction callback 2");
}
void cBackTest3(){
  SerialPrintLn("Test fonction callback 3");
}
void cBackTest4(){
  SerialPrintLn("Test fonction callback 4");
}
void cBackTest5(){
  SerialPrintLn("Test fonction callback 5");
}
void cBackTest6(){
  SerialPrintLn("Test fonction callback 6");
}
void cBackTest7(){
  SerialPrintLn("Test fonction callback 7");
}
void cBackTest8(){
  SerialPrintLn("Test fonction callback 8");
}
void cBackTest9(){
  SerialPrintLn("Test fonction callback 9");
}

MenuItem menuItems[] = {
  MenuItem("opt1", cBackTest1),
  MenuItem("opt2", cBackTest2),
  MenuItem("opt3", cBackTest3),
  MenuItem("opt4", cBackTest4),
  MenuItem("opt5", cBackTest5),
  MenuItem("opt6", cBackTest6),
  MenuItem("opt7", cBackTest7),
  MenuItem("opt8", cBackTest8),
  MenuItem("opt9", cBackTest9)
};
constexpr int MENU_ITEM_COUNT = sizeof(menuItems) / sizeof(menuItems[0]);

void setup() {
  #ifdef DEBUG
    Serial.begin(9600);
    while(!Serial);
  #endif

  display.init();
  SerialPrintLn(MENU_ITEM_COUNT);
  menu = new Menu(display, menuItems, MENU_ITEM_COUNT);
}

void loop() {
  menu->handle();
}
