#include <Arduino.h>
#include <ArduinoOTA.h>
#include <HTTPUpdateServer.h>

#include "../include/constants.h"
#include "../include/storage.h"
#include "../include/wifi.h"
#include "../include/cubecontrol.h"
#include "../include/pong.h"

CubeController cController(BAUDRATE);
PongGame* currentPongGame = nullptr;
StorageController* stCntrl = nullptr;
WifiController* wifiController = nullptr;
WebServer websrv(80);
HTTPUpdateServer updateServer;


bool authenticate()
{
    if (WEBSRV_AUTH_USERNAME == "" || WEBSRV_AUTH_PASSWORD == "")
    {
        return true;
    }

    if (!websrv.authenticate(WEBSRV_AUTH_USERNAME, WEBSRV_AUTH_PASSWORD))
    {
        websrv.requestAuthentication(DIGEST_AUTH);
        return false;
    }
    return true;
}


void handleRoot()
{
    if (!authenticate())
    {
        websrv.send(403, "text/plain", "Authenticate first!");
    }

    websrv.send(200, "text/html", WEBSITE_HTML);
}

void setClockTime()
{
    if (!authenticate())
    {
        websrv.send(403, "text/plain", "Authenticate first!");
    }

    String clockSet = websrv.arg("plain");
    cController.setBaseTime(strtoull(clockSet.c_str(), nullptr, 10));

    websrv.send(200, "text/plain", "New Time Set");
}

void handleOneTimeAnimation()
{
    if (!authenticate())
    {
        websrv.send(403, "text/plain", "Authenticate first!");
    }

    String animation = websrv.arg("plain");
    if (!cController.startAnimation(animation))
    {
        websrv.send(403, "text/plain", "There is no such animation");
        return;
    }

    websrv.send(200, "text/plain", "Started Animation");
}

void handleConstantAnimationStart()
{
    if (!authenticate())
    {
        websrv.send(403, "text/plain", "Authenticate first!");
    }

    String animation = websrv.arg("plain");
    cController.stopRunningAnimation();
    cController.setAnimationLengthAlmostToInfinity();
    cController.setCubeMode(CUBEMODE_CONSTANIMATION);
    if (!cController.startAnimation(animation))
    {
        websrv.send(403, "text/plain", "There is no such animation");
        return;
    }

    websrv.send(200, "text/plain", "Started Animation");
}

void handleConstantAnimationStop()
{
    if (!authenticate())
    {
        websrv.send(403, "text/plain", "Authenticate first!");
    }

    cController.stopRunningAnimation();

    websrv.send(200, "text/plain", "Stopped Animation");
}

void setCubeMode()
{
    if (!authenticate())
    {
        websrv.send(403, "text/plain", "Authenticate first!");
    }

    String clockSet = websrv.arg("plain");
    clockSet.toLowerCase();

    if (currentPongGame && currentPongGame->getState() != PONGGAMESTATE_WAITFORSTART)
    {
        websrv.send(403, "text/plain", "Pong Game running");
    }
    else {
        if (currentPongGame)
        {
            currentPongGame->end(0);
            currentPongGame = nullptr;
        }
    }

    if (clockSet == "clock")
        cController.setCubeMode(CUBEMODE_CLOCK);
    else if (clockSet == "animation")
        cController.setCubeMode(CUBEMODE_CONSTANIMATION);
    else if (clockSet == "pong")
    {
        currentPongGame = PongGame::create(&cController);
    }
    else if (clockSet == "remote")
        cController.setCubeMode(CUBEMODE_REMOTE);
    else
    {
        cController.setCubeMode(CUBEMODE_OFF);
    }

    websrv.send(200, "text/plain", "Mode updated");
}

void getCubeMode()
{
    if (!authenticate())
    {
        websrv.send(403, "text/plain", "Authenticate first!");
    }

    String mode = "off";

    if (cController.getCubeMode() == CUBEMODE_CLOCK ||
        cController.getCubeMode() == CUBEMODE_ANIMATION)
        mode = "clock";
    else if (cController.getCubeMode() == CUBEMODE_CONSTANIMATION)
        mode = "animation";
    else if (cController.getCubeMode() == CUBEMODE_REMOTE)
        mode = "remote";
    else if (cController.getCubeMode() == CUBEMODE_ANIMATIONPROVIDER)
        mode = "pong";

    websrv.send(200, "text/plain", mode);
}

