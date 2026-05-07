#ifndef SCREEN_H
#define SCREEN_H

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

#include "main.h"

class screen {
public:
    explicit screen(uint8_t address = 0x27);

    void setupScreen();

    void update(values data, int selectedIndex = -1);

    void backlightOn();
    void backlightOff();

private:
    LiquidCrystal_I2C lcd;

    char line1[17];
    char line2[17];

    static void clearLine(char* line);
    void printLine(uint8_t row, const char* line);

    void writeLeft(char* line, const char* text);
    void writeRight(char* line, const char* text);

    void clear();

    void makeText(char* buffer, const char* text, int value, const char* suffix = "");
};

#endif