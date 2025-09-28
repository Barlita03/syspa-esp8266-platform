# ESP-BasicMQTT - Versión Refactorizada

Este proyecto ha sido refactorizado para separar la lógica en bibliotecas especializadas, siguiendo mejores prácticas de programación y el principio de responsabilidad única.

## Estructura del Proyecto

```
ESP-BasicMQTT/
├── src/
│   └── main.cpp                 # Archivo principal simplificado
├── include/
│   ├── Config.h                 # Configuración centralizada
│   ├── WiFiManager.h           # Header para gestión WiFi
│   ├── MQTTManager.h           # Header para gestión MQTT
│   └── OTAManager.h            # Header para gestión OTA
├── lib/
│   ├── WiFiManager/
│   │   └── WiFiManager.cpp     # Implementación gestión WiFi
│   ├── MQTTManager/
│   │   └── MQTTManager.cpp     # Implementación gestión MQTT
│   └── OTAManager/
│       └── OTAManager.cpp      # Implementación gestión OTA
└── platformio.ini              # Configuración del proyecto
```

## Bibliotecas Creadas

### 1. Config.h

Archivo de configuración centralizado que contiene:

- Credenciales WiFi
- Configuración del servidor MQTT
- Configuración del servidor OTA
- Constantes del sistema
- Timeouts y delays

### 2. WiFiManager

**Responsabilidad**: Gestión completa de la conexión WiFi

- Inicialización de la conexión
- Verificación del estado de conexión
- Información del sistema (Chip ID, memoria libre)
- Manejo de timeouts

**Métodos principales**:

- `begin()`: Inicia la conexión WiFi
- `isConnected()`: Verifica si está conectado
- `getLocalIP()`: Obtiene la IP local

### 3. MQTTManager

**Responsabilidad**: Gestión completa de la comunicación MQTT

- Conexión al broker MQTT
- Manejo de suscripciones automáticas
- Reintento automático de conexión
- Sistema de callbacks para mensajes recibidos
- Publicación de mensajes

**Métodos principales**:

- `begin()`: Inicia la conexión MQTT
- `loop()`: Mantiene la conexión activa
- `setMessageCallback()`: Configura callback para mensajes
- `subscribe()`: Suscribe a un topic
- `publish()`: Publica mensajes

### 4. OTAManager

**Responsabilidad**: Gestión completa de actualizaciones OTA

- Descarga e instalación de firmware
- Manejo de callbacks de progreso
- Indicadores LED durante actualización
- Manejo de errores de actualización

**Métodos principales**:

- `performUpdate()`: Ejecuta actualización desde URL
- `setupCallbacks()`: Configura callbacks de progreso

## Ventajas de la Refactorización

### 1. **Separación de Responsabilidades**

- Cada biblioteca tiene una responsabilidad específica
- Fácil mantenimiento y debugging
- Código más legible y comprensible

### 2. **Reutilización**

- Las bibliotecas pueden reutilizarse en otros proyectos
- Configuración centralizada facilita cambios
- Modularidad permite usar solo lo necesario

### 3. **Testabilidad**

- Cada componente puede probarse independientemente
- Fácil creación de mocks para testing
- Aislamiento de errores

### 4. **Escalabilidad**

- Fácil agregar nuevas funcionalidades
- Modificaciones no afectan otros componentes
- Estructura preparada para crecimiento

### 5. **Mantenibilidad**

- Cambios en configuración centralizados
- Debugging más sencillo
- Código auto-documentado

## Configuración

Todas las configuraciones están centralizadas en `include/Config.h`:

```cpp
// Configuración WiFi
#define WIFI_SSID "SYSPA"
#define WIFI_PASSWORD "LosBarla1233"

// Configuración MQTT
#define MQTT_SERVER "192.168.0.62"
#define MQTT_PORT 1883
#define MQTT_CLIENT_ID "ESP8266Client"
#define MQTT_UPDATE_TOPIC "update"

// Configuración OTA
#define OTA_SERVER "192.168.0.62"
#define OTA_PORT 8080
#define FIRMWARE_VERSION "1.0.0"
```

## Uso Básico

El archivo `main.cpp` ahora es muy simple:

```cpp
void setup() {
  // Inicializar WiFi
  wifiManager.begin();

  // Configurar callback MQTT
  mqttManager.setMessageCallback(onMQTTMessage);

  // Inicializar MQTT
  mqttManager.begin();
}

void loop() {
  // Solo mantener MQTT activo
  mqttManager.loop();
}

void onMQTTMessage(String topic, String message) {
  if (topic == MQTT_UPDATE_TOPIC) {
    otaManager.performUpdate(message);
  }
}
```

## Extensibilidad

Para agregar nuevas funcionalidades:

1. **Nuevo sensor**: Crear `SensorManager` siguiendo el mismo patrón
2. **Nueva comunicación**: Crear biblioteca específica (LoRa, Bluetooth, etc.)
3. **Nuevos topics MQTT**: Extender el callback `onMQTTMessage()`
4. **Nuevas configuraciones**: Agregar a `Config.h`

## Compilación

El proyecto mantiene la misma configuración en `platformio.ini` y se compila normalmente:

```bash
pio build
pio upload
```

Las bibliotecas se incluyen automáticamente desde la carpeta `lib/`.
