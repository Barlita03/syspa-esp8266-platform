#ifndef MQTTMANAGER_H
#define MQTTMANAGER_H

#include <PubSubClient.h>
#include <ESP8266WiFi.h>
#include "Config.h"

// Definición de callback function type
typedef void (*MessageCallback)(String topic, String message);

class MQTTManager {
public:
    MQTTManager(WiFiClient& wifiClient);
    bool begin();
    void loop();
    bool isConnected();
    void setMessageCallback(MessageCallback callback);
    bool subscribe(const char* topic);
    bool publish(const char* topic, const char* message);
    
private:
    PubSubClient client;
    MessageCallback messageCallback;
    bool reconnect();
    void onMessageReceived(char* topic, byte* payload, unsigned int length);
    String payloadToString(byte* payload, unsigned int length);
    
    // Static wrapper para el callback de PubSubClient
    static MQTTManager* instance;
    static void staticCallback(char* topic, byte* payload, unsigned int length);
};

#endif