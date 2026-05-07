#include "screen.h"

screen::screen(uint8_t address) : lcd(address, 16, 2) {
    clearLine(line1);
    clearLine(line2);
}

void screen::setupScreen() {
    lcd.init();
    lcd.backlight();
    lcd.clear();

    printLine(0, line1);
    printLine(1, line2);
}

void screen::update(values data, int selectedIndex) {
    clearLine(line1);
    clearLine(line2);

    char topLeft[17];
    char topRight[17];
    char bottomLeft[17];
    char bottomRight[17];

    // show start time using startTimeMinutes; cycleDeltaMinutes shown separately
    int startHours = data.startTimeMinutes / 60;
    int startMins = data.startTimeMinutes % 60;

    // add a simple '>' marker in front of a value when it's selected
    snprintf(topLeft, sizeof(topLeft), "%sStart:%02d:%02d", (selectedIndex == 3) ? ">" : "", startHours, startMins);
    snprintf(topRight, sizeof(topRight), "C:%d", data.cycles);
    snprintf(bottomLeft, sizeof(bottomLeft), "Ms:%ds", data.motorTimeSeconds);
    snprintf(bottomRight, sizeof(bottomRight), "Cm:%dm", data.cycleDeltaMinutes);

    // prefix selection markers
    if (selectedIndex == 0) {
        char tmp[17];
        snprintf(tmp, sizeof(tmp), ">%s", topRight);
        strncpy(topRight, tmp, sizeof(topRight));
    }
    if (selectedIndex == 1) {
        char tmp[17];
        snprintf(tmp, sizeof(tmp), ">%s", bottomLeft);
        strncpy(bottomLeft, tmp, sizeof(bottomLeft));
    }
    if (selectedIndex == 2) {
        char tmp[17];
        snprintf(tmp, sizeof(tmp), ">%s", bottomRight);
        strncpy(bottomRight, tmp, sizeof(bottomRight));
    }

    writeLeft(line1, topLeft);
    writeRight(line1, topRight);
    writeLeft(line2, bottomLeft);
    writeRight(line2, bottomRight);

    printLine(0, line1);
    printLine(1, line2);
}


void screen::clear() {
    lcd.clear();

    clearLine(line1);
    clearLine(line2);

    printLine(0, line1);
    printLine(1, line2);
}

void screen::backlightOn() {
    lcd.backlight();
}

void screen::backlightOff() {
    lcd.noBacklight();
}

void screen::clearLine(char* line) {
    for (uint8_t i = 0; i < 16; i++) {
        line[i] = ' ';
    }

    line[16] = '\0';
}

void screen::printLine(uint8_t row, const char* line) {
    lcd.setCursor(0, row);
    lcd.print(line);
}

void screen::writeLeft(char* line, const char* text) {
    for (uint8_t i = 0; i < 16 && text[i] != '\0'; i++) {
        line[i] = text[i];
    }
}

void screen::writeRight(char* line, const char* text) {
    uint8_t length = strlen(text);

    if (length > 16) {
        length = 16;
    }

    for (uint8_t i = 0; i < length; i++) {
        line[15 - i] = text[length - 1 - i];
    }
}

void screen::makeText(char* buffer, const char* prefix, int value, const char* suffix) {
    if (buffer == nullptr) {
        return;
    }

    snprintf(buffer, 17, "%s%d%s", prefix, value, suffix);
}