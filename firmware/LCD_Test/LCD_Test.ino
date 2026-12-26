/*
 * Project: IIoT Pump Monitoring System
 * Module: LCD Display Test
 * Author: Sahan Kaushalya
 */

#include <Arduino.h>
#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

constexpr uint8_t SDA_PIN = 21;
constexpr uint8_t SCL_PIN = 22;

constexpr uint8_t LCD_COLS = 16;
constexpr uint8_t LCD_ROWS = 2;

hd44780_I2Cexp lcd;

void setup() {

    Serial.begin(115200);

    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(100000);

    int status = lcd.begin(LCD_COLS, LCD_ROWS);

    if (status != 0) {

        Serial.print("LCD initialization failed: ");
        Serial.println(status);

        while (true) {
            delay(1000);
        }
    }

    lcd.backlight();

    Serial.println("LCD initialized successfully");

    // Startup screen
    lcd.setCursor(0, 0);
    lcd.print(" PUMP MONITOR");

    lcd.setCursor(0, 1);
    lcd.print(" Firmware V0.4");

    delay(3000);

    lcd.clear();
}

void loop() {

    lcd.setCursor(0, 0);
    lcd.print("Temp: 29.50 C   ");

    lcd.setCursor(0, 1);
    lcd.print("Vib: 5 events/s ");

    delay(1000);
}
