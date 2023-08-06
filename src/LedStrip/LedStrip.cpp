#include "LedStrip.h"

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

volatile LedPatternAttributes ledPatternStrip;

void ledStripTask(void *pvParameters) {
  uint8_t brightness = 255;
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
            static bool toggle  = false;
            for(uint8_t k = 0; k < RGB_LED_STRIP_NUMBER_OF_LEDS; k ++){
              leds[k] = (toggle) ? 
              colorsAvailable[ledPatternStrip.patternActive-1]:CRGB::Black;
            }
            toggle = true;
            //toggle = !toggle;
        }
        else{
          for(uint8_t k = 0; k < RGB_LED_STRIP_NUMBER_OF_LEDS; k ++){
            leds[k] = CRGB::Black;
          }
        }
        FastLED.show();
        //FastLED.setBrightness(brightness);
        //brightness += 25;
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
    xTaskCreate(ledStripTask, "ledTask",10000, NULL, 1, NULL);

}