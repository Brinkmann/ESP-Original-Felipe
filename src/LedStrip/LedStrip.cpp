#include "LedStrip.h"
#include "../SystemTypes.h"
#include "../DeviceModel.h"

CRGB leds[RGB_LED_STRIP_NUMBER_OF_LEDS];
CRGB colorsAvailable[] = {
    CRGB::Red,    
    CRGB::Green,  
    CRGB::Blue,   
    CRGB::Orange,  
    CRGB::Purple,
    CRGB::BlueViolet, 
    CRGB::YellowGreen,
    CRGB::White,
};


CRGB coloursAvailable[] = {

    CRGB::Red,    
    CRGB::Green,  
    CRGB::Blue,   
    CRGB::Yellow,  
    CRGB::Purple,
    CRGB::DarkBlue, 
    CRGB::Magenta,
    CRGB::Tomato,

};

volatile LedPatternAttributes ledPatternStrip;

#if DEVICE_MODE_OPERATION == DEVICE_MODE_CONTROLLER

FeqPatterns feqPatterns;

#endif

void ledStripTask(void *pvParameters) {
  vTaskDelay(pdMS_TO_TICKS(300));
  log_i("System patterns found = %d",feqPatterns.patternsCount);
  for(uint8_t k = 0; k < feqPatterns.patternsCount; k ++){
    SystemPattern* pattern = &feqPatterns.patterns[k];
    log_i("name: %s , duration: %d Secs , phasesCount %d",
        pattern->name,
        pattern->duration,
        pattern->phasesCount);
  }
  ledPatternStrip.patternActive = -1;
  uint8_t colorsCount = sizeof(colorsAvailable)/sizeof(CRGB);
  for(uint8_t l = 0; l < RGB_LED_STRIP_NUMBER_OF_LEDS; l ++){
      leds[l] = colorsAvailable[0];
      FastLED.show();
      vTaskDelay(pdMS_TO_TICKS(10));
  }
  for(uint8_t l = 0; l < RGB_LED_STRIP_NUMBER_OF_LEDS; l ++){
      leds[l] = CRGB::Black;
      FastLED.show();
  }  
  while (true) {
    if(ledPatternStrip.patternActive > 0 && 
       ledPatternStrip.patternActive <= colorsCount){
        if(ledPatternStrip.state){
            static bool toggle  = true;
            for(uint8_t k = 0; k < RGB_LED_STRIP_NUMBER_OF_LEDS; k ++){
              leds[k] = (toggle) ? 
              colorsAvailable[ledPatternStrip.patternActive-1]:CRGB::Black;
            }
            //toggle = !toggle;
            //ledPatternStrip.state = false;
        }
        else{
          for(uint8_t k = 0; k < RGB_LED_STRIP_NUMBER_OF_LEDS; k ++){
            leds[k] = CRGB::Black;
          }
        }
        FastLED.show();
    }
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

LedStrip::LedStrip(){}

void LedStrip::init(void){

    FastLED.addLeds<WS2813, 
                    RGB_LED_STRIP_DATA_PIN_PRIMARY, 
                    GRB>(leds, RGB_LED_STRIP_NUMBER_OF_LEDS);
    FastLED.setBrightness(255);
    xTaskCreate(ledStripTask, "ledStripTask",20000, NULL, 1, NULL);

}