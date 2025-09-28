# 🔄 Reset WiFi via MQTT - Guía de Uso

## 📡 **Sistema Implementado**

Ahora puedes **resetear las credenciales WiFi remotamente** usando comandos MQTT, sin necesidad de acceso físico al ESP8266.

## 🎯 **Topics MQTT Disponibles**

### 📥 **Topics de Entrada (Suscripciones)**

- `update` - Actualizaciones OTA (existente)
- `reset_wifi` - **NUEVO**: Reset de credenciales WiFi

### 📤 **Topics de Salida (Publicaciones)**

- `status` - **NUEVO**: Estado del dispositivo

## 🔧 **Comandos MQTT**

### **Reset de Credenciales WiFi**

```bash
# Topic: reset_wifi
# Payloads válidos: "reset", "clear", "1"

# Ejemplos usando mosquitto_pub:
mosquitto_pub -h 192.168.0.62 -t reset_wifi -m "reset"
mosquitto_pub -h 192.168.0.62 -t reset_wifi -m "clear"
mosquitto_pub -h 192.168.0.62 -t reset_wifi -m "1"
```

### **Monitorear Estado del Dispositivo**

```bash
# Suscribirse al topic de estado
mosquitto_sub -h 192.168.0.62 -t status

# Ejemplo de mensajes que verás:
# "ESP8266 conectado - IP: 192.168.1.100 - SSID: MiRedWiFi - Firmware: 1.0.0"
# "Reseteando credenciales WiFi..."
# "Credenciales borradas. Reiniciando..."
```

## 🔄 **Flujo del Reset WiFi**

```mermaid
sequenceDiagram
    participant Usuario
    participant MQTT_Broker
    participant ESP8266
    participant Portal_Web

    Usuario->>MQTT_Broker: Publica "reset" en topic "reset_wifi"
    MQTT_Broker->>ESP8266: Entrega mensaje
    ESP8266->>MQTT_Broker: Publica "Reseteando credenciales..."
    ESP8266->>ESP8266: Borra EEPROM
    ESP8266->>MQTT_Broker: Publica "Credenciales borradas. Reiniciando..."
    ESP8266->>ESP8266: ESP.restart()
    ESP8266->>Portal_Web: Inicia portal captivo
    ESP8266->>ESP8266: Crea AP "ESP8266-Config-XXXXXXX"
    Usuario->>Portal_Web: Conecta y configura nuevas credenciales
    ESP8266->>MQTT_Broker: Publica estado con nueva conexión
```

## 📋 **Paso a Paso para Usar**

### **1. Resetear Credenciales WiFi**

```bash
# Desde tu PC/servidor con mosquitto instalado:
mosquitto_pub -h 192.168.0.62 -t reset_wifi -m "reset"
```

### **2. Monitorear el Proceso**

```bash
# En otra terminal, monitorea el estado:
mosquitto_sub -h 192.168.0.62 -t status
```

### **3. Verás estos mensajes:**

```
Reseteando credenciales WiFi...
Credenciales borradas. Reiniciando...
```

### **4. Configurar Nueva Red**

1. El ESP8266 se reinicia y crea la red `ESP8266-Config-XXXXXXX`
2. Conéctate a esa red desde tu celular/PC
3. Se abre automáticamente el portal web
4. Configura las nuevas credenciales WiFi
5. El ESP se conecta y publica el nuevo estado

### **5. Confirmación Final**

```bash
# Verás un mensaje como:
ESP8266 conectado - IP: 192.168.1.150 - SSID: NuevaRedWiFi - Firmware: 1.0.0
```

## 🛠️ **Casos de Uso Prácticos**

### **🏠 Cambio de Router/Red WiFi**

```bash
# Cuando cambias de router o contraseña:
mosquitto_pub -h 192.168.0.62 -t reset_wifi -m "reset"
# Luego configurar nueva red via portal web
```

### **🔧 Mantenimiento Remoto**

```bash
# Para técnicos remotos:
mosquitto_pub -h IP_DEL_BROKER -t reset_wifi -m "clear"
# Cliente configura su propia red
```

### **🏢 Despliegue en Campo**

```bash
# Dispositivo llega sin configurar:
# El portal se activa automáticamente
# Cliente configura su red WiFi local
```

## 🔒 **Seguridad y Consideraciones**

### **✅ Ventajas**

- **Control remoto** sin acceso físico
- **Reinicio automático** del dispositivo
- **Portal web** fácil para reconfigurar
- **Confirmación via MQTT** del proceso

### **⚠️ Consideraciones**

- **Solo funciona si el ESP está conectado** a MQTT
- **Si se pierde WiFi**, el portal se activa automáticamente
- **El reset borra todas** las credenciales guardadas
- **Requiere reinstalar** credenciales via portal web

### **🛡️ Mejoras de Seguridad Futuras**

- Autenticación MQTT con usuario/contraseña
- Confirmación con PIN antes del reset
- Logs de quien ejecutó el comando
- Timeout para comandos críticos

## 📊 **Monitoreo Avanzado**

### **Suscribirse a Todos los Topics**

```bash
# Monitorear toda la actividad del dispositivo:
mosquitto_sub -h 192.168.0.62 -t "#" -v

# Ejemplo de salida:
# reset_wifi reset
# status Reseteando credenciales WiFi...
# status Credenciales borradas. Reiniciando...
# status ESP8266 conectado - IP: 192.168.1.100 - SSID: MiRedWiFi - Firmware: 1.0.0
```

### **Script de Monitoreo Automático**

```bash
#!/bin/bash
# Archivo: monitor_esp.sh

echo "🔍 Monitoreando ESP8266..."
mosquitto_sub -h 192.168.0.62 -t status -v | while read topic message
do
    timestamp=$(date '+%Y-%m-%d %H:%M:%S')
    echo "[$timestamp] $message"

    # Alertas específicas
    if [[ $message == *"Reiniciando"* ]]; then
        echo "⚠️  ALERTA: ESP se está reiniciando"
    fi

    if [[ $message == *"conectado"* ]]; then
        echo "✅ ESP reconectado exitosamente"
    fi
done
```

## 🎉 **Beneficios del Sistema**

### **🚀 Para el Usuario**

- **Reset remoto** sin acceso físico al dispositivo
- **Reconfiguración fácil** via portal web
- **Confirmación en tiempo real** del proceso
- **Recuperación automática** ante fallos

### **⚙️ Para el Desarrollador**

- **Debugging remoto** simplificado
- **Despliegue flexible** en campo
- **Mantenimiento sin visitas** técnicas
- **Sistema robusto** de recuperación

### **🏢 Para Producción**

- **Soporte técnico remoto** eficiente
- **Clientes pueden** reconfigurar independientemente
- **Reducción de costos** de soporte
- **Mayor satisfacción** del cliente
