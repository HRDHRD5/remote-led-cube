
#ifndef LED_CUBE_CONTROLLER_STORAGE_H
#define LED_CUBE_CONTROLLER_STORAGE_H

#include <Arduino.h>
#include <EEPROM.h>
#include "constants.h"

#define STORAGE_VARS_INDEX_WIFI_SSID 5
#define STORAGE_VARS_INDEX_WIFI_PASSWD 263
#define STORAGE_VARS_INDEX_OTA_USERNAME 521
#define STORAGE_VARS_INDEX_OTA_PASSWD 779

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
    void setVar(size_t index, const int value);
    void setVar(size_t index, const String& value);
    int getVarInt(size_t index);
    String getVarStr(size_t index);
};

#endif
