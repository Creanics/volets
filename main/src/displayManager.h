#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#define LCDHEIGHT 64
#define LCDWIDTH 128
#define WHITE 1
#define BLACK 0

#include "../types.h"
#include "../vars.h"

#include <U8g2lib.h>

class DisplayManager {
private:
    U8G2 &u8g2;
    int currentFont = 1;

    const uint8_t* fonts[2] = {
        u8g2_font_ncenB08_tr,  // petite/moyenne
        u8g2_font_ncenB14_tr   // grande
    };


public:
    const int fontsDim[2][2] = {
        { 8, 6 },   // hauteur , largeur
        { 15, 12 }
    };
    DisplayManager(U8G2 &u8g2) : u8g2(u8g2) {}

    void init();
    
    void setFontSize(int nb);

    void drawRect(int x, int y, int w, int h, bool fill = false);

    void text(const char* txt, int x, int y, bool squared = false, bool filled = false);
    void text(int txt, int x, int y, bool squared = false, bool filled = false);
    void textRight(const char* txt, int x, int y, bool squared = false, bool filled = false);
    void textRight(int txt, int x, int y, bool squared = false, bool filled = false);

    void list( MenuItem* items, int size, int index);

    void centerText(const char* txt);
    void centerText(const char* const lines[], int count);
    void centerText(int txt);
    void centerText(unsigned long txt);

    void drawLine(int x0, int y0, int x1, int y1, int color);
    void drawLineAngle(int x0, int y0, float angleDeg, float length, int color);

    void off();

    void clear();
    void display();
};

extern DisplayManager display;
#endif
