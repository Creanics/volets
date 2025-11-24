
#define LCDHEIGHT 64
#define LCDWIDTH 128
#define WHITE 1
#define BLACK 0


const uint8_t* fonts[] = {
  u8g2_font_ncenB08_tr,  // moyenne (~setTextSize 2)
  u8g2_font_ncenB14_tr,  // grande (~setTextSize 3)
};
const int fontsDim[2][2] = {
  { 8, 6 },
  { 15, 12 }
};


void setFontSize(int nb = 1) {
  u8g2.setFont(fonts[nb]);
}

void drawRect(int x, int y, int w, int h, bool fill = false) {
  if (fill) {
    u8g2.drawBox(x, y, w, h);  // remplissage d'un rectangle
  } else {
    u8g2.drawFrame(x, y, w, h);  // contour d'un rectangle
  }
}

void text(const char* txt, int x, int y, bool squared = false, bool filled = false) {
  setFontSize(FONT_SIZE);
  y += fontsDim[FONT_SIZE][0];

  int count = strlen(txt);
  int height = fontsDim[FONT_SIZE][0] * FONT_SIZE;
  int width = count * (fontsDim[FONT_SIZE][1] * FONT_SIZE);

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
  } else if (squared && !filled) {
    u8g2.setDrawColor(1);
    drawRect(x, y, width, height);
  } else {
    u8g2.setDrawColor(1);  // <-- ajouté pour le cas "pas carré et pas rempli"
  }

  u8g2.print(txt);
}

void centerText(const char* txt) {
  int width = strlen(txt) * fontsDim[FONT_SIZE][0] * FONT_SIZE;
  int height = fontsDim[FONT_SIZE][1] * FONT_SIZE;
  int screenW = LCDWIDTH;
  int screenH = LCDHEIGHT;

  int top = (screenH - height) / 2;
  int left = (screenW - width) / 2 - 1;

  text(txt, left, top);
}

void drawLine(int x0, int y0, int x1, int y1, int color = WHITE) {
  int dx = abs(x1 - x0);
  int sx = x0 < x1 ? 1 : -1;
  int dy = -abs(y1 - y0);
  int sy = y0 < y1 ? 1 : -1;
  int err = dx + dy;  // erreur initiale

  while (true) {
    if (color == BLACK) u8g2.setDrawColor(0);
    u8g2.drawPixel(x0, y0);  // ✔ dessine un pixel

    if (x0 == x1 && y0 == y1) break;
    int e2 = 2 * err;

    if (e2 >= dy) {
      err += dy;
      x0 += sx;
    }
    if (e2 <= dx) {
      err += dx;
      y0 += sy;
    }
  }
}

void drawLineAngle_trig(int x0, int y0, float angleDeg, float length, int color = WHITE) {
  // const float PI = 3.14159265f;
  // Normalisation de l’angle dans [-180 ; +180]
  while (angleDeg > 180) angleDeg -= 360;
  while (angleDeg < -180) angleDeg += 360;

  float a = angleDeg * PI / 180.0f;

  // *** CORRECTION ICI ***
  int x1 = x0 + roundf(cosf(a) * length);
  int y1 = y0 + roundf(sinf(a) * length);  // <-- avant c’était y0 - sinf(a)

  // ---- Bresenham ----
  int dx = abs(x1 - x0);
  int sx = x0 < x1 ? 1 : -1;
  int dy = -abs(y1 - y0);
  int sy = y0 < y1 ? 1 : -1;
  int err = dx + dy;

  while (true) {
    if (color == BLACK) u8g2.setDrawColor(0);
    u8g2.drawPixel(x0, y0);
    if (x0 == x1 && y0 == y1) break;

    int e2 = 2 * err;
    if (e2 >= dy) {
      err += dy;
      x0 += sx;
    }
    if (e2 <= dx) {
      err += dx;
      y0 += sy;
    }
  }
}
