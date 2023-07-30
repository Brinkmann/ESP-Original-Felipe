#ifndef FEQ_WEB_SERVER_H
#define FEQ_WEB_SERVER_H
#include <Arduino.h>
#include "../SystemTypes.h"

class FeqWebServer{

    public:
        FeqWebServer();
        void init(CredentialsType* cred);
    private:

};

#endif