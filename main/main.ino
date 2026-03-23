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

int motSpeed = 255;
int motPos = 0;
int motPosTarget = 0;
int motSens = 0; // -1 => CCW, 0 => STOP, 1 => CW

int pinAL = 5;
int pinBL = 6;

int pinDir = 10;
int pinMag = A0;
int range = 10; // on se sers de 0...1023 et non de 0...360

void runMotorCW(){
  motSens = 1;
  runMotor();
}
void runMotorCCW(){
  motSens = -1;
  runMotor();
}
void stopMotor(){
  motSens = 0;
  runMotor();
}

void runMotor(){
  switch (motSens) {
    case -1:
      analogWrite(pinAL, 0);
      analogWrite(pinBL, motSpeed);
    case 0:
      analogWrite(pinAL, 0);
      analogWrite(pinBL, 0);
    case 1:
      analogWrite(pinAL, motSpeed);
      analogWrite(pinBL, 0);
  }
}

void setMotorPostion(){
  motPos = analogRead(A0);
  if (motPosTarget - range < motPos && motPos < motPosTarget + range) return;

  if(motPos > motPosTarget) motSens = 1;
  else motSens = -1;

  runMotor();

  while(motPos < motPosTarget - range || motPosTarget + range < motPos){
    motPos = analogRead(A0);
  }
  stopMotor();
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
void speedChanged(int value){
  runMotor();
}

MenuItem menuItems[] = {
  
  MenuItem("CWset speed", speedChanged, true, changeSpeed, motSpeed),

  MenuItem("CW", runMotorCW),
  MenuItem("STOP", stopMotor),
  MenuItem("C_CW", runMotorCCW),

  MenuItem("Reset EEPROM", resetEeprom),
};

// MenuItem menuItems[nbPinsLeds];

constexpr int MENU_ITEM_COUNT = sizeof(menuItems) / sizeof(menuItems[0]);
// constexpr int MENU_ITEM_COUNT = nbPinsLeds;

void setup() {
  pinMode(pinAL, OUTPUT);
  pinMode(pinBL, OUTPUT);
  pinMode(pinDir, OUTPUT);
  digitalWrite(pinDir, HIGH);
  pinMode(pinMag, INPUT);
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
  // int val = analogRead(pinMag);
  // if(maxVal < val) maxVal = val;
  // if(val < minVal) minVal = val;
  // SerialPrint("val => ");
  // SerialPrint(val);
  // SerialPrint(" (");
  // SerialPrint(map(val, 0, 1023, 0, 360));
  // SerialPrint(") | ");
  // SerialPrint(minVal);
  // SerialPrint(" (");
  // SerialPrint(map(minVal, 0, 1023, 0, 360));
  // SerialPrint(") / ");
  // SerialPrint(maxVal);
  // SerialPrint(" (");
  // SerialPrint(map(maxVal, 0, 1023, 0, 360));
  // SerialPrintLn(")");

  for(int i = 90; i <= 270; i+=10 ){
    motPosTarget = i;
    setMotorPostion();
    delay(1000);
  }
  // delay(5000);
}
