#include <Arduino.h>

#include "screen.h"
#include "pins.h"
#include "storage.h"

screen screen;

values settings;

int selectedField = 0;

void setup() {
    pinMode(PIN_STATUS_LED, OUTPUT);
    pinMode(PIN_BUTTON_MIDDLE, INPUT_PULLUP);
    pinMode(PIN_BUTTON_LEFT, INPUT_PULLUP);
    pinMode(PIN_BUTTON_RIGHT, INPUT_PULLUP);

    loadValuesFromEeprom();

    screen.setupScreen();
}

unsigned long middleDebounce = 0;
unsigned long leftDebounce = 0;
unsigned long rightDebounce = 0;
unsigned long lastWakeup = 0;
void resetTimers() {
    middleDebounce = millis();
    leftDebounce = millis();
    rightDebounce = millis();
    lastWakeup = millis();
}

void loop() {

    if (millis() - lastWakeup > 6000) {
        // go to sleep
        screen.backlightOff();
        digitalWrite(PIN_STATUS_LED, LOW);
        if (digitalRead(PIN_BUTTON_MIDDLE) == LOW || digitalRead(PIN_BUTTON_LEFT) == LOW || digitalRead(PIN_BUTTON_RIGHT) == LOW) {
            resetTimers();
            return;
        }
    } else {
        screen.backlightOn();
        digitalWrite(PIN_STATUS_LED, HIGH);
    }



    if (digitalRead(PIN_BUTTON_MIDDLE) == LOW && millis() - middleDebounce >= 500) {
        middleDebounce = millis();
        selectedField = (selectedField + 1) % 4;
        lastWakeup = millis();
    }

    // left button
    if (digitalRead(PIN_BUTTON_LEFT) == LOW && millis() - leftDebounce >= 200) {
        leftDebounce = millis();
        switch (selectedField) {
            case 0:
                if (settings.cycles > 1) settings.cycles--;
                break;
            case 1:
                if (settings.motorTimeSeconds > 1) settings.motorTimeSeconds--;
                break;
            case 2:
                if (settings.cycleDeltaMinutes > 1) settings.cycleDeltaMinutes--;
                break;
            case 3:
                if (settings.startTimeMinutes > 0) settings.startTimeMinutes--;
                break;
        }
        lastWakeup = millis();
        saveValuesToEeprom();
    }

    // right button
    if (digitalRead(PIN_BUTTON_RIGHT) == LOW && millis() - rightDebounce >= 200) {
        rightDebounce = millis();
        Serial.println("right button pressed");
        switch (selectedField) {
            case 0:
                settings.cycles++;
                break;
            case 1:
                settings.motorTimeSeconds++;
                break;
            case 2:
                settings.cycleDeltaMinutes++;
                break;
            case 3:
                settings.startTimeMinutes = (settings.startTimeMinutes + 1) % (24 * 60);
                break;
        }
        lastWakeup = millis();
        saveValuesToEeprom();
    }

    screen.update(settings, selectedField);
}