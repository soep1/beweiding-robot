#include "storage.h"
#include <EEPROM.h>

// EEPROM stored data signature + wrapper to detect valid data
static const uint16_t EEPROM_MAGIC = 0xBEEF;
static const int EEPROM_ADDR = 0; // starting address

struct StoredValues {
    uint16_t magic;
    values v;
};

void saveValuesToEeprom() {
    StoredValues s;
    s.magic = EEPROM_MAGIC;
    s.v = settings;
    EEPROM.put(EEPROM_ADDR, s);
}

bool loadValuesFromEeprom() {
    StoredValues s;
    EEPROM.get(EEPROM_ADDR, s);
    if (s.magic == EEPROM_MAGIC) {
        settings = s.v;
        return true;
    }

    // Not valid EEPROM data yet -> write defaults so next boot will read them
    saveValuesToEeprom();
    return false;
}

