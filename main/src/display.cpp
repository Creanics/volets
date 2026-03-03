
#include "display.h"
#include "list.h"

void Display::init()
{
  u8g2.begin();
  #ifdef DEBUG
    Serial.println("INIT Display");

    char txt[20]; // buffer pour stocker le texte
    sprintf(txt, "%dx%d", LCDWIDTH, LCDHEIGHT);

    clear();
    drawRect(0, 0, 123, 63);
    centerText(txt);
    display();
  #endif
}
// --- Configuration police ---
void Display::setFontSize(int nb = 1)
{
  if (nb < 0)
    nb = 0;
  if (nb > 1)
    nb = 1;
  currentFont = nb;
  u8g2.setFont(fonts[nb]);
}

// --- Rectangle ---
void Display::drawRect(int x, int y, int w, int h)
{
  u8g2.drawFrame(x, y, w, h);
}

// --- Texte positionné ---
void Display::text(const char *txt, int x, int y)
{
  setFontSize(currentFont);

  int count = strlen(txt);
  int height = fontsDim[currentFont][0] * currentFont;
  int width = count * (fontsDim[currentFont][1] * currentFont);

  y += fontsDim[currentFont][0];

  u8g2.setCursor(x + 1, y + 1);
  width += 2;
  height += 2;

  u8g2.setDrawColor(1);

  u8g2.print(txt);
}
void Display::text(int txt, int x, int y)
{
  char buffer[10];
  itoa(txt, buffer, 10);
  text(buffer, x, y);
}

// void Display::textRight(const char *txt, int x, int y, bool squared = false, bool filled = false)
// {
//   int txtWidth = strlen(txt) * fontsDim[currentFont][1];
//   x = LCDWIDTH - x;
//   x -= txtWidth;
//   text(txt, x, y, squared, filled);
// }
// void Display::textRight(int txt, int x, int y, bool squared = false, bool filled = false)
// {
//   char buffer[10];
//   itoa(txt, buffer, 10);
//   int txtWidth = strlen(buffer) * fontsDim[currentFont][1];
//   x = LCDWIDTH - x;
//   x -= txtWidth;
//   text(buffer, x, y, squared, filled);
// }

void Display::list(ListItem *items, int size, int index = -1)
{
  clear();
  for (int i = 0; i < size; i++)
  {
    if (i == index)
    {
      setFontSize(1);
      u8g2.setDrawColor(0); // texte sélectionné
      // drawRect(0, i * (fontsDim[FONT_SIZE][0]), LCDWIDTH - 2, fontsDim[FONT_SIZE][0] + 1, true);
    }
    else
    {
      setFontSize(0);
      u8g2.setDrawColor(1); // texte normal
    }
    text(items[i].getLabel(), 2, i * fontsDim[currentFont][0] + 1);
  }
  u8g2.setDrawColor(1);
  display();
}

// --- Texte centré ---
void Display::centerText(const char *txt)
{
  int width = strlen(txt) * fontsDim[currentFont][1];
  int height = fontsDim[currentFont][0];

  int top = (LCDHEIGHT - height) / 2;
  int left = (LCDWIDTH - width) / 2 - 1;

  text(txt, left, top);
}
void Display::centerText(const char* const lines[], int count)
{
    Serial.print("Nb lines : ");  
    Serial.println(count);  
  for (size_t i = 0; i < count; ++i) {
    Serial.println(lines[i]);  
    
    int width = strlen(lines[i]) * fontsDim[currentFont][1];
    int left = (LCDWIDTH - width) / 2 - 1;

    // Serial.print("Height : ");
    // int height = fontsDim[currentFont][0];
    // Serial.print(height);
    // Serial.print("x");
    // Serial.print(count);
    // Serial.print(" total: ");
    // int totalHeight = height * count;
    // Serial.println(totalHeight);
    // Serial.print("Screen: ");
    // Serial.println(LCDHEIGHT);

    int height = fontsDim[currentFont][0] * count;
    int top = (LCDHEIGHT - height) / 2;

    text(lines[i], left, top + fontsDim[currentFont][0] * i);
  }

}
void Display::centerText(int txt)
{
  char buffer[10];
  itoa(txt, buffer, 10);
  centerText(buffer);
}
void Display::centerText(unsigned long txt)
{
  char buffer[10];
  itoa(txt, buffer, 10);
  centerText(buffer);
}

// --- Ligne Bresenham ---
void Display::drawLine(int x0, int y0, int x1, int y1, int color)
{
  int dx = abs(x1 - x0);
  int sx = x0 < x1 ? 1 : -1;
  int dy = -abs(y1 - y0);
  int sy = y0 < y1 ? 1 : -1;
  int err = dx + dy;

  while (true)
  {
    u8g2.setDrawColor(color == BLACK ? 0 : 1);
    u8g2.drawPixel(x0, y0);

    if (x0 == x1 && y0 == y1)
      break;

    int e2 = 2 * err;
    if (e2 >= dy)
    {
      err += dy;
      x0 += sx;
    }
    if (e2 <= dx)
    {
      err += dx;
      y0 += sy;
    }
  }
}

// --- Ligne par trigonométrie ---
// void Display::drawLineAngle(int x0, int y0, float angleDeg, float length, int color = WHITE)
// {
//   while (angleDeg > 180)
//     angleDeg -= 360;
//   while (angleDeg < -180)
//     angleDeg += 360;

//   float a = angleDeg * PI / 180.0f;

//   int x1 = x0 + roundf(cosf(a) * length);
//   int y1 = y0 + roundf(sinf(a) * length);

//   drawLine(x0, y0, x1, y1, color);
// }

void Display::off()
{
  u8g2.clearBuffer();
  u8g2.sendBuffer();
}

void Display::clear()
{
  u8g2.clearBuffer();
}
void Display::display()
{
  u8g2.sendBuffer();
}
