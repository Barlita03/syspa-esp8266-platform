# Sistema de Actualización OTA por HTTP

Este proyecto implementa un sistema de actualización Over-The-Air (OTA) para ESP8266 que se activa mediante mensajes MQTT.

## Funcionalidades

- ✅ Conexión WiFi y MQTT
- ✅ Escucha del topic "update" para recibir comandos de actualización
- ✅ Descarga y flasheo automático de firmware desde servidor HTTP
- ✅ Indicadores de progreso y manejo de errores
- ✅ Información detallada del sistema al iniciar

## Configuración Necesaria

### 1. Servidor HTTP

Necesitas configurar un servidor HTTP que sirva los archivos `.bin`. Las opciones son:

**Opción A: Servidor simple con Python**

```bash
cd http/
python -m http.server 8080
```

**Opción B: Servidor web (Apache, Nginx, etc.)**
Coloca tus archivos `.bin` en el directorio web y asegúrate de que sean accesibles.

### 2. Estructura de archivos esperada

```
http://tu-servidor:puerto/firmware.bin  // Archivo principal del firmware
```

### 3. Configuración en el código

Modifica estas constantes en `main.cpp`:

```cpp
const char* ota_server = "192.168.0.62";    // IP de tu servidor HTTP
const int ota_port = 8080;                   // Puerto del servidor HTTP
const char* firmware_version = "1.0.0";     // Versión actual
```

## Uso

### 1. Compilar y subir el firmware inicial

```bash
pio run --target upload
```

### 2. Generar el archivo .bin para actualizaciones

```bash
pio run
```

El archivo `.bin` se generará en `.pio/build/nodemcuv2/firmware.bin`

### 3. Copiar el firmware al servidor HTTP

Copia el archivo `firmware.bin` a tu carpeta `http/` o directorio del servidor web.

### 4. Activar la actualización OTA

Envía un mensaje al topic MQTT "update":

**Mensajes que activan la actualización:**

- Mensaje vacío
- "OTA"
- "update"
- Cualquier mensaje que contenga "OTA" o "update"

**Ejemplos con mosquitto_pub:**

```bash
# Mensaje vacío
mosquitto_pub -h 192.168.0.62 -t update -m ""

# Mensaje específico
mosquitto_pub -h 192.168.0.62 -t update -m "OTA"

# Mensaje con texto
mosquitto_pub -h 192.168.0.62 -t update -m "Iniciar update"
```

## Proceso de Actualización

1. **Recepción del comando**: El ESP recibe el mensaje en el topic "update"
2. **Validación**: Verifica que el mensaje es válido para OTA
3. **Descarga**: Se conecta al servidor HTTP y descarga `firmware.bin`
4. **Flasheo**: Escribe el nuevo firmware en la memoria
5. **Reinicio**: Se reinicia automáticamente con el nuevo código

## Monitoreo

### Mensajes del Serial Monitor

```
ESP8266 MQTT OTA Client
Versión del firmware: 1.0.0
Chip ID: 12345678
Free Heap: 45000
Conectando a WiFi...........
Conectado a la red WiFi
IP address: 192.168.0.100
Conectando a MQTT...Conectado!

Mensaje recibido en topic [update]: OTA
Comando de actualización recibido!
Iniciando actualización OTA...
URL del firmware: http://192.168.0.62:8080/firmware.bin
Iniciando actualización...
Progreso: 25%
Progreso: 50%
Progreso: 75%
Progreso: 100%
Actualización completada. Reiniciando...
```

### Estados de la actualización

- **HTTP_UPDATE_OK**: Actualización exitosa
- **HTTP_UPDATE_NO_UPDATES**: No hay actualizaciones disponibles
- **HTTP_UPDATE_FAILED**: Error en la actualización

## Troubleshooting

### Error "HTTP_UPDATE_FAILED"

- Verifica que el servidor HTTP esté funcionando
- Confirma que el archivo `firmware.bin` existe y es accesible
- Revisa la URL en el código (IP, puerto, nombre del archivo)

### No responde al comando MQTT

- Verifica la conexión MQTT
- Confirma que está suscrito al topic "update"
- Revisa que el mensaje enviado sea válido

### Memoria insuficiente

- El ESP8266 necesita suficiente memoria libre para la actualización
- Si hay problemas, simplifica el código o usa un ESP con más memoria

## Seguridad

⚠️ **Importante**: Este código es para entornos de desarrollo/testing. Para producción considera:

- Autenticación MQTT (usuario/contraseña)
- Verificación de checksums del firmware
- HTTPS en lugar de HTTP
- Validación de versiones
- Rollback automático en caso de fallo

## Versiones del Firmware

Para llevar control de versiones, modifica la constante `firmware_version` en cada actualización:

```cpp
const char* firmware_version = "1.0.1";  // Incrementa la versión
```
