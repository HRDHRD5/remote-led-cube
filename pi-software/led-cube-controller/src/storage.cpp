#include "../include/storage.h"

StorageController::StorageController()
{
    EEPROM.begin(EEPROM_SIZE);
}

void StorageController::setVar(size_t index, const int value)
{
    EEPROM.write(index, int(DATATYPE::INT));
    EEPROM.put(index+1, value);

    EEPROM.commit();
}

void StorageController::setVar(size_t index, const String& value)
{
    EEPROM.write(index, int(DATATYPE::STRING));
    EEPROM.write(index+1, value.length());
    for (int i = 0; i < value.length() && i < 255; i++)
    {
        EEPROM.write(index + 2 + i, value[i]);
    }

    EEPROM.commit();
}

int StorageController::getVarInt(size_t index)
{
    if (EEPROM.read(index) != DATATYPE::INT)
        return 0;

    int result;
    EEPROM.get(index+1, result);
    return result;
}

String StorageController::getVarStr(size_t index)
{
    if (EEPROM.read(index) != DATATYPE::STRING)
        return String("");

    char length = EEPROM.read(index+1);

    if (length == 0)
        return "";

    char result[length+1];
    Serial.printf("EEPROM String length %zu\n", length);

    for (int i = 0; i < length; i++)
    {
        result[i] = EEPROM.read(index + 2 + i);
    }
    result[length] = '\0';

    return String(result);
}
