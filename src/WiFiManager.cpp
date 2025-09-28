#include "WiFiManager.h"

WiFiManager::WiFiManager() : server(80), portalActive(false) {
    EEPROM.begin(512);
}

bool WiFiManager::begin() {
    Serial.println("ESP8266 MQTT OTA Client");
    Serial.print("Versión del firmware: ");
    Serial.println(FIRMWARE_VERSION);
    Serial.print("Chip ID: ");
    Serial.println(ESP.getChipId());
    Serial.print("Free Heap: ");
    Serial.println(ESP.getFreeHeap());
    
    // Intentar conectar con credenciales guardadas en EEPROM
    if (loadCredentials() && savedSSID.length() > 0) {
        Serial.print("📡 Conectando con credenciales guardadas: ");
        Serial.println(savedSSID);
        
        if (connectToSavedWiFi()) {
            Serial.println("✅ Conexión exitosa con credenciales guardadas!");
            printConnectionInfo();
            return true;
        } else {
            Serial.println("❌ Falló conexión con credenciales guardadas");
        }
    } else {
        Serial.println("📝 No hay credenciales guardadas en EEPROM");
    }
    
    // Si hay credenciales por defecto en Config.h, intentar usarlas
    if (strlen(WIFI_SSID) > 0 && strlen(WIFI_PASSWORD) > 0) {
        Serial.println("🔄 Intentando conectar con credenciales por defecto...");
        WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
        waitForConnection();
        
        if (isConnected()) {
            Serial.println("✅ Conexión exitosa con credenciales por defecto!");
            // Guardar credenciales por defecto si funcionan
            saveCredentials(WIFI_SSID, WIFI_PASSWORD);
            printConnectionInfo();
            return true;
        } else {
            Serial.println("❌ Falló conexión con credenciales por defecto");
        }
    } else {
        Serial.println("⚠️  No hay credenciales por defecto configuradas");
    }
    
    // Si todo falla, iniciar portal de configuración
    Serial.println("🔧 Iniciando portal de configuración WiFi...");
    startConfigPortal();
    return false;
}

bool WiFiManager::isConnected() {
    return WiFi.status() == WL_CONNECTED;
}

void WiFiManager::handleClient() {
    if (portalActive) {
        dnsServer.processNextRequest();
        server.handleClient();
    }
}

void WiFiManager::waitForConnection() {
    unsigned long startTime = millis();
    
    while (WiFi.status() != WL_CONNECTED && 
           (millis() - startTime) < WIFI_CONNECT_TIMEOUT) {
        delay(500);
        Serial.print(".");
    }
    
    Serial.println();
}

bool WiFiManager::connectToSavedWiFi() {
    if (savedSSID.length() > 0) {
        Serial.print("🔗 Intentando conectar a red guardada: ");
        Serial.println(savedSSID);
        
        WiFi.begin(savedSSID.c_str(), savedPassword.c_str());
        
        Serial.print("⏳ Esperando conexión");
        waitForConnection();
        
        if (isConnected()) {
            Serial.println(" ✅");
            return true;
        } else {
            Serial.println(" ❌");
            Serial.println("🔍 Estado WiFi: " + String(WiFi.status()));
            return false;
        }
    }
    
    Serial.println("❌ No hay SSID guardado para conectar");
    return false;
}

void WiFiManager::startConfigPortal() {
    // Crear Access Point
    String apName = "ESP8266-Config-" + String(ESP.getChipId());
    
    WiFi.mode(WIFI_AP_STA);
    WiFi.softAP(apName.c_str());
    
    Serial.println("Portal de configuración iniciado");
    Serial.print("Conéctate a la red WiFi: ");
    Serial.println(apName);
    Serial.print("Y ve a: http://");
    Serial.println(WiFi.softAPIP());
    
    // Configurar DNS para redireccionar todo al portal
    dnsServer.start(53, "*", WiFi.softAPIP());
    
    // Configurar rutas del servidor web
    server.on("/", [this]() { handleRoot(); });
    server.on("/save", [this]() { handleWifiSave(); });
    server.onNotFound([this]() { handleNotFound(); });
    
    server.begin();
    portalActive = true;
}

void WiFiManager::handleRoot() {
    server.send(200, "text/html; charset=utf-8", getConfigPage());
}

void WiFiManager::handleWifiSave() {
    String ssid = server.arg("ssid");
    String password = server.arg("password");
    
    if (ssid.length() > 0) {
        Serial.println("📡 New credentials received:");
        Serial.println("SSID: " + ssid);
        Serial.println("Password: " + String(password.length()) + " characters");
        
        // Intentar conectar con las nuevas credenciales
        WiFi.begin(ssid.c_str(), password.c_str());
        
        String response = "<!DOCTYPE html><html lang=\"en\"><head><meta charset=\"UTF-8\"><title>Connecting...</title></head>";
        response += "<body style='font-family: Arial, sans-serif; text-align: center; padding: 50px;'>";
        response += "<h2>🔄 Configuring WiFi...</h2>";
        response += "<p>Attempting to connect to: <strong>" + ssid + "</strong></p>";
        response += "<p>Please wait...</p>";
        response += "<div style='margin: 20px; padding: 10px; background: #e7f3ff; border-radius: 5px;'>";
        response += "This page will refresh automatically in 10 seconds";
        response += "</div>";
        response += "<script>setTimeout(function(){window.location.href='/';}, 10000);</script>";
        response += "</body></html>";
        
        server.send(200, "text/html; charset=utf-8", response);
        
        // Esperar un poco antes de probar la conexión
        delay(2000);
        
        // Verificar conexión
        unsigned long startTime = millis();
        while (WiFi.status() != WL_CONNECTED && (millis() - startTime) < 15000) {
            delay(500);
            Serial.print(".");
        }
        
        if (isConnected()) {
            Serial.println("\n🎉 ¡Conexión WiFi exitosa via portal!");
            saveCredentials(ssid, password);
            
            // Detener portal y servidor
            portalActive = false;
            server.stop();
            dnsServer.stop();
            WiFi.softAPdisconnect(true);
            WiFi.mode(WIFI_STA);
            
            printConnectionInfo();
            Serial.println("🔄 Portal cerrado - WiFi configurado correctamente");
            Serial.println("⏳ El sistema detectará la nueva conexión automáticamente...");
        } else {
            Serial.println("\n❌ Fallo al conectar. Portal sigue activo.");
        }
    } else {
        String errorResponse = "<!DOCTYPE html><html lang=\"en\"><head><meta charset=\"UTF-8\"><title>Error</title></head>";
        errorResponse += "<body style='font-family: Arial, sans-serif; text-align: center; padding: 50px;'>";
        errorResponse += "<h2>❌ Error: SSID Required</h2>";
        errorResponse += "<p>Please select a WiFi network before submitting.</p>";
        errorResponse += "<a href='/' style='display: inline-block; padding: 10px 20px; background: #007cba; color: white; text-decoration: none; border-radius: 5px;'>Go Back</a>";
        errorResponse += "</body></html>";
        server.send(400, "text/html; charset=utf-8", errorResponse);
    }
}

void WiFiManager::handleNotFound() {
    // Redireccionar todo al portal (captive portal behavior)
    handleRoot();
}

bool WiFiManager::loadCredentials() {
    String ssid = "";
    String password = "";
    
    // Leer SSID
    int ssidLength = EEPROM.read(0);
    Serial.print("🔍 SSID length en EEPROM: ");
    Serial.println(ssidLength);
    
    if (ssidLength > 0 && ssidLength < 32) {
        for (int i = 0; i < ssidLength; i++) {
            ssid += char(EEPROM.read(1 + i));
        }
    }
    
    // Leer Password
    int passwordLength = EEPROM.read(33);
    Serial.print("🔍 Password length en EEPROM: ");
    Serial.println(passwordLength);
    
    if (passwordLength > 0 && passwordLength < 64) {
        for (int i = 0; i < passwordLength; i++) {
            password += char(EEPROM.read(34 + i));
        }
    }
    
    if (ssid.length() > 0) {
        savedSSID = ssid;
        savedPassword = password;
        Serial.println("✅ Credenciales cargadas desde EEPROM:");
        Serial.print("   SSID: ");
        Serial.println(savedSSID);
        Serial.print("   Password: ");
        Serial.println(String(password.length()) + " caracteres");
        return true;
    } else {
        Serial.println("❌ No hay credenciales válidas en EEPROM");
        return false;
    }
}

void WiFiManager::saveCredentials(String ssid, String password) {
    // Guardar SSID
    EEPROM.write(0, ssid.length());
    for (int i = 0; i < ssid.length(); i++) {
        EEPROM.write(1 + i, ssid[i]);
    }
    
    // Guardar Password
    EEPROM.write(33, password.length());
    for (int i = 0; i < password.length(); i++) {
        EEPROM.write(34 + i, password[i]);
    }
    
    EEPROM.commit();
    
    savedSSID = ssid;
    savedPassword = password;
    
    Serial.println("Credenciales guardadas en EEPROM");
}

String WiFiManager::scanNetworks() {
    String networks = "";
    int n = WiFi.scanNetworks();
    
    if (n == 0) {
        networks = "<option value=''>No networks found</option>";
    } else {
        for (int i = 0; i < n; ++i) {
            networks += "<option value='" + WiFi.SSID(i) + "'>" + WiFi.SSID(i) + " (" + String(WiFi.RSSI(i)) + " dBm)</option>";
        }
    }
    
    return networks;
}

String WiFiManager::getConfigPage() {
    String page = R"(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <title>ESP8266 WiFi Setup</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
        body { font-family: Arial, sans-serif; margin: 20px; background: #f0f0f0; }
        .container { max-width: 400px; margin: 0 auto; background: white; padding: 20px; border-radius: 10px; box-shadow: 0 2px 10px rgba(0,0,0,0.1); }
        h1 { color: #333; text-align: center; margin-bottom: 20px; }
        label { display: block; margin-bottom: 5px; font-weight: bold; color: #555; }
        select, input, button { width: 100%; padding: 12px; margin-bottom: 15px; border: 1px solid #ddd; border-radius: 5px; box-sizing: border-box; }
        select { background: white; }
        button { background: #007cba; color: white; cursor: pointer; font-weight: bold; }
        button:hover { background: #005a87; }
        .info { background: #e7f3ff; padding: 15px; border-radius: 5px; margin-bottom: 20px; font-size: 14px; }
        .scan-btn { background: #28a745; margin-top: 10px; }
        .scan-btn:hover { background: #218838; }
        .help { background: #f8f9fa; padding: 10px; border-radius: 5px; margin-top: 15px; font-size: 12px; color: #666; }
    </style>
</head>
<body>
    <div class="container">
        <h1>WiFi Configuration</h1>
        
        <div class="info">
            <strong>Chip ID:</strong> )";
    page += String(ESP.getChipId());
    page += R"( bytes<br>
            <strong>Portal IP:</strong> )";
    page += WiFi.softAPIP().toString();
    page += R"(
        </div>
        
        <form action="/save" method="post">
            <label for="ssid">Select WiFi Network:</label>
            <select name="ssid" id="ssid" required>
                <option value="">-- Choose a network --</option>)";
    
    page += scanNetworks();
    
    page += R"(
            </select>
            
            <label for="password">WiFi Password:</label>
            <input type="password" name="password" id="password" placeholder="Enter WiFi password" autocomplete="current-password">
            
            <button type="submit">💾 Save & Connect</button>
        </form>
        
        <button class="scan-btn" onclick="location.reload();">🔍 Scan Networks Again</button>
        
        <div class="help">
            <strong>Instructions:</strong><br>
            1. Select your WiFi network from the list above<br>
            2. Enter the network password<br>
            3. Click "Save & Connect"<br>
            4. The portal will close automatically if connection succeeds
        </div>
    </div>
    
    <script>
        // Auto-refresh every 30 seconds
        setTimeout(function(){ location.reload(); }, 30000);
        
        // Form validation
        document.querySelector('form').addEventListener('submit', function(e) {
            const ssid = document.getElementById('ssid').value;
            if (!ssid) {
                alert('Please select a WiFi network first!');
                e.preventDefault();
            }
        });
    </script>
</body>
</html>
    )";
    
    return page;
}

void WiFiManager::printConnectionInfo() {
    Serial.println("Conectado a la red WiFi");
    Serial.print("SSID: ");
    Serial.println(WiFi.SSID());
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    Serial.print("Signal strength: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
}

String WiFiManager::getLocalIP() {
    return WiFi.localIP().toString();
}

void WiFiManager::clearStoredCredentials() {
    Serial.println("🗑️ Limpiando credenciales guardadas en EEPROM...");
    
    // Limpiar toda la EEPROM usada para credenciales (primeros 100 bytes)
    for (int i = 0; i < 100; i++) {
        EEPROM.write(i, 0);
    }
    EEPROM.commit();
    
    // Limpiar variables en memoria
    savedSSID = "";
    savedPassword = "";
    
    Serial.println("✅ Credenciales borradas exitosamente!");
    Serial.println("🔄 Reinicia el ESP para activar el portal captivo.");
}

bool WiFiManager::isPortalActive() {
    return portalActive;
}