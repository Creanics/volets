#ifndef UTILS_H
#define UTILS_H

#include <Arduino.h>
#include "../config.h"

template<typename T>
inline void SerialPrint(const T& text){
  #ifdef DEBUG
    if(Serial) Serial.print(text);
  #endif
}

template<typename T>
inline void SerialPrintLn(const T& text){
  #ifdef DEBUG
    if(Serial) Serial.println(text);
  #endif
}
#endif