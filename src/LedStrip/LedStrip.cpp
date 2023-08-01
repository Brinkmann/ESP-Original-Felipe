#include "LedStrip.h"

CRGB leds[RGB_LED_STRIP_NUMBER_OF_LEDS];

void ledStripTask(void *pvParameters) {
  while (true) {
    Serial.println("Running LEDs");
    delay(5000);
    CRGB colorSequence[] = {
        CRGB::Red,    
        CRGB::Green,  
        CRGB::Blue,   
        CRGB::HotPink,  
    };

    int numColors = sizeof(colorSequence) / sizeof(CRGB);

    for (int i = 0; i < numColors; i++) {
        leds[0] = colorSequence[i];
        FastLED.show();
        delay(5000); 
    }
  }
}

LedStrip::LedStrip(){}

void LedStrip::init(void){

    FastLED.addLeds<WS2812, 
                    RGB_LED_STRIP_DATA_PIN_PRIMARY, 
                    GRB>(leds, RGB_LED_STRIP_NUMBER_OF_LEDS);
    xTaskCreate(ledStripTask, "ledTask", 2048, NULL, 1, NULL);

}