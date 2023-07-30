#include "FeqWebServer.h"
#include "Arduino.h"
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include "SPIFFS.h"


IPAddress localIPServer(192, 168, 4, 1);

AsyncWebServer serverFeq(80);

FeqWebServer::FeqWebServer(){}

static uint8_t stationsConnected = 0;

void stationConnectedCallbackFeqServer(WiFiEvent_t event, WiFiEventInfo_t inf){
    Serial.print("Wi-Fi Station connected No = ");
    Serial.println(++stationsConnected);
}

void FeqWebServer::init(CredentialsType* cred){

    if(cred == nullptr){
        Serial.println("Invalid credentials for web server.");
    }
    WiFi.softAPConfig(localIPServer, IPAddress(192, 168, 4, 1), IPAddress(255, 255, 255, 0));

    if(!WiFi.softAP((const char*)cred->ssid,(const char*)cred->pwrd)){
        Serial.println("Failed setting Web server access point.");
    }

    WiFi.onEvent(stationConnectedCallbackFeqServer,ARDUINO_EVENT_WIFI_AP_STACONNECTED);
    Serial.print("FEQ Server at : ");
    Serial.println(WiFi.softAPIP());

    serverFeq.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(SPIFFS, "/index.html", "text/html");
    });

    serverFeq.serveStatic("/", SPIFFS, "/");
    serverFeq.begin();

}