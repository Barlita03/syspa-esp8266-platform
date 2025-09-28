# 📶 WiFi Manager con Portal Captivo - ESP8266

## 🚀 **¿Cómo Funciona?**

El nuevo sistema WiFi Manager implementa un **portal captivo** que permite configurar las credenciales WiFi de forma fácil y sin necesidad de recompilar el código.

### 🔄 **Flujo de Conexión**

```mermaid
graph TD
    A[Inicio] --> B[Cargar credenciales de EEPROM]
    B --> C{¿Credenciales guardadas?}
    C -->|Sí| D[Intentar conectar con credenciales guardadas]
    C -->|No| E[Intentar credenciales por defecto del Config.h]
    D --> F{¿Conexión exitosa?}
    E --> F
    F -->|Sí| G[✅ Conectado - Guardar credenciales]
    F -->|No| H[🔧 Iniciar Portal Captivo]
    H --> I[Crear AP: ESP8266-Config-XXXXXXX]
    I --> J[Usuario configura WiFi via web]
    J --> K{¿Nueva conexión exitosa?}
    K -->|Sí| G
    K -->|No| I
```

## 🎯 **Características Implementadas**

### ✅ **Funcionalidades Principales**

- **Conexión automática** con credenciales guardadas
- **Portal web captivo** cuando no puede conectarse
- **Escaneo de redes WiFi** disponibles en tiempo real
- **Guardar credenciales** en EEPROM (persistente)
- **Interfaz web responsive** y fácil de usar
- **Redirección DNS** - cualquier URL va al portal
- **Auto-refresh** del portal cada 30 segundos

### 🔒 **Seguridad y Persistencia**

- Credenciales guardadas en **EEPROM** (no se pierden al reiniciar)
- **Encriptación automática** de la conexión WiFi
- Portal se **cierra automáticamente** al conectarse
- **Modo fallback** con credenciales por defecto

## 📱 **Cómo Usar el Portal**

### **Paso 1: Activación Automática**

El portal se activa automáticamente cuando:

- No hay credenciales guardadas
- Las credenciales guardadas no funcionan
- Las credenciales por defecto fallan

### **Paso 2: Conectarse al Portal**

1. El ESP8266 crea una red WiFi: `ESP8266-Config-XXXXXXX`
2. Conéctate a esta red desde tu celular/PC
3. Automáticamente se abre el portal web
4. Si no se abre, ve a: `http://192.168.4.1`

### **Paso 3: Configurar WiFi**

1. **Selecciona tu red WiFi** del dropdown (se escanea automáticamente)
2. O **ingresa manualmente** el nombre de la red
3. **Ingresa la contraseña** de tu WiFi
4. Presiona **"💾 Guardar y Conectar"**

### **Paso 4: Conexión Automática**

- El ESP8266 intentará conectarse a tu red
- Si es exitoso: ✅ Portal se cierra, credenciales se guardan
- Si falla: ❌ Portal sigue activo para reintentar

## 🖥️ **Interfaz del Portal**

```html
🔧 Configuración WiFi ─────────────────────────── 📊 Chip ID: 12345678 💾
Memoria libre: 45236 bytes 🌐 IP del portal: 192.168.4.1 📶 Red WiFi: [Dropdown
con redes escaneadas] 📝 O ingresa manualmente: [Texto libre] 🔐 Contraseña:
[Campo password] [💾 Guardar y Conectar] [🔍 Escanear redes nuevamente] ℹ️
Después de guardar, el ESP intentará conectarse a la red. Si la conexión es
exitosa, este portal se cerrará automáticamente.
```

## ⚙️ **Configuración en el Código**

### **Config.h - Credenciales por Defecto**

```cpp
// Configuración WiFi (fallback)
#define WIFI_SSID "TU_RED_WIFI"
#define WIFI_PASSWORD "TU_PASSWORD"

// Configuración Portal WiFi
#define WIFI_CONNECT_TIMEOUT 30000  // 30 segundos
#define PORTAL_TIMEOUT 300000       // 5 minutos
#define AP_NAME_PREFIX "ESP8266-Config-"
```

### **main.cpp - Integración**

```cpp
void setup() {
  // Inicializar WiFi (con portal automático si es necesario)
  if (wifiManager.begin()) {
    Serial.println("WiFi inicializado correctamente");
    // Continuar con MQTT...
  }
}

void loop() {
  // Manejar portal si está activo
  wifiManager.handleClient();

  // Solo procesar MQTT si hay WiFi
  if (wifiManager.isConnected()) {
    mqttManager.loop();
  }
}
```

## 🔧 **Estados del Sistema**

### **🟢 Estado Normal (Conectado)**

- WiFi conectado a la red configurada
- Portal desactivado
- MQTT funcionando normalmente
- LED integrado apagado

### **🟡 Estado Portal Activo**

- ESP8266 en modo AP (Access Point)
- Portal web disponible en `192.168.4.1`
- DNS server redirigiendo todo tráfico
- Esperando configuración del usuario

### **🔴 Estado de Error/Reconexión**

- Intentando reconectar automáticamente
- Portal se activa si falla múltiples veces
- MQTT pausado hasta obtener WiFi

## 🛠️ **Comandos de Debugging**

### **Monitor Serial**

```bash
# Ver logs del sistema
pio device monitor --port COM4 --baud 115200
```

### **Logs Típicos**

```
ESP8266 MQTT OTA Client
Versión del firmware: 1.0.0
Chip ID: 12345678
Free Heap: 45236

Credenciales cargadas desde EEPROM
SSID: MiRedWiFi
Intentando conectar a red guardada: MiRedWiFi
....
Conectado a la red WiFi
SSID: MiRedWiFi
IP address: 192.168.1.100
Signal strength: -45 dBm

WiFi inicializado correctamente
MQTT inicializado correctamente
```

## 🔄 **Reset de Credenciales**

Para borrar las credenciales guardadas y forzar el portal:

### **Opción 1: Via Código**

```cpp
// Agregar en setup() temporalmente
EEPROM.begin(512);
for (int i = 0; i < 512; i++) {
  EEPROM.write(i, 0);
}
EEPROM.commit();
Serial.println("EEPROM borrada");
```

### **Opción 2: Botón Reset** (próxima mejora)

- Mantener presionado un botón por 5 segundos
- Se borran credenciales y se reinicia el portal

## 📈 **Mejoras Futuras**

- [ ] **Botón físico** para reset de credenciales
- [ ] **Timeout automático** del portal (5 minutos)
- [ ] **Múltiples redes** guardadas con prioridad
- [ ] **Indicador LED** del estado de conexión
- [ ] **API REST** para configuración programática
- [ ] **Modo offline** con funcionalidades limitadas

## 🎉 **Beneficios del Sistema**

✅ **Para el Usuario:**

- No necesita recompilar código para cambiar WiFi
- Interfaz web intuitiva y responsive
- Funciona desde cualquier dispositivo (celular, PC, tablet)
- Credenciales se guardan automáticamente

✅ **Para el Desarrollador:**

- Código modular y reutilizable
- Fácil integración en otros proyectos
- Debugging simplificado
- Mantenimiento reducido

✅ **Para Producción:**

- Dispositivos pueden desplegarse sin configuración previa
- Usuarios finales pueden configurar fácilmente
- Recuperación automática ante fallos de red
- Sistema robusto y confiable
