#include <Arduino.h>
#include <esp_cpu.h>
#include "src/SystemSettings.h"
#include "src/storage/FileStorage.h"
#include "src/wifiManager/WifiManager.h"
#include "src/webServer/FeqWebServer.h"
#include "src/LedStrip/LedStrip.h"
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"


FeqWebServer webServer;
FileStorage fileStorage;
LedStrip ledStrip;


static bool isDeviceProvisioned(CredentialsType* cred){

  return ( cred == nullptr || 
          strcmp(cred->ssid,SSID_PLACE_HOLDER_STR) || 
          strcmp(cred->pwrd,PWRD_PLACE_HOLDER_STR));

}

static void setDeviceMcuSpeed(void){

  setCpuFrequencyMhz(ESP32_CLOCK_SPEED_WIFI_BLE);
  Serial.print("Current CPU Frequency: ");
  Serial.print(getCpuFrequencyMhz());
  Serial.println(" MHz");

}

void setup(void){

  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);
  Serial.begin(USB_SERIAL_PORT_BAUD_RATE);
  fileStorage.init();
  ledStrip.init();
  CredentialsType* cred = fileStorage.getCredentials();
  if(isDeviceProvisioned(cred)){
      Serial.println("Device has been provisioned with: ");
      Serial.print("PWRD: ");
      Serial.println(cred->pwrd);
      Serial.print("SSID: ");
      Serial.println(cred->ssid);
      webServer.init(cred);
  }
  else{
      WiFiManager wifiManager;
      wifiManager.init();
  }
  
}

void loop(void){
  vTaskDelay(pdMS_TO_TICKS(500));
}