#include "MQTTManager.h"

// Definición de la instancia estática
MQTTManager* MQTTManager::instance = nullptr;

MQTTManager::MQTTManager(WiFiClient& wifiClient) : client(wifiClient) {
    instance = this;
    messageCallback = nullptr;
}

bool MQTTManager::begin() {
    client.setServer(MQTT_SERVER, MQTT_PORT);
    client.setCallback(staticCallback);
    
    // Aumentar el buffer size para mensajes largos (por defecto es 256 bytes)
    client.setBufferSize(2048);  // 2KB para el reporte de status
    
    return reconnect();
}

void MQTTManager::loop() {
    if (!client.connected()) {
        reconnect();
    }
    client.loop();
}

bool MQTTManager::isConnected() {
    return client.connected();
}

void MQTTManager::setMessageCallback(MessageCallback callback) {
    messageCallback = callback;
}

bool MQTTManager::subscribe(const char* topic) {
    if (client.connected()) {
        return client.subscribe(topic);
    }
    return false;
}

bool MQTTManager::publish(const char* topic, const char* message) {
    if (client.connected()) {
        return client.publish(topic, message);
    }
    return false;
}

bool MQTTManager::reconnect() {
    int attempts = 0;
    const int maxAttempts = 3;
    
    while (!client.connected() && attempts < maxAttempts) {
        Serial.print("Conectando a MQTT...");
        
        if (client.connect(MQTT_CLIENT_ID)) {
            Serial.println("Conectado!");
            // Suscribirse automáticamente a los topics
            subscribe(MQTT_UPDATE_TOPIC);
            subscribe(MQTT_RESET_WIFI_TOPIC);
            subscribe(MQTT_STATUS_TOPIC);
            return true;
        } else {
            Serial.print("Fallo, rc=");
            Serial.print(client.state());
            Serial.println(" intentando de nuevo en 5s");
            delay(MQTT_RECONNECT_DELAY);
            attempts++;
        }
    }
    
    return false;
}

void MQTTManager::onMessageReceived(char* topic, byte* payload, unsigned int length) {
    String message = payloadToString(payload, length);
    
    Serial.print("Mensaje recibido en topic [");
    Serial.print(topic);
    Serial.print("]: ");
    Serial.println(message);
    
    if (messageCallback) {
        messageCallback(String(topic), message);
    }
}

String MQTTManager::payloadToString(byte* payload, unsigned int length) {
    String message = "";
    for (unsigned int i = 0; i < length; i++) {
        message += (char)payload[i];
    }
    return message;
}

// Callback estático que redirige al método de instancia
void MQTTManager::staticCallback(char* topic, byte* payload, unsigned int length) {
    if (instance) {
        instance->onMessageReceived(topic, payload, length);
    }
}