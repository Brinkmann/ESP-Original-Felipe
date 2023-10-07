#include "LedStrip.h"
#include "../SystemTypes.h"
#include "../DeviceModel.h"

CRGB leds[RGB_LED_STRIP_NUMBER_OF_LEDS];

#ifndef LED_STRIP_TASK_SLEEP_MS
#define LED_STRIP_TASK_SLEEP_MS 100
#endif

CRGB colorsAvailable[] = {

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

typedef struct PatternState{

  bool running;
  bool actionRunning;
  uint8_t activePattern;
  uint8_t currentPhaseIndex;
  uint8_t currentAction;
  uint32_t currentTimeout;

} PatternState;

static PatternState patternState = {

  .running = false,
  .actionRunning = false,
  .activePattern = 0xFF,
  .currentPhaseIndex = 0, 
  .currentAction = 0,
  .currentTimeout = 0,

};

const char* colorToName(const CRGB color){

  if(CRGB::Red == color) return "Red";
  if(CRGB::Green == color) return "Green";
  if(CRGB::Blue == color) return "Blue";
  if(CRGB::Yellow == color) return "Yellow";
  if(CRGB::Purple == color) return "Purple";
  if(CRGB::DarkBlue == color) return "DarkBlue";
  if(CRGB::Magenta == color) return "Magenta";
  if(CRGB::Tomato == color) return "Tomato";
  return "Unknown";

}

static void displayPatternInformation(uint8_t patternIndex){

  if(patternIndex > feqPatterns.patternsCount){
    log_e("Invalid pattern index = %d",patternIndex);
    return;
  }
  const SystemPattern* const pattern = &feqPatterns.patterns[patternIndex];
  log_i("Pattern duration : %d , name = %s , phases =%d",
        pattern->duration, pattern->name,pattern->phasesCount);
  for(uint8_t k = 0; k < pattern->phasesCount; k++){
    const PatternPhase* const phase = &pattern->phases[k];
    log_i("Feautres for phase : %d -> node count -> %d , index -> %d",
          k,phase->nodeCount,phase->index);
    for(uint8_t node = 0; node < phase->nodeCount; ++node){
      const NodeAction* const action = &phase->actions[node];
      log_i("node %d , Duration = %d , Colour = 0x%04X , %s",
              action->index,action->duration,
              action->colour,colorToName(action->colour));
    }
  }

}

static void displayPatternsAvailable(void){

  vTaskDelay(pdMS_TO_TICKS(500));
  log_i("System patterns found = %d",feqPatterns.patternsCount);
  for(uint8_t k = 0; k < feqPatterns.patternsCount; k ++){
    const SystemPattern* const pattern = &feqPatterns.patterns[k];
    log_i("name: %s , duration: %d Secs , phasesCount %d",
        pattern->name,
        pattern->duration,
        pattern->phasesCount);
  }

}

static const PatternPhase* getCurrentPhase(uint8_t phaseIndex, uint8_t patternIndex){
  return &feqPatterns.patterns[patternIndex].phases[phaseIndex];
}

static const SystemPattern* getCurrentPattern(uint8_t index){
  return &feqPatterns.patterns[index];
}

static bool checkForPatternUpdates(void){

  if(ledPatternStrip.receviedUpdate){
    ledPatternStrip.receviedUpdate = false;
    return true;
  }
  return false;

}

static void fillStrip(const CRGB colour){

  for(uint8_t k = 0; k < RGB_LED_STRIP_NUMBER_OF_LEDS; k ++){
    leds[k] = colour;
  }
  FastLED.show();

}

static void performNodeAction(const NodeAction* action){

  if(!patternState.actionRunning){
    log_i("Executing action for node %d phase %d, duration %d seconds, color: %s",
          action->index,
          patternState.currentPhaseIndex+1,
          action->duration,
          colorToName(action->colour));
    patternState.currentTimeout = action->duration * 10;
    patternState.actionRunning = true;
    if(action->index == 1){
      fillStrip(action->colour);
    }
    else{
      //log_w("Should be now sending the action accross to the corresponding node.");
      //log_w("Action for node %d, duration %d seconds, color: %s",
      //    action->index,action->duration,colorToName(action->colour));
    }
  }
  else{

    if(--patternState.currentTimeout == 0){
        // log_i("Action %d Pattern %d has completed after %d seconds ",
        //       patternState.currentAction,
        //       patternState.currentPhaseIndex,
        //       action->duration);
        //log_w("Should now clear the current action before proceeding to the next");
        if(action->index == 1){
          fillStrip(CRGB::Black);
        }
        else{
          // log_w("Action for node %d, duration %d seconds, color: %s , MUST BE CLEARED AT THIS POINT.",
          //       action->index,action->duration,colorToName(CRGB::Black));
        }
        patternState.currentAction ++;
        patternState.actionRunning = false;
    }

  }

}

static void configurePatternStateToStartSequence(void){

  patternState.activePattern = ledPatternStrip.patternActive;
  patternState.running       = ledPatternStrip.state;
  patternState.currentPhaseIndex = 0;
  patternState.currentAction  = 0;
  patternState.currentTimeout = 0;
  // Should clear all nodes colours when this happens. 
  fillStrip(CRGB::Black);
  log_i("Controller received command to %s pattern %d ",(ledPatternStrip.state)?"START":"STOP",
        ledPatternStrip.patternActive);
  log_i("Should send a command to turn all nodes OFF, to start/stop a new pattern.");

}

static bool isValidPhase(const PatternPhase* phase){
  if(patternState.currentPhaseIndex >= PATTERN_PAHSES_MAX_N ||
     phase == nullptr){
    patternState.running = false;
    log_e("Invalid phase aborting sequence.");
    return false;
  }
  return true;
}

static bool isValidPattern(const SystemPattern* pattern){

  if(patternState.activePattern >= PATTERNS_MAX_SUPPORTED_N || 
     pattern == nullptr){
    patternState.running = false;
    log_e("Invalid pattern abort sequence.");
    return false;
  }
  return true;

}

static bool hasCurrentPhaseCompleted(const PatternPhase* phase){

  return (patternState.currentAction >= phase->nodeCount);

}

static void runPatternSequence(void){

  const PatternPhase* phase    = getCurrentPhase(patternState.currentPhaseIndex,
                                                    patternState.activePattern);
  const SystemPattern* pattern = getCurrentPattern(patternState.activePattern);

  if(!isValidPhase(phase)) return;
  if(!isValidPattern(pattern)) return;

  if(hasCurrentPhaseCompleted(phase)){
    log_w("Phase %d has completed execution",patternState.currentPhaseIndex+1);
    patternState.actionRunning = false;
    patternState.currentPhaseIndex ++;
    patternState.currentAction = 0;
    if(patternState.currentPhaseIndex >= pattern->phasesCount){
      log_w("Pattern %d has completed all phases , "
            "finish and turn all other nodes OFF.",
             patternState.activePattern);
      patternState.currentPhaseIndex = 0;
      patternState.running = false;
      return;
    }
    log_w("Start execution of Phase %d",patternState.currentPhaseIndex+1);
    phase = getCurrentPhase(patternState.currentPhaseIndex,
                            patternState.activePattern);
  }
  performNodeAction(&phase->actions[patternState.currentAction]);

}

static void evaluateStripState(void){

  if(checkForPatternUpdates()){
    configurePatternStateToStartSequence();
  }
  if(patternState.running){
    runPatternSequence();
  }

}

void ledStripTask(void *pvParameters){
  displayPatternsAvailable();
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
  log_i("FEQ Led strip is ready to receive commands. ");
  while(true){

    evaluateStripState();
    vTaskDelay(pdMS_TO_TICKS(LED_STRIP_TASK_SLEEP_MS));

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

#endif
