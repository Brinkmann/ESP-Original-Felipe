#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H
#include "Arduino.h"
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include "../SystemSettings.h"
#include "../storage/FileStorage.h"

class WiFiManager{

    public: 
        WiFiManager(void);
        void init(void);
    private:

};


#endif