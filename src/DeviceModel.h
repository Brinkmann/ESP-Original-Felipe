#ifndef DEVICE_MODEL_H
#define DEVICE_MODEL_H
#include "storage/FileStorage.h"
#include "wifiManager/WifiManager.h"
#include "webServer/FeqWebServer.h"
#include "LedStrip/LedStrip.h"

typedef struct FeqDeviceModelType{

    FeqWebServer* webServer;
    FileStorage* fileStorage;
    LedStrip* ledStrip;
    WiFiManager* wifiManager;

}FeqDeviceModelType;

#endif