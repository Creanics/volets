#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#define LCDHEIGHT 64
#define LCDWIDTH 128
#define WHITE 1
#define BLACK 0

class DisplayManager {
  private:
    U8G2 &u8g2;
    int currentFont = 1;
    bool needsUpdate = false;  
    unsigned long lasMillis = 0;

    const uint8_t* fonts[2] = {
        u8g2_font_ncenB08_tr,  // petite/moyenne
        u8g2_font_ncenB14_tr   // grande
    };

    const int fontsDim[2][2] = {
          { 8, 6 },   // hauteur , largeur
          { 15, 12 }
      };

  public:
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
    void drawRect(int x, int y, int w, int h, bool fill = false, int color = WHITE) {
      if (color == WHITE) u8g2.setDrawColor(1);
      else u8g2.setDrawColor(0);

      if (fill) {
        u8g2.drawBox(x, y-h, w, h);
      } else {
        u8g2.drawFrame(x, y-h, w, h);
      }
    }

    // --- Texte positionné ---
    void text(const char* txt, int x, int y, bool squared = false, bool filled = false) {
      setFontSize(currentFont);

      int count = strlen(txt);
      int height = fontsDim[currentFont][0];
      int width = LCDWIDTH-3;

      y += fontsDim[currentFont][0];

      if (filled) {
        width += 1;
        height += 1;
        drawRect(x, y+1, width, height, true);
        u8g2.setDrawColor(0);
        u8g2.setCursor(x+1,y);
      } else if (squared) {
        width += 2;
        height += 2;
        drawRect(x, y, width, height);
        u8g2.setCursor(x + 2, y + 2);
      }else{
        u8g2.setCursor(x, y);
      }

      u8g2.print(txt);
      needsUpdate = true; 
      u8g2.setDrawColor(1);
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
      int x = 0;
      int y = 0;
      int max = 6;

      for (int i = 0; i < min(size, max); i++) {
        if(i == index) {
          if(i != 0) y += 1;
          setFontSize(1);
          text(items[i].label, x, y, false,true);
          y += 2;
        }
        else {
          setFontSize(0);
          text(items[i].label, x, y);
        }

        y += fontsDim[currentFont][0] +1;
      }
      
      requestUpdate();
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
      needsUpdate = true;
    }
    void display(){
      displayIfNeeded();
    }
    
    void requestUpdate() {
      needsUpdate = true;
    } 
    void displayIfNeeded() {
      if (needsUpdate) {
        u8g2.sendBuffer();
        needsUpdate = false;
      }
    }
};

DisplayManager display(u8g2);
#endif
