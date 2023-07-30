#include <Arduino.h>
#include <esp_cpu.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include <FastLED.h>
#include "src/SystemSettings.h"
#include "src/storage/FileStorage.h"
#include "src/wifiManager/WifiManager.h"
#include "src/webServer/FeqWebServer.h"


#define DATA_PIN 48 // GPIO38 on ESP32-S3 dev board
#define NUM_LEDS 1  // Number of LEDs in your strip (set it to the actual number of LEDs in your strip)

FeqWebServer webServer;
FileStorage fileStorage;
CRGB leds[NUM_LEDS];


bool isDeviceProvisioned(CredentialsType* cred){

  return ( cred == nullptr || 
          strcmp(cred->ssid,SSID_PLACE_HOLDER_STR) || 
          strcmp(cred->pwrd,PWRD_PLACE_HOLDER_STR));

}

void setup(void){

  Serial.begin(USB_SERIAL_PORT_BAUD_RATE);
  setCpuFrequencyMhz(ESP32_CLOCK_SPEED_WIFI_BLE);
  Serial.print("Current CPU Frequency: ");
  Serial.print(getCpuFrequencyMhz());
  Serial.println(" MHz");
  fileStorage.init();
  FastLED.addLeds<WS2812, DATA_PIN, GRB>(leds, NUM_LEDS);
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



  // delay(1000);
  // //digitalWrite(BUILTIN_LED, !digitalRead(BUILTIN_LED));
  // //Serial.println("Hey Hey Led ...");
  // //Define your color sequence in an array
  // CRGB colorSequence[] = {
  //   CRGB::Red,    // First color (Red)
  //   CRGB::Green,  // Second color (Green)
  //   CRGB::Blue,   // Third color (Blue)
  //   CRGB(255, 128, 0)  // Fourth color (Orange)
  // };

  // int numColors = sizeof(colorSequence) / sizeof(CRGB);

  // for (int i = 0; i < numColors; i++) {
  //   leds[0] = colorSequence[i];
  //   FastLED.show();
  //   delay(200); 
  // }

}