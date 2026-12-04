
#ifndef LED_CUBE_CONTROLLER_STORAGE_H
#define LED_CUBE_CONTROLLER_STORAGE_H

#include <Arduino.h>
#include <EEPROM.h>
#include "constants.h"

enum DATATYPE
{
    NONE,
    INT,
    STRING,
};

class StorageController
{
public:
    StorageController();
    void setVar(size_t index, int value);
    void setVar(size_t index, String &value);
    int getVarInt(size_t index);
    String getVarStr(size_t index);
};

#endif
