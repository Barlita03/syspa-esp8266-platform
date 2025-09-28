#ifndef OTAMANAGER_H
#define OTAMANAGER_H

#include <ESP8266HTTPClient.h>
#include <ESP8266httpUpdate.h>
#include <WiFiClient.h>
#include "Config.h"

class OTAManager {
public:
    OTAManager();
    void performUpdate(String url);
    void setupCallbacks();
    
private:
    void handleUpdateResult(t_httpUpdate_return result);
};

#endif