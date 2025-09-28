#include "OTAManager.h"

OTAManager::OTAManager() {
    setupCallbacks();
}

void OTAManager::setupCallbacks() {
    ESPhttpUpdate.setLedPin(LED_BUILTIN, LOW);
    
    ESPhttpUpdate.onStart([]() {
        Serial.println("Iniciando actualización...");
    });
    
    ESPhttpUpdate.onEnd([]() {
        Serial.println("Actualización completada. Reiniciando...");
    });
    
    ESPhttpUpdate.onProgress([](int cur, int total) {
        Serial.printf("Progreso: %u%%\r", (cur / (total / 100)));
    });
    
    ESPhttpUpdate.onError([](int error) {
        Serial.printf("Error en actualización: %d\n", error);
    });
}

void OTAManager::performUpdate(String url) {
    Serial.println("Iniciando actualización OTA...");
    Serial.print("URL del firmware: ");
    Serial.println(url);
    
    WiFiClient otaClient;
    t_httpUpdate_return result = ESPhttpUpdate.update(otaClient, url);
    
    handleUpdateResult(result);
}

void OTAManager::handleUpdateResult(t_httpUpdate_return result) {
    switch (result) {
        case HTTP_UPDATE_FAILED:
            Serial.printf("Error en actualización HTTP: (%d): %s\n", 
                         ESPhttpUpdate.getLastError(), 
                         ESPhttpUpdate.getLastErrorString().c_str());
            break;
            
        case HTTP_UPDATE_NO_UPDATES:
            Serial.println("No hay actualizaciones disponibles");
            break;
            
        case HTTP_UPDATE_OK:
            Serial.println("Actualización exitosa. El ESP se reiniciará.");
            break;
            
        default:
            Serial.println("Estado de actualización desconocido");
            break;
    }
}