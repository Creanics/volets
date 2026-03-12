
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

void Display::list(ListItem* list, int size, int index)
{
  clear();

  for (int i = 0; i < size; i++)
  {
    char txt[24]; // 2 chars "> " + 20 max label + '\0'

    if (i == index) {
      snprintf(txt, sizeof(txt), "> %s", list[i].getLabel());
    } else {
      snprintf(txt, sizeof(txt), " %s", list[i].getLabel());
    }

    setFontSize(0);
    u8g2.setDrawColor(1);
    text(txt, 2, i * (fontsDim[currentFont][0] + 1));
  }

  u8g2.setDrawColor(1);
  display();
}


// --- Texte centré ---
// void Display::centerText(const char *txt)
// {
//   int width = strlen(txt) * fontsDim[currentFont][1];
//   int height = fontsDim[currentFont][0];

//   int top = (LCDHEIGHT - height) / 2;
//   int left = (LCDWIDTH - width) / 2 - 1;

//   text(txt, left, top);
// }
void Display::centerText(const char *txt)
{
  if (!txt || !*txt) return;

  const int MAX_BUF = 96;
  const int MAX_LINES = 8;
  const int lineH = fontsDim[currentFont][0] + 1; // espacement vertical
  const int charW = fontsDim[currentFont][1];

  char buffer[MAX_BUF];
  strncpy(buffer, txt, MAX_BUF - 1);
  buffer[MAX_BUF - 1] = '\0';

  char *lines[MAX_LINES];
  int count = 0;

  lines[count++] = buffer;
  for (int i = 0; buffer[i] != '\0' && count < MAX_LINES; i++) {
    if (buffer[i] == '\n') {
      buffer[i] = '\0';
      lines[count++] = &buffer[i + 1];
    }
  }

  int totalHeight = count * lineH - 1;
  int top = (LCDHEIGHT - totalHeight) / 2;

  for (int i = 0; i < count; i++) {
    int width = strlen(lines[i]) * charW;
    int left = (LCDWIDTH - width) / 2 - 1;
    text(lines[i], left, top + i * lineH);
  }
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

int Display::getFontH()
{
  return fontsDim[currentFont][0];
}
