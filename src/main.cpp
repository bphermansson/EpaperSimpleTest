#include <Arduino.h>
#include <SPI.h>
#include <GxEPD2_3C.h>
#include <U8g2_for_Adafruit_GFX.h> 

//#define ENABLE_GxEPD2_display 0
#define SCREEN_WIDTH 296
#define SCREEN_HEIGHT 128

// Connections for ESP32-S3
static const uint8_t EPD_BUSY = 3; // to EPD BUSY
static const uint8_t EPD_CS = 5;   // to EPD CS
static const uint8_t EPD_RST = 2;  // to EPD RST
static const uint8_t EPD_DC = 1;   // to EPD DC
static const uint8_t EPD_SCK = 4;   // to EPD CLK
static const uint8_t EPD_MISO = -1; // Master-In Slave-Out not used, as no data from display
static const uint8_t EPD_MOSI = 6; // to EPD DIN / SDA

GxEPD2_3C<GxEPD2_213_Z98c, GxEPD2_213_Z98c::HEIGHT> display(GxEPD2_213_Z98c(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY)); // GDEY0213Z98 122x250, SSD1680
U8G2_FOR_ADAFRUIT_GFX u8g2Fonts; // Select u8g2 font from here: https://github.com/olikraus/u8g2/wiki/fntlistall

void InitialiseDisplay() {
  display.init(115200, true, 2, false);
  SPI.end();
  SPI.begin(EPD_SCK, EPD_MISO, EPD_MOSI, EPD_CS);
  display.setRotation(1);                     // Use 1 or 3 for landscape modes
  u8g2Fonts.begin(display);                   // connect u8g2 procedures to Adafruit GFX
  u8g2Fonts.setFontMode(1);                   // use u8g2 transparent mode (this is default)
  u8g2Fonts.setFontDirection(0);              // left to right (this is default)
  u8g2Fonts.setForegroundColor(GxEPD_BLACK);  // apply Adafruit GFX color
  u8g2Fonts.setBackgroundColor(GxEPD_WHITE);  // apply Adafruit GFX color
  u8g2Fonts.setFont(u8g2_font_helvB10_tf);    // Explore u8g2 fonts from here: https://github.com/olikraus/u8g2/wiki/fntlistall
  display.fillScreen(GxEPD_WHITE);
  display.setFullWindow();
}
void drawString(int x, int y, String text) {
  int16_t  x1, y1; //the bounds of x,y and w and h of the variable 'text' in pixels.
  uint16_t w, h;
  display.setTextWrap(false);
  display.getTextBounds(text, x, y, &x1, &y1, &w, &h);
  u8g2Fonts.setCursor(x, y + h);
  u8g2Fonts.print(text);
}
void setup() {
  InitialiseDisplay();
  u8g2Fonts.setFont(u8g2_font_helvB14_tf);
  uint8_t distance = 20;
//  uint8_t counter = 0;
  const uint8_t startX = 10;
  const uint8_t startY = 10;
  const char *INFO_TEXT = "Simple test with Epaper";
  drawString(startX, startY + 1 * distance, INFO_TEXT);
  display.display(false); // Full screen update mode
  // Important use bring the display in one of the two modes to
  // avoid a damage of the display that cannot get repaired.
  //display.powerOff();
  display.hibernate();
}

void loop() {
  // put your main code here, to run repeatedly:
}

