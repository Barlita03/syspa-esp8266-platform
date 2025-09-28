#include <ESP8266WiFi.h>
#include "Config.h"
#include "WiFiManager.h"
#include "MQTTManager.h"
#include "OTAManager.h"

// Instancias de las bibliotecas
WiFiClient espClient;
WiFiManager wifiManager;
MQTTManager mqttManager(espClient);
OTAManager otaManager;

// Declaración de funciones
void onMQTTMessage(String topic, String message);
String generateStatusReport();

// Variables globales para control de estado
bool mqttInitialized = false;
bool lastWifiStatus = false;

void initializeMQTT() {
  if (!mqttInitialized && wifiManager.isConnected()) {
    Serial.println("🔄 Inicializando MQTT...");
    
    // Configurar callback para mensajes MQTT
    mqttManager.setMessageCallback(onMQTTMessage);
    
    // Inicializar MQTT
    if (mqttManager.begin()) {
      Serial.println("✅ MQTT inicializado correctamente");
      mqttInitialized = true;
      
      // Publicar estado inicial
      String statusMsg = "ESP8266 conectado - IP: " + wifiManager.getLocalIP() + 
                        " - SSID: " + WiFi.SSID() + 
                        " - Firmware: " + String(FIRMWARE_VERSION);
      mqttManager.publish(MQTT_STATUS_TOPIC, statusMsg.c_str());
      
    } else {
      Serial.println("❌ Error al conectar MQTT");
    }
  }
}

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);
  Serial.println();
  
  // Inicializar WiFi
  Serial.println("🔧 Inicializando WiFi...");
  wifiManager.begin();  // Siempre ejecuta, sin importar el resultado
  
  // Si WiFi está conectado desde el inicio, inicializar MQTT
  if (wifiManager.isConnected()) {
    Serial.println("✅ WiFi conectado desde el inicio");
    initializeMQTT();
  } else {
    Serial.println("⏳ WiFi no conectado - esperando configuración via portal");
  }
}

void loop() {
  // Manejar el portal de configuración WiFi si está activo
  wifiManager.handleClient();
  
  // Detectar cambios en el estado de WiFi
  bool currentWifiStatus = wifiManager.isConnected();
  
  // Si WiFi se acaba de conectar (transición de false a true)
  if (currentWifiStatus && !lastWifiStatus) {
    Serial.println("🎉 WiFi conectado detectado!");
    initializeMQTT();
  }
  
  // Si WiFi se desconectó
  if (!currentWifiStatus && lastWifiStatus) {
    Serial.println("⚠️ WiFi desconectado detectado!");
    mqttInitialized = false;  // Marcar MQTT como no inicializado
  }
  
  lastWifiStatus = currentWifiStatus;
  
  // Solo procesar MQTT si está inicializado y WiFi conectado
  if (mqttInitialized && currentWifiStatus) {
    mqttManager.loop();
  }
}

// Función para generar reporte simplificado de estado
String generateStatusReport() {
  String report = "=== ESP8266 STATUS ===\n";
  
  // Información esencial del sistema
  report += "Chip ID: " + String(ESP.getChipId()) + "\n";
  report += "Firmware: " + String(FIRMWARE_VERSION) + "\n";
  report += "Uptime: " + String(millis() / 1000) + " seconds\n";
  
  // Estado de conexión
  if (wifiManager.isConnected()) {
    report += "Status: CONNECTED\n";
    report += "SSID: " + WiFi.SSID() + "\n";
    report += "IP: " + WiFi.localIP().toString() + "\n";
  } else {
    report += "Status: DISCONNECTED\n";
    report += "SSID: N/A\n";
    report += "IP: N/A\n";
  }
  
  // Cliente MQTT
  report += "Client ID: " + String(MQTT_CLIENT_ID) + "\n";
  
  report += "=== END ===";
  
  return report;
}

// Callback para manejar mensajes MQTT recibidos
void onMQTTMessage(String topic, String message) {
  Serial.println("📨 MQTT Message received - Topic: " + topic + " | Message: " + message);
  
  if (topic == MQTT_UPDATE_TOPIC) {
    otaManager.performUpdate(message);
  } 
  else if (topic == MQTT_RESET_WIFI_TOPIC) {
    if (message == "reset" || message == "clear" || message == "1") {
      Serial.println("🔄 Comando MQTT recibido: Reset WiFi");
      
      // Publicar estado antes del reset
      mqttManager.publish(MQTT_STATUS_TOPIC, "Reseteando credenciales WiFi...");
      delay(1000);
      
      // Limpiar credenciales
      wifiManager.clearStoredCredentials();
      
      // Publicar confirmación
      mqttManager.publish(MQTT_STATUS_TOPIC, "Credenciales borradas. Reiniciando...");
      delay(2000);
      
      // Reiniciar ESP
      Serial.println("🔄 Reiniciando ESP8266...");
      ESP.restart();
    }
  }
  else if (topic == MQTT_STATUS_TOPIC) {
    
    if (message == "check" || message == "status" || message == "1") {
      // Cualquier mensaje al topic "status" trigger un reporte simplificado
      Serial.println("📊 Status request received, generating report...");
      
      String statusReport = generateStatusReport();
      
      // Publicar el reporte
      mqttManager.publish(MQTT_STATUS_TOPIC, statusReport.c_str());
      
      // También imprimir en serial para debugging
      Serial.println("📋 STATUS REPORT:");
      Serial.println(statusReport);
    }
  }
}