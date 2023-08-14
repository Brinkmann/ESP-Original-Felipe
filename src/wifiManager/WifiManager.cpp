#include "WifiManager.h"
#include "SPIFFS.h"
#include "ArduinoJson.h"
#include "../DeviceModel.h"

IPAddress localIP(192, 168, 1, 1);
AsyncWebServer server(80);

extern FeqDeviceModelType* device;

WiFiManager::WiFiManager(void){}

void stationConnectedCallback(WiFiEvent_t event, WiFiEventInfo_t inf){
    Serial.println("Wi-Fi Station connected !");
}

bool saveCredentials(CredentialsType* cred){

    return device->fileStorage->writeCredentials(SPIFFS,cred);

}

void WiFiManager::init(void){
    
    WiFi.softAPConfig(localIP, IPAddress(192, 168, 1, 1), IPAddress(255, 255, 255, 0));

    if(!WiFi.softAP(DEVICE_WIFI_MANAGER_SSID, DEVICE_WIFI_MANAGER_PWRD)){
        Serial.println("WiFi Manager was unable to start !");
        return;
    }
    
    WiFi.onEvent(stationConnectedCallback,ARDUINO_EVENT_WIFI_AP_STACONNECTED);
    Serial.print("WiFi manager at : ");
    Serial.println(WiFi.softAPIP());
    
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(SPIFFS, "/wifi_manager.html", "text/html");
    });

    server.on(
        "/setup",
        HTTP_POST,
        [](AsyncWebServerRequest * request){
        },
            NULL,
        [](AsyncWebServerRequest * request, uint8_t *data, size_t len, size_t index, size_t total) {
            char jsonBuffer[1024];
            size_t jsonLen = 0;
            if (jsonLen + len < sizeof(jsonBuffer) - 1) {
                memcpy(jsonBuffer + jsonLen, data, len);
                jsonLen += len;
            } else {
                Serial.println("JSON request larger than expected.");
                request->send(500);
                return;
            }
            if (index + len == total) {
                jsonBuffer[jsonLen] = '\0';
                DynamicJsonDocument jsonDocument(1024); 
                DeserializationError error = deserializeJson(jsonDocument, jsonBuffer);
                if (error) {
                    Serial.println("Failed to parse JSON");
                    request->send(400); 
                } else {
                    JsonObject jsonData = jsonDocument.as<JsonObject>();
                    const char* ssidFromJson = jsonData["ssid"];
                    const char* passwordFromJson = jsonData["password"];
                    Serial.println("SSID from JSON request: ");
                    Serial.println(ssidFromJson);
                    Serial.println("Password from JSON request: ");
                    Serial.println(passwordFromJson);
                    CredentialsType cred;
                    uint8_t ssidLength     = measureJson(jsonData["ssid"]);
                    uint8_t passwordLength = measureJson(jsonData["password"]);
                    cred.pwrdLength = passwordLength - 1;
                    for(uint8_t k = 0; k < cred.pwrdLength; k++){
                        cred.pwrd[k] = passwordFromJson[k];
                    }
                    cred.ssidLength = ssidLength - 1;
                    for(uint8_t k = 0; k < cred.ssidLength; k++){
                        cred.ssid[k] = ssidFromJson[k];
                    }
                    if(saveCredentials(&cred)){
                        request->send(200, "text/plain", "FEQ WiFi Credentials saved correctly.");
                    }
                    else{
                        Serial.println("Failed to save credentials");
                        request->send(400); 
                    }
                    Serial.println("Device Credentials saved succesfully !");
                    delay(3000);
                    ESP.restart();
                }
            }
    });
    server.serveStatic("/", SPIFFS, "/");
    server.begin();
}