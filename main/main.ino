#include "./config.h";
#include "./src/menu.h";
#include "./src/display.h"
#include <U8g2lib.h>

U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2Base(U8G2_R0);
Display display(u8g2Base);

Menu* menu = nullptr;

void setup() {
  #ifdef DEBUG
    Serial.begin(9600);
    while(!Serial);
  #endif

  display.init();
  menu = new Menu(display);
}

void loop() {
  menu->handle();
}
