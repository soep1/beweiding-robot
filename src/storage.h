#ifndef STORAGE_H
#define STORAGE_H

#include <Arduino.h>
#include "main.h"

// reference to the global settings instance declared in main.cpp
extern values settings;

// Persist and restore settings from EEPROM
void saveValuesToEeprom();
bool loadValuesFromEeprom();

#endif // STORAGE_H

