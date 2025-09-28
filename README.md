# 🌐 ESP-BasicMQTT - Sistema IoT Completo

[![PlatformIO](https://img.shields.io/badge/Platform-PlatformIO-orange)](https://platformio.org/)
[![ESP8266](https://img.shields.io/badge/Hardware-ESP8266-blue)](https://www.espressif.com/en/products/socs/esp8266)
[![Arduino](https://img.shields.io/badge/Framework-Arduino-green)](https://www.arduino.cc/)
[![License](https://img.shields.io/badge/License-MIT-yellow)](#)

## 📋 Descripción

**ESP-BasicMQTT** es un sistema IoT completo basado en ESP8266 que proporciona conectividad WiFi robusta, comunicación MQTT bidireccional, actualizaciones OTA remotas y un sistema de monitoreo en tiempo real. El proyecto ha sido completamente refactorizado en bibliotecas modulares para facilitar el mantenimiento y la reutilización.

## ✨ Características Principales

### 🔧 **Arquitectura Modular**

- **WiFiManager**: Gestión inteligente de conexiones WiFi con portal captivo
- **MQTTManager**: Comunicación MQTT robusta con auto-reconexión
- **OTAManager**: Actualizaciones de firmware remotas
- **Config.h**: Configuración centralizada

### 📶 **WiFi Inteligente**

- ✅ **Portal captivo automático** cuando no puede conectarse
- ✅ **Credenciales persistentes** guardadas en EEPROM
- ✅ **Escaneo de redes** en tiempo real
- ✅ **Interfaz web responsive** para configuración
- ✅ **Reconexión automática** ante caídas de red

### 📡 **MQTT Avanzado**

- ✅ **Comunicación bidireccional** con callbacks
- ✅ **Auto-reconexión** inteligente
- ✅ **Múltiples topics** suscritos automáticamente
- ✅ **Sistema de status** en tiempo real
- ✅ **Reset remoto** de credenciales WiFi

### 🔄 **Actualizaciones OTA**

- ✅ **Firmware updates** remotos via MQTT
- ✅ **Progreso en tiempo real** con callbacks
- ✅ **Manejo de errores** robusto
- ✅ **Rollback automático** en caso de fallo

### 📊 **Monitoreo y Status**

- ✅ **Reporte de status** completo via MQTT
- ✅ **Información del sistema** (Chip ID, memoria, uptime)
- ✅ **Estado de conectividad** WiFi y MQTT
- ✅ **Debugging remoto** simplificado

## 🏗️ Arquitectura del Proyecto

```
ESP-BasicMQTT/
├── 📁 src/
│   ├── main.cpp              # Aplicación principal simplificada
│   ├── WiFiManager.cpp       # Implementación gestión WiFi
│   ├── MQTTManager.cpp       # Implementación gestión MQTT
│   └── OTAManager.cpp        # Implementación gestión OTA
├── 📁 include/
│   ├── Config.h              # ⚙️ Configuración centralizada
│   ├── WiFiManager.h         # Header gestión WiFi
│   ├── MQTTManager.h         # Header gestión MQTT
│   └── OTAManager.h          # Header gestión OTA
├── 📁 broker/                # 🐳 Docker MQTT broker
│   ├── docker-compose.yml
│   └── config/
├── 📁 http/                  # 📦 Archivos OTA
├── platformio.ini            # ⚙️ Configuración PlatformIO
└── README.md                 # 📖 Este archivo
```

## 🚀 Inicio Rápido

### 1. **Configuración**

Edita `include/Config.h` con tu configuración:

```cpp
// Configuración WiFi (fallback)
#define WIFI_SSID "TU_RED_WIFI"
#define WIFI_PASSWORD "TU_PASSWORD"

// Configuración MQTT
#define MQTT_SERVER "192.168.0.62"
#define MQTT_PORT 1883
#define MQTT_CLIENT_ID "ESP8266Client"

// Topics MQTT
#define MQTT_UPDATE_TOPIC "update"
#define MQTT_RESET_WIFI_TOPIC "reset_wifi"
#define MQTT_STATUS_TOPIC "status"

// Configuración OTA
#define OTA_SERVER "192.168.0.62"
#define OTA_PORT 8080
#define FIRMWARE_VERSION "1.0.0"
```

### 2. **Compilar y Subir**

```bash
# Clonar el repositorio
git clone https://github.com/tu-usuario/ESP-BasicMQTT.git
cd ESP-BasicMQTT

# Compilar
pio build

# Subir al ESP8266
pio upload

# Monitorear Serial
pio device monitor
```

### 3. **Primera Configuración**

1. **Si no tienes credenciales WiFi guardadas**, el ESP creará una red:

   - Red: `ESP8266-Config-XXXXXXX`
   - Conéctate desde tu celular/PC
   - Se abrirá automáticamente el portal web
   - Configura tu red WiFi

2. **Una vez conectado**, el sistema estará disponible via MQTT

## 📡 Uso del Sistema MQTT

### **Topics Disponibles**

| Topic        | Dirección  | Descripción                                        |
| ------------ | ---------- | -------------------------------------------------- |
| `update`     | 📥 Entrada | Actualización OTA con URL del firmware             |
| `reset_wifi` | 📥 Entrada | Reset credenciales WiFi (`reset`, `clear`, `1`)    |
| `status`     | 📥 Entrada | Solicitud de reporte de estado (cualquier mensaje) |
| `status`     | 📤 Salida  | Respuesta con información del sistema              |

### **Comandos Básicos**

```bash
# Obtener status del dispositivo
mosquitto_pub -h 192.168.0.62 -t status -m "check"
mosquitto_sub -h 192.168.0.62 -t status

# Reset credenciales WiFi remotamente
mosquitto_pub -h 192.168.0.62 -t reset_wifi -m "reset"

# Actualización OTA
mosquitto_pub -h 192.168.0.62 -t update -m "http://192.168.0.62:8080/firmware.bin"

# Monitorear toda la actividad
mosquitto_sub -h 192.168.0.62 -t "#" -v
```

### **Ejemplo de Reporte de Status**

```
=== ESP8266 STATUS ===
Chip ID: 12345678
Firmware: 1.0.0
Uptime: 3600 seconds
Status: CONNECTED ✅
SSID: MiRedWiFi
IP: 192.168.0.100
Client ID: ESP8266Client
=== END ===
```

## 🔧 Funcionalidades Avanzadas

### 📶 **Portal Captivo WiFi**

**Activación automática cuando:**

- No hay credenciales guardadas
- Las credenciales guardadas fallan
- Reset manual via MQTT

**Características:**

- 🌐 **Interfaz web responsive** con UTF-8
- 🔍 **Escaneo automático** de redes disponibles
- 💾 **Guardado automático** en EEPROM
- 📱 **Compatible** con cualquier dispositivo
- 🔄 **Auto-refresh** cada 30 segundos

### 🔄 **Reset WiFi Remoto**

```bash
# Enviar comando de reset
mosquitto_pub -h 192.168.0.62 -t reset_wifi -m "reset"

# El ESP responderá:
# 1. "Reseteando credenciales WiFi..."
# 2. "Credenciales borradas. Reiniciando..."
# 3. Se reinicia y activa el portal captivo
```

### 📊 **Sistema de Monitoreo**

**Información incluida en el status:**

- **Chip ID**: Identificador único del ESP8266
- **Firmware**: Versión actual del firmware
- **Uptime**: Tiempo de funcionamiento en segundos
- **Status**: Estado WiFi (CONNECTED ✅ / DISCONNECTED ❌)
- **SSID**: Red WiFi actual
- **IP**: Dirección IP asignada
- **Client ID**: Identificador MQTT

## 🐳 Servidor MQTT con Docker

El proyecto incluye un servidor MQTT listo para usar:

```bash
# Levantar broker MQTT
cd broker
docker-compose up -d

# Ver logs
docker-compose logs -f

# Parar broker
docker-compose down
```

## 🔄 Actualizaciones OTA

### **Preparar Firmware**

```bash
# Compilar y obtener binario
pio build
cp .pio/build/nodemcuv2/firmware.bin http/nuevo_firmware.bin

# Servir archivos HTTP (Python)
cd http
python -m http.server 8080
```

### **Actualizar Remotamente**

```bash
# Enviar comando OTA
mosquitto_pub -h 192.168.0.62 -t update -m "http://192.168.0.62:8080/nuevo_firmware.bin"

# El ESP descargará e instalará automáticamente
```

## 🛠️ Desarrollo y Debugging

### **Serial Monitor**

```bash
# Monitorear logs en tiempo real
pio device monitor --port COM4 --baud 115200
```

### **Logs Típicos**

```
🔧 ESP8266 MQTT OTA Client
📟 Firmware: 1.0.0 | Chip: 12345678 | Heap: 45236

📶 Cargando credenciales desde EEPROM...
✅ Conectado a WiFi: MiRedWiFi
🌐 IP: 192.168.0.100 | Señal: -45 dBm

🔌 Conectando a MQTT: 192.168.0.62:1883
✅ MQTT conectado - Client: ESP8266Client
📡 Suscrito a topics: update, reset_wifi, status
```

### **Estados del Sistema**

| Emoji | Estado        | Descripción             |
| ----- | ------------- | ----------------------- |
| ✅    | CONNECTED     | WiFi y MQTT funcionando |
| ⚠️    | PORTAL ACTIVE | Portal captivo activo   |
| ❌    | DISCONNECTED  | Sin conexión WiFi/MQTT  |
| 🔄    | RECONNECTING  | Intentando reconectar   |
| 📶    | SCANNING      | Escaneando redes WiFi   |

## 🎯 Casos de Uso

### 🏠 **Hogar Inteligente**

- Monitoreo remoto de dispositivos
- Control via MQTT desde Node-RED
- Actualizaciones sin acceso físico
- Reconfiguración de red WiFi fácil

### 🏢 **IoT Industrial**

- Despliegue en campo sin preconfiguración
- Mantenimiento remoto de firmware
- Monitoreo de estado en tiempo real
- Soporte técnico sin visitas

### 🔬 **Prototipado y Desarrollo**

- Desarrollo iterativo con OTA
- Debugging remoto via MQTT
- Configuración flexible de parámetros
- Testing en múltiples redes

## 🤝 Contribución

¡Las contribuciones son bienvenidas! Para contribuir:

1. Fork el proyecto
2. Crea una rama para tu feature (`git checkout -b feature/AmazingFeature`)
3. Commit tus cambios (`git commit -m 'Add: Amazing Feature'`)
4. Push a la rama (`git push origin feature/AmazingFeature`)
5. Abre un Pull Request

## 📝 Roadmap

### 🔮 **Próximas Funcionalidades**

- [ ] **Autenticación MQTT** con usuario/contraseña
- [ ] **Múltiples redes WiFi** guardadas con prioridad
- [ ] **Botón físico** para reset de credenciales
- [ ] **API REST** para configuración programática
- [ ] **Sensores modulares** con bibliotecas específicas
- [ ] **Dashboard web** integrado
- [ ] **Alertas push** via Telegram/WhatsApp
- [ ] **Logs históricos** con base de datos

### 🏗️ **Mejoras Técnicas**

- [ ] **WebSocket** para comunicación en tiempo real
- [ ] **JSON** para estructura de mensajes MQTT
- [ ] **Encriptación** de credenciales en EEPROM
- [ ] **Watchdog** timer para mayor robustez
- [ ] **Power management** para batería
- [ ] **Mesh networking** entre múltiples ESP

## 📄 Licencia

Este proyecto está licenciado bajo la Licencia MIT - ver el archivo [LICENSE](LICENSE) para detalles.

## 🙏 Reconocimientos

- **ESP8266 Community** por el excelente soporte
- **PlatformIO** por la plataforma de desarrollo
- **Arduino Framework** por la simplicidad
- **PubSubClient** por la biblioteca MQTT
- **Mosquitto** por el broker MQTT confiable

---

### 📞 Soporte

Si tienes preguntas o problemas:

1. **Revisa la documentación** en este README
2. **Busca en Issues** existentes
3. **Crea un nuevo Issue** con detalles específicos
4. **Únete a la discusión** en las Pull Requests

### ⭐ Si te gusta el proyecto

¡Dale una estrella en GitHub! ⭐ Ayuda a otros a encontrar este proyecto.

---

**Desarrollado con ❤️ para la comunidad IoT**
