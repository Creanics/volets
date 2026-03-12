#ifndef DISPLAY_H
#define DISPLAY_H

#define LCDHEIGHT 64
#define LCDWIDTH 128
#define WHITE 1
#define BLACK 0

#include <U8g2lib.h>
#include "list.h"

class Display {
    private:
        U8G2 &u8g2;
        int currentFont = 0;

        const uint8_t* fonts[2] = {
            u8g2_font_t0_16_mf ,  // petite/moyenne
            u8g2_font_chargen_92_mf     // grande
        };
        const int fontsDim[2][2] = {
            { 14, 6 },   // hauteur , largeur
            { 14, 10 }
        };

    public:
        Display(U8G2 &display) : u8g2(display) {}

        void init();
        
        void setFontSize(int nb);

        void drawRect(int x, int y, int w, int h);

        void text(const char* txt, int x, int y);
        void text(int txt, int x, int y);

        void list( ListItem* list, int size, int index = 0);

        void centerText(const char* txt);
        void centerText(const char* const lines[], int count);
        void centerText(int txt);
        void centerText(unsigned long txt);

        void drawLine(int x0, int y0, int x1, int y1, int color = WHITE);
        // void drawLineAngle(int x0, int y0, float angleDeg, float length, int color);

        void off();

        void clear();
        void display();

        int getFontH();
};

#endif