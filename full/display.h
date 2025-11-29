#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#define LCDHEIGHT 64
#define LCDWIDTH 128
#define WHITE 1
#define BLACK 0

#include "types.h"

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

    void init() {
      u8g2.begin();
      #ifdef DEBUG 
        Serial.println("INIT Display");

        char txt[20];  // buffer pour stocker le texte
        sprintf(txt, "%dx%d", LCDWIDTH, LCDHEIGHT);
        
        clear();
        drawRect(0, 0, 123, 63);
        centerText(txt);
        display();
      #endif
    }
    // --- Configuration police ---
    void setFontSize(int nb = 1) {
        if (nb < 0) nb = 0;
        if (nb > 1) nb = 1;
        currentFont = nb;
        u8g2.setFont(fonts[nb]);
    }

    // --- Rectangle ---
    void drawRect(int x, int y, int w, int h, bool fill = false) {
        if (fill) {
            u8g2.drawBox(x, y, w, h);
        } else {
            u8g2.drawFrame(x, y, w, h);
        }
    }

    // --- Texte positionné ---
    void text(const char* txt, int x, int y, bool squared = false, bool filled = false) {
        setFontSize(currentFont);

        int count = strlen(txt);
        int height = fontsDim[currentFont][0] * currentFont;
        int width = count * (fontsDim[currentFont][1] * currentFont);

        y += fontsDim[currentFont][0];

        if (squared) {
            u8g2.setCursor(x + 2, y + 2);
            width += 4;
            height += 4;
        } else {
            u8g2.setCursor(x + 1, y + 1);
            width += 2;
            height += 2;
        }

        if (filled) {
            u8g2.setDrawColor(0);
            drawRect(x, y, width, height, true);
        } else if (squared) {
            u8g2.setDrawColor(1);
            drawRect(x, y, width, height);
        } else {
            u8g2.setDrawColor(1);
        }

        u8g2.print(txt);
    }
    void text(int txt, int x, int y, bool squared = false, bool filled = false) {
      char buffer[10];
      itoa(txt, buffer, 10);
      text(buffer, x, y, squared, filled);
    }
    
    void textRight(const char* txt, int x, int y, bool squared = false, bool filled = false){
      int txtWidth = strlen(txt) * fontsDim[currentFont][1];
      x = LCDWIDTH - x;
      x -= txtWidth;
      text(txt, x, y, squared, filled);
    }
    void textRight(int txt, int x, int y, bool squared = false, bool filled = false){
      char buffer[10];
      itoa(txt, buffer, 10);
      int txtWidth = strlen(buffer) * fontsDim[currentFont][1];
      x = LCDWIDTH - x;
      x -= txtWidth;
      text(buffer, x, y, squared, filled);
    }

    void list( MenuItem* items, int size, int index = -1){
      clear();
      for (int i = 0; i < size; i++) {
        if (i == index) {
          setFontSize(1);
          u8g2.setDrawColor(0);  // texte sélectionné
          // drawRect(0, i * (fontsDim[FONT_SIZE][0]), LCDWIDTH - 2, fontsDim[FONT_SIZE][0] + 1, true);
        } else {
          setFontSize(0);
          u8g2.setDrawColor(1);  // texte normal
        }
        text(items[i].label, 2, i * fontsDim[FONT_SIZE][0] + 1);
      }
      u8g2.setDrawColor(1);
      display();
    }

    // --- Texte centré ---
    void centerText(const char* txt) {
        int width = strlen(txt) * fontsDim[currentFont][1];
        int height = fontsDim[currentFont][0];

        int top = (LCDHEIGHT - height) / 2;
        int left = (LCDWIDTH - width) / 2 - 1;

        text(txt, left, top);
    }
    void centerText(int txt) {
      char buffer[10];
      itoa(txt, buffer, 10);
      centerText(buffer);
    }
    void centerText(unsigned long txt) {
      char buffer[10];
      itoa(txt, buffer, 10);
      centerText(buffer);
    }

    // --- Ligne Bresenham ---
    void drawLine(int x0, int y0, int x1, int y1, int color = WHITE) {
        int dx = abs(x1 - x0);
        int sx = x0 < x1 ? 1 : -1;
        int dy = -abs(y1 - y0);
        int sy = y0 < y1 ? 1 : -1;
        int err = dx + dy;

        while (true) {
            u8g2.setDrawColor(color == BLACK ? 0 : 1);
            u8g2.drawPixel(x0, y0);

            if (x0 == x1 && y0 == y1) break;

            int e2 = 2 * err;
            if (e2 >= dy) { err += dy; x0 += sx; }
            if (e2 <= dx) { err += dx; y0 += sy; }
        }
    }

    // --- Ligne par trigonométrie ---
    void drawLineAngle(int x0, int y0, float angleDeg, float length, int color = WHITE) {
        while (angleDeg > 180) angleDeg -= 360;
        while (angleDeg < -180) angleDeg += 360;

        float a = angleDeg * PI / 180.0f;

        int x1 = x0 + roundf(cosf(a) * length);
        int y1 = y0 + roundf(sinf(a) * length);

        drawLine(x0, y0, x1, y1, color);
    }

    void off(){
      u8g2.clearBuffer();
      u8g2.sendBuffer();
    }

    void clear(){
      u8g2.clearBuffer();
    }
    void display(){
      u8g2.sendBuffer();
    }
};

DisplayManager display(u8g2);
#endif
