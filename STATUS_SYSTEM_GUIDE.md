# 📊 Sistema de Status - Guía de Uso

## 🎯 Descripción

El sistema de status permite obtener información completa del estado del ESP8266 remotamente a través de MQTT.

## 🚀 Funcionalidades

### Topic de Status

- **Topic:** `status`
- **Función:** Cualquier mensaje enviado al topic "status" genera un reporte simplificado
- **Respuesta:** Se publica en el mismo topic "status"
- **Trigger:** Cualquier mensaje enviado al topic
- **Formato:** Compacto con solo información esencial

### Información Incluida (Simplificada)

#### 🔧 Información Esencial

- **Chip ID:** Identificador único del ESP8266
- **Firmware:** Versión actual del firmware (definida en Config.h)
- **Uptime:** Tiempo de funcionamiento desde el último reinicio (en segundos)
- **Status:** Estado de conexión WiFi (CONNECTED ✅ / DISCONNECTED ❌)
- **SSID:** Nombre de la red WiFi conectada (o N/A si desconectado)
- **IP:** Dirección IP asignada (o N/A si desconectado)
- **Client ID:** Identificador del cliente MQTT

## 📝 Cómo Usar

### 1. Desde Terminal MQTT

```bash
# Cualquier mensaje al topic "status" genera un reporte
mosquitto_pub -h 192.168.0.62 -t status -m "check"
mosquitto_pub -h 192.168.0.62 -t status -m "info"
mosquitto_pub -h 192.168.0.62 -t status -m "1"
```

### 2. Desde Node-RED

```javascript
// Enviar mensaje al topic status
msg.topic = "status";
msg.payload = "report";
return msg;
```

### 3. Escuchar Respuesta

```bash
# Suscribirse para recibir el reporte completo
mosquitto_sub -h 192.168.0.62 -t status

# O suscribirse a todos los topics relacionados (incluye chunks si es necesario)
mosquitto_sub -h 192.168.0.62 -t "status/#"
```

## 📊 Ejemplo de Respuesta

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

### 📋 Ejemplo cuando está desconectado

```
=== ESP8266 STATUS ===
Chip ID: 12345678
Firmware: 1.0.0
Uptime: 1200 seconds
Status: DISCONNECTED ❌
SSID: N/A
IP: N/A
Client ID: ESP8266Client
=== END ===
```

## 🛠️ Debugging

### Serial Monitor

El reporte completo también se imprime en el Serial Monitor para debugging local:

```
📨 MQTT Message received - Topic: status | Message: check
📊 Status request received, generating report...
📋 STATUS REPORT:
[Reporte completo aquí]
```

### Estados Posibles

- **WiFi:** CONNECTED ✅ / DISCONNECTED ❌ / PORTAL ACTIVE ⚠️
- **MQTT:** CONNECTED ✅ / INITIALIZED but DISCONNECTED ⚠️ / NOT INITIALIZED ❌
- **Services:** ACTIVE ✅ / INACTIVE ❌ / NOT READY ⚠️

## 🎯 Casos de Uso

1. **Monitoreo Remoto:** Verificar el estado del dispositivo sin acceso físico
2. **Debugging:** Diagnosticar problemas de conexión o memoria
3. **Mantenimiento:** Revisar salud del sistema periódicamente
4. **Automatización:** Integrar con sistemas de monitoreo más grandes
5. **Desarrollo:** Verificar configuraciones durante pruebas

## 📋 Notas Importantes

- El reporte simplificado se genera en tiempo real cada vez que se solicita
- Funciona desde cualquier cliente MQTT que pueda publicar al topic
- El mensaje de trigger puede ser cualquier contenido
- La respuesta se publica en el mismo topic "status"
- Formato compacto y fácil de leer (~200 caracteres)
- Incluye emojis para fácil identificación visual del estado
- Información esencial sin saturar el canal MQTT
