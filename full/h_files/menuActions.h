#ifndef MENU_ACTIONS_H
#define MENU_ACTIONS_H

void blink(int pin) {
  unsigned long baseMillis = millis();
  int time = 5000;
  int delayTime = 100;
  bool ledOn = false;

  while (millis() < baseMillis + time) {
    if (ledOn) digitalWrite(pin, LOW);
    else digitalWrite(pin, HIGH);

    ledOn = !ledOn;
    delay(delayTime);
  }
}

void toggle(int pin) {
  unsigned long baseMillis = millis();
  int time = 5000;
  int delayTime = 100;
  bool ledOn = false;

  while (millis() <= baseMillis + time) {
    if (ledOn) digitalWrite(pin, LOW);
    else digitalWrite(pin, HIGH);

    ledOn = !ledOn;
    delay(delayTime);
  }
}

// ================================


void blink1() {
  blink(pinLed1);
}
void blink2() {
  blink(pinLed2);
}
void blink3() {
  blink(pinLed3);
}


void openClose() {
#ifdef DEBUG
  Serial.println("openClose");
#endif
blink1();
}
void openPreferred() {
  #ifdef DEBUG
  Serial.println("openPreferred");
  #endif
  blink2();
}

void actionNone() {}
void actionOpenClose() {
#ifdef DEBUG
  Serial.println("OPEN CLOSE");
#endif
  openPreferred();
}
void actionPreferred() {
#ifdef DEBUG
  Serial.println("FAVORITE_POSITION");
#endif
  openClose();
}

#endif