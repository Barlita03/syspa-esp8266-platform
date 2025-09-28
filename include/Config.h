#ifndef CONFIG_H
#define CONFIG_H

// Configuración WiFi
#define WIFI_SSID ""
#define WIFI_PASSWORD ""

// Configuración MQTT
#define MQTT_SERVER "192.168.0.62"
#define MQTT_PORT 1883
#define MQTT_CLIENT_ID "ESP8266Client"
#define MQTT_UPDATE_TOPIC "update"
#define MQTT_RESET_WIFI_TOPIC "reset_wifi"
#define MQTT_STATUS_TOPIC "status"
#define MQTT_STATUS_RESPONSE_TOPIC "status/response"

// Configuración OTA
#define OTA_SERVER "192.168.0.62"
#define OTA_PORT 8080
#define FIRMWARE_VERSION "1.0.0"

// Configuración Serial
#define SERIAL_BAUD_RATE 115200

// Timeouts y delays
#define WIFI_CONNECT_TIMEOUT 30000  // 30 segundos
#define MQTT_RECONNECT_DELAY 5000   // 5 segundos

// Configuración Portal WiFi
#define PORTAL_TIMEOUT 300000       // 5 minutos para timeout del portal
#define AP_NAME_PREFIX "ESP8266-Config-"

#endif