
#ifndef LED_CUBE_CONTROLLER_WEBSERVER_H
#define LED_CUBE_CONTROLLER_WEBSERVER_H

#include <WebServer.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include "cubecontrol.h"
#include "storage.h"

class WifiController
{
private:
    StorageController storageC{};
    String wifiSsid;
    String wifiPassword;
    void tryUntilWifiConnected();
    void tryUntilAPReady();
public:
    WifiController();
    void initWifi();
    void setWifi(String ssid, String password);
};

#endif
