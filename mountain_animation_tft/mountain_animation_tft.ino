#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

#define TFT_CS  10
#define TFT_DC   9
#define TFT_RST  8

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

#define W        160
#define H        128
#define GROUND_Y  90
#define SUN_CX    80
#define SUN_CY    60
#define SUN_R     26

#define C(r,g,b) tft.color565(r,g,b)

int stripeOffset = 0;

void drawSunOnly(int stripeOff) {
  int cx = SUN_CX, cy = SUN_CY, r = SUN_R;

  for (int g = r+10; g > r; g--) {
    uint8_t v = map(g, r, r+10, 90, 0);
    tft.drawCircle(cx, cy, g, C(v, 0, v/2));
  }

  for (int y = cy-r; y <= cy+r; y++) {
    int dy = y - cy;
    int dx = (int)sqrt((float)(r*r - dy*dy));
    bool dark = (y > cy+2) && (((y - cy + stripeOff) % 5) < 2);
    uint16_t col;
    if (dark) {
      uint8_t r2 = map(y, cy, cy+r, 30, 50);
      uint8_t b2 = map(y, cy, cy+r, 42, 58);
      col = C(r2, 0, b2);
    } else {
      uint8_t br = map(abs(dy), 0, r, 255, 170);
      col = C(br, 15, br/2);
    }
    tft.drawFastHLine(cx-dx, y, 2*dx+1, col);
  }
  tft.drawCircle(cx, cy, r, C(255, 0, 180));
}

void drawMountains() {
  // tiny mountains sitting right on the horizon, left side
  tft.fillTriangle(  0,GROUND_Y,  12,78,  24,GROUND_Y, C(45,0,85));
  tft.fillTriangle( 12,GROUND_Y,  22,74,  35,GROUND_Y, C(50,0,92));
  tft.fillTriangle( 28,GROUND_Y,  40,76,  52,GROUND_Y, C(42,0,80));
  tft.fillTriangle( 42,GROUND_Y,  52,72,  64,GROUND_Y, C(48,0,88));

  // tiny mountains right side (mirror)
  tft.fillTriangle(160,GROUND_Y, 148,78, 136,GROUND_Y, C(45,0,85));
  tft.fillTriangle(148,GROUND_Y, 138,74, 125,GROUND_Y, C(50,0,92));
  tft.fillTriangle(132,GROUND_Y, 120,76, 108,GROUND_Y, C(42,0,80));
  tft.fillTriangle(118,GROUND_Y, 108,72,  96,GROUND_Y, C(48,0,88));

  // shadow faces to give depth
  tft.fillTriangle(  0,GROUND_Y,  12,78,   6,GROUND_Y, C(18,0,35));
  tft.fillTriangle( 12,GROUND_Y,  22,74,  17,GROUND_Y, C(18,0,35));
  tft.fillTriangle( 28,GROUND_Y,  40,76,  34,GROUND_Y, C(18,0,35));
  tft.fillTriangle( 42,GROUND_Y,  52,72,  47,GROUND_Y, C(18,0,35));
  tft.fillTriangle(160,GROUND_Y, 148,78, 154,GROUND_Y, C(18,0,35));
  tft.fillTriangle(148,GROUND_Y, 138,74, 143,GROUND_Y, C(18,0,35));
  tft.fillTriangle(132,GROUND_Y, 120,76, 126,GROUND_Y, C(18,0,35));
  tft.fillTriangle(118,GROUND_Y, 108,72, 113,GROUND_Y, C(18,0,35));
}

void setup() {
  tft.initR(INITR_BLACKTAB);
  tft.setSPISpeed(40000000UL);
  tft.setRotation(1);
  tft.fillScreen(C(10,0,25));

  // sky
  for (int y = 0; y < GROUND_Y; y++) {
    uint8_t r = map(y, 0, GROUND_Y-1,  8, 40);
    uint8_t b = map(y, 0, GROUND_Y-1, 22, 58);
    tft.drawFastHLine(0, y, W, C(r, 0, b));
  }

  // stars
  randomSeed(1337);
  for (int i = 0; i < 45; i++) {
    int sx = random(W);
    int sy = random(40);
    uint8_t br = random(160, 255);
    tft.drawPixel(sx, sy, C(br, br/2, br));
  }

  // sun
  drawSunOnly(0);

  // horizon glow
  for (int i = 0; i < 6; i++) {
    uint8_t v = map(i, 0, 5, 160, 8);
    tft.drawFastHLine(0, GROUND_Y-4+i, W, C(v, 0, v/2));
  }

  // ground
  for (int y = GROUND_Y; y < H; y++) {
    uint8_t r = map(y, GROUND_Y, H-1, 10, 3);
    uint8_t b = map(y, GROUND_Y, H-1, 30, 6);
    tft.drawFastHLine(0, y, W, C(r, 0, b));
  }

  // grid lines
  uint16_t gc = C(160, 0, 220);
  for (int i = -6; i <= 6; i++)
    tft.drawLine(W/2+i*4, GROUND_Y, W/2+i*50, H-1, gc);
  for (int i = 1; i <= 8; i++) {
    int y = GROUND_Y + (int)((H-GROUND_Y)*(float)(i*i)/64.0);
    if (y < H) tft.drawFastHLine(0, y, W, gc);
  }

  // mountains drawn once, on top of everything, never redrawn
  drawMountains();
}

void loop() {
  stripeOffset++;
  if (stripeOffset >= 5) stripeOffset = 0;
  drawSunOnly(stripeOffset);
  // mountains NOT redrawn here — they stay perfectly still
  delay(150);
}