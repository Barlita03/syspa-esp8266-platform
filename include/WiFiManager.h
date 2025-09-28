#ifndef WIFIMANAGER_H
#define WIFIMANAGER_H

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DNSServer.h>
#include <EEPROM.h>
#include "Config.h"

class WiFiManager {
public:
    WiFiManager();
    bool begin();
    bool isConnected();
    void printConnectionInfo();
    String getLocalIP();
    void handleClient();
    void clearStoredCredentials();  // Función para limpiar EEPROM
    bool isPortalActive();          // Verificar si el portal está activo
    
private:
    ESP8266WebServer server;
    DNSServer dnsServer;
    bool portalActive;
    String savedSSID;
    String savedPassword;
    
    // Métodos privados
    void waitForConnection();
    bool connectToSavedWiFi();
    void startConfigPortal();
    void handleRoot();
    void handleWifiSave();
    void handleNotFound();
    bool loadCredentials();
    void saveCredentials(String ssid, String password);
    String scanNetworks();
    String getConfigPage();
};

#endif