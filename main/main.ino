// #include <Wire.h>
// #include <Rotary.h>
#include <math.h>

#include "vars.h"
#include "types.h"

#include "src/includes.h"

void setup() {

#if defined(DEBUG) || defined(SERIAL)
  Serial.begin(9600);
  while (!Serial)
    ;
  Serial.println("");
#endif
#ifdef SERIAL
  // if(!Serial){
  //   Serial.begin(9600);
  //   while (!Serial)
  //     ;
  // }
#endif

  pins.addInput(PIN_BACK);
  pins.addInput(PIN_PUSH);
  pins.addInput(PIN_CON);

  pins.init();

  // pinMode(pinLed1, OUTPUT);
  // pinMode(pinLed2, OUTPUT);
  // pinMode(pinLed3, OUTPUT);
#ifdef DEBUG
  Serial.println("INPUT OK");
#endif

  display.init();
  display.off();

  // attachInterrupt(digitalPinToInterrupt(PIN_TRA), rotateISR, CHANGE);
  // attachInterrupt(digitalPinToInterrupt(PIN_TRB), rotateISR, CHANGE);

#ifdef DEBUG
  Serial.println("Res");
  char txt[20];  // buffer pour stocker le texte
  sprintf(txt, "%dx%d", LCDWIDTH, LCDHEIGHT);

  Serial.print("SCREEN => ");
  Serial.println(txt);

  int lineL = 50;

  display.clear();
  display.drawRect(0, 0, 123, 63);
  Serial.println("drawRect");
  display.centerText(txt);
  display.display();
  delay(2000);

#else

  Serial.println("NO DEBUG");
  const char* lines[] = {"Les volets", "magiques"};
  display.clear();
  display.centerText(lines, sizeof(lines)/sizeof(lines[0]));
  display.display();

  delay(2000);

#endif

  delay(1000);
}

void loop() {
  // put your main code here, to run repeatedly:

}
