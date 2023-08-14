#ifndef SYSTEM_TYPES_H
#define SYSTEM_TYPES_H
#include "esp32-hal-log.h"

/**
 * @note Credentials constant settings.
 * 
 */
#ifndef SSID_PLACE_HOLDER_STR
#define SSID_PLACE_HOLDER_STR "PlaceHolderSSID"
#endif 
#ifndef PWRD_PLACE_HOLDER_STR
#define PWRD_PLACE_HOLDER_STR "PlaceHolderPassword"
#endif 
#ifndef SYSTEM_CREDENTIALS_MAX_LENGTH
#define SYSTEM_CREDENTIALS_MAX_LENGTH 32U
#endif
#ifndef SYSTEM_CREDENTIALS_MIN_LENGTH
#define SYSTEM_CREDENTIALS_MIN_LENGTH 2U
#endif

typedef struct CredentialsType{

    char pwrd[SYSTEM_CREDENTIALS_MAX_LENGTH];
    uint8_t pwrdLength;
    char ssid[SYSTEM_CREDENTIALS_MAX_LENGTH];
    uint8_t ssidLength;

}CredentialsType;

#endif 