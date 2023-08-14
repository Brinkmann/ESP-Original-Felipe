#include "FileStorage.h"

#ifndef FILE_STORAGE_CREDENTIALS_PATH 
#define FILE_STORAGE_CREDENTIALS_PATH  "/credentials/creds.json"
#endif 

FileStorage::FileStorage(){
    credentials.pwrdLength = 0;
    credentials.ssidLength = 0;
}

void FileStorage::init(void){
    if (!SPIFFS.begin(true)){
        while(true){
            delay(2000);
            log_e("Error mounting SPIFFS.");
        }
    }
    log_i("SPI Flash File Storage initialized successfully !");
    readFileCredentials();
}

String FileStorage::readFileTxt(fs::FS &fs, const char * path){
  log_d("Reading file: %s\r\n", path);
  File file = fs.open(path);
  if(!file || file.isDirectory()){
    log_e("- failed to open file for reading");
    return String();
  }
  String fileContent;
  while(file.available()){
    fileContent = file.readString();
    break;     
  }
  return fileContent;
}

void FileStorage::readFileCredentials(void){

    if(!SPIFFS.exists(FILE_STORAGE_CREDENTIALS_PATH)){
        log_e("Credentials file do not exist.");
        return;
    }
    File file = SPIFFS.open("/credentials/creds.json", "r");
    if (!file) {
        log_e("Failed to open credentials file");
        return;
    }
    StaticJsonDocument<200> jsonDoc;
    DeserializationError error = deserializeJson(jsonDoc, file);
    if (error) {
        log_e("Failed to read JSON file");
        file.close();
        return;
    }
    const char* SSID     = jsonDoc["SSID"];
    const char* Password = jsonDoc["Password"]; 
    uint8_t ssidLength     = measureJson(jsonDoc["SSID"]);
    uint8_t passwordLength = measureJson(jsonDoc["Password"]);
    file.close();
    credentials.pwrdLength = passwordLength - 1;
    for(uint8_t k = 0; k < credentials.pwrdLength; k++){
        credentials.pwrd[k] = Password[k];
    }
    credentials.ssidLength = ssidLength - 1;
    for(uint8_t k = 0; k < credentials.ssidLength; k++){
        credentials.ssid[k] = SSID[k];
    }
}

bool FileStorage::writeCredentials(fs::FS &fs, CredentialsType* cred){

    if(cred != nullptr){

        File file = fs.open(FILE_STORAGE_CREDENTIALS_PATH, FILE_WRITE);
        if(!file){
            log_e("Failed to open file for writing");
            return false;
        }

        log_w("Proceeding to save the following credentials ");
        log_w("SSID:  %s , length = %d",cred->ssid,cred->ssidLength);
        log_w("Password: %s , length = %d",cred->pwrd,cred->pwrdLength);
        DynamicJsonDocument jsonDocument(1024);
        jsonDocument["SSID"] = cred->ssid;
        jsonDocument["Password"] = cred->pwrd;
        serializeJson(jsonDocument, file);
        file.close();
        return true;
    }
    else{
        log_e("Credentials do not exist, Failed updating SPIFFS !");
        return false;
    }

}

CredentialsType* FileStorage::getCredentials(void){    
    
    if( credentials.pwrdLength < SYSTEM_CREDENTIALS_MIN_LENGTH ||
        credentials.pwrdLength > SYSTEM_CREDENTIALS_MAX_LENGTH || 
        credentials.ssidLength < SYSTEM_CREDENTIALS_MIN_LENGTH ||
        credentials.ssidLength > SYSTEM_CREDENTIALS_MAX_LENGTH
        ){
        return nullptr;
    }
    return &credentials;
}