#ifndef FILE_STORAGE_H
#define FILE_STORAGE_H
#include "Arduino.h"
#include "SPIFFS.h"
#include "ArduinoJson.h"
#include "../SystemTypes.h"

class FileStorage{

    public: 
        FileStorage(void);
        void init(void);
        CredentialsType* getCredentials(void);
        bool writeCredentials(fs::FS &fs,CredentialsType* cred);
    private:
        void readFileCredentials(void);
        String readFileTxt(fs::FS &fs, const char * path);
        CredentialsType credentials;

};

#endif