void pongJoinGame()
{
    if (!authenticate())
    {
        websrv.send(403, "text/plain", "Authenticate first!");
    }

    if (!currentPongGame)
    {
        websrv.send(404, "text/plain", "There is currently no Pong Game running");
        return;
    }

    const PongPlayer* newPlayer = currentPongGame->playerJoin();

    if (!newPlayer)
    {
        websrv.send(403, "text/plain", "The game is already full");
        return;
    }

    websrv.send(200, "text/plain", String(newPlayer->getId()));
}

void handleDisplay()
{
    if (!authenticate())
    {
        websrv.send(403, "text/plain", "Authenticate first!");
    }

    String frameRaw = websrv.arg("plain");
    cController.sendFrame(frameRaw.c_str(), frameRaw.length());
    websrv.send(200, "text/plain", "Frame send to cube");
}

void handleSetupWifi()
{
    if (!authenticate())
    {
        websrv.send(403, "text/plain", "Authenticate first!");
    }

    String frameRaw = websrv.arg("plain");
    int lineBr = frameRaw.indexOf("\n");
    if (lineBr < 0)
    {
        websrv.send(400, "text/plain", "Missing password");
        return;
    }
    String ssid = frameRaw.substring(0, lineBr);
    String password = frameRaw.substring(lineBr+1);
    int nextLineBr = password.indexOf("\n");
    if (nextLineBr >= 0)
    {
        password = password.substring(0, nextLineBr);
    }
    websrv.send(200, "text/plain", "Updating Wifi...");
    wifiController->setWifi(ssid, password);
}

void handleSetupOTA()
{
    if (!authenticate())
    {
        websrv.send(403, "text/plain", "Authenticate first!");
    }

    String frameRaw = websrv.arg("plain");
    int lineBr = frameRaw.indexOf("\n");
    if (lineBr < 0)
    {
        websrv.send(400, "text/plain", "Missing password");
        return;
    }
    String username = frameRaw.substring(0, lineBr);
    String password = frameRaw.substring(lineBr+1);
    int nextLineBr = password.indexOf("\n");
    if (nextLineBr >= 0)
    {
        password = password.substring(0, nextLineBr);
    }

    Serial.printf("API Ota username \"%s\" password \"%s\"\n", username.c_str(), password.c_str());
    stCntrl->setVar(STORAGE_VARS_INDEX_OTA_USERNAME, username);
    stCntrl->setVar(STORAGE_VARS_INDEX_OTA_PASSWD, password);

    username = stCntrl->getVarStr(STORAGE_VARS_INDEX_OTA_USERNAME);
    password = stCntrl->getVarStr(STORAGE_VARS_INDEX_OTA_PASSWD);
    Serial.printf("After Save Ota username \"%s\" password \"%s\"\n", username.c_str(), password.c_str());
    updateServer.updateCredentials(username, password);
    websrv.send(200, "text/plain", "Updated OTA credentials...");
}

void handleNotFound()
{
    if (!authenticate())
    {
        websrv.send(403, "text/plain", "Authenticate first!");
    }

    websrv.send(404, "text/plain", "404 Not Found");
}

void initWebServer()
{
    websrv.on("/", HTTP_GET, handleRoot);
    websrv.on("/display", HTTP_POST, handleDisplay);
    websrv.on("/setclock/time", HTTP_POST, setClockTime);
    websrv.on("/cube/setmode", HTTP_POST, setCubeMode);
    websrv.on("/cube/getmode", HTTP_GET, getCubeMode);
    websrv.on("/pong/join", HTTP_POST, pongJoinGame);
    websrv.on("/animation/onetime", HTTP_POST, handleOneTimeAnimation);
    websrv.on("/animation/start", HTTP_POST, handleConstantAnimationStart);
    websrv.on("/animation/stop", HTTP_POST, handleConstantAnimationStop);
    websrv.on("/setup/wifi", HTTP_POST, handleSetupWifi);
    websrv.on("/setup/ota", HTTP_POST, handleSetupOTA);
    websrv.onNotFound(handleNotFound);

    String otaUsername = stCntrl->getVarStr(STORAGE_VARS_INDEX_OTA_USERNAME);
    String otaPassword = stCntrl->getVarStr(STORAGE_VARS_INDEX_OTA_PASSWD);
    updateServer.setup(&websrv, "/ota/browser");
    if (otaUsername != "" && otaPassword != "")
        updateServer.updateCredentials(otaUsername, otaPassword);

    websrv.begin();
}

void setup()
{
    Serial1.setTX(12);
    Serial1.begin(BAUDRATE, SERIAL_8N1);
    Serial.begin(115200);
    stCntrl = new StorageController{};
    wifiController = new WifiController{stCntrl};
    wifiController->initWifi();
    initWebServer();
}

void loop()
{
    websrv.handleClient();
    cController.update();
}