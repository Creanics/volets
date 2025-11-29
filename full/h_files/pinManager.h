
#ifndef PIN_MANAGER_H
#define PIN_MANAGER_H
// PinManager.h
#pragma once
#include <Arduino.h>

class PinManager {
private:
    static const int MAX_PINS = 20;

    int inputPins[MAX_PINS];
    int outputPins[MAX_PINS];

    int inputCount = 0;
    int outputCount = 0;

public:
    PinManager() {}

    void addInput(int pin) {
        if (inputCount < MAX_PINS) {
            inputPins[inputCount++] = pin;
        }
    }

    void addOutput(int pin) {
        if (outputCount < MAX_PINS) {
            outputPins[outputCount++] = pin;
        }
    }

    void init() {
        
        #ifdef DEBUG
            Serial.println("");
            Serial.println("INIT PINS");
            Serial.println("");
        #endif
        for (int i = 0; i < inputCount; i++) {
            pinMode(inputPins[i], INPUT);
        }
        for (int i = 0; i < outputCount; i++) {
            pinMode(outputPins[i], OUTPUT);
        }
    }

    // Getters
    int getInputCount() const { return inputCount; }
    int getOutputCount() const { return outputCount; }

    int getInputPin(int index) const { return inputPins[index]; }
    int getOutputPin(int index) const { return outputPins[index]; }
};

PinManager pins;

#endif