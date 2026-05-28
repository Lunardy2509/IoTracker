#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "System.h"
#include "Credential.h"
#include "Logo.h"

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

extern float current_temp;
extern float current_hum;
extern float current_pres;

uint32_t oled_tmr = 0;

void initOLED() {
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); 
  }
  display.clearDisplay();
  display.display();
}

void setupOLED() {
  // if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
  //   Serial.println(F("SSD1306 allocation failed"));
  //   for(;;); 
  // }
  // // Clear the buffer
  // display.clearDisplay();

  display.clearDisplay();
  display.drawBitmap(0, 0, logo_bitmap_Taiwan_Tech, 128, 64, WHITE);
  display.display();
  delay(2000);
  
  display.clearDisplay();
}

void oledHandler() {
  // Update the screen twice a second
  if (millis() - oled_tmr >= 500 || imuDropStatus()) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    uint8_t batPct = sys.GetBatteryPercentage();
    
    // Draw Battery Frame (x, y, width, height)
    display.drawRect(95, 0, 24, 10, SSD1306_WHITE);
    // Draw Battery Nub
    display.fillRect(119, 2, 2, 6, SSD1306_WHITE);
    
    // Calculate how much to fill the battery (max fill width is 20px)
    uint8_t fillWidth = (batPct * 20) / 100;
    if (fillWidth > 0) {
      display.fillRect(97, 2, fillWidth, 6, SSD1306_WHITE);
    }

    // Print the percentage right underneath the battery
    display.setCursor(95, 12);
    display.print(batPct);
    display.print("%");

    if (sys.GetState() == ON) {
      // Temperature
      display.setCursor(0, 16);
      display.print("Temp : ");
      display.print(current_temp, 1);
      display.print(" C");

      // Humidity
      display.setCursor(0, 30);
      display.print("Humid: ");
      display.print(current_hum, 1);
      display.print("%");

      // Pressure (Convert Pa to kPa for display)
      display.setCursor(0, 42);
      display.print("Press: ");
      display.print(current_pres / 1000.0, 1);
      display.print(" kPa");

      // Shock Status
      display.setCursor(0, 54);
      display.print("Drop: ");
      display.print(imuDropStatusString());
    }

    // Push buffer to screen
    display.display();

    oled_tmr = millis();
  }
}

void shutdownOLED() {
  display.clearDisplay();
  display.display();
  
  display.ssd1306_command(SSD1306_DISPLAYOFF);
}