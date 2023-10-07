#ifndef LED_STRIP_H
#define LED_STRIP_H
#include "Arduino.h"
#include <FastLED.h>
#include "../SystemSettings.h"

typedef struct LedPatternAattributes{

    int patternActive;
    bool state;
    bool receviedUpdate;

} LedPatternAttributes;

class LedStrip{

    public:
     LedStrip();
     void init(void);
    private:

};

#endif