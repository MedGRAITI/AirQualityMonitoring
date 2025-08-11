/*
Nom du fichier : Wifi_server.cpp
Auteur :  GRAITI Mohammed
Responsable : Laurent Oyhenart
Langage : C++/Arduino
Description : Implémentation du module Wi-Fi et serveur web pour la configuration réseau,
             le pilotage des mesures et l’accès aux données capteurs avec enregistrement CSV
*/

#include "wifi_server.h"
#include "page_html.h"
#include <SPIFFS.h>
#include <time.h>

Preferences preferences;
WebServer server(80);
bool measurementActive = false;
SensorManager* g_manager = nullptr;

static float g_scd30_co2 = 0.0, g_scd30_temp = 0.0, g_scd30_hum = 0.0;
static float g_scd40_co2 = 0.0, g_scd40_temp = 0.0, g_scd40_hum = 0.0;
static uint16_t g_sgp30_eco2 = 0, g_sgp30_tvoc = 0;
static int g_mhz16_co2 = 0;
static uint16_t g_pm1 = 0, g_pm2_5 = 0, g_pm10 = 0;


const char* wifiConfigPage = R"rawliteral(
<!DOCTYPE html>
<html lang="fr">
<head><meta charset="UTF-8"><title>Configuration WiFi</title><meta name="viewport" content="width=device-width, initial-scale=1.0">
<style>
  body { background: #10142a; color: white; font-family: 'Segoe UI', sans-serif; display: flex; align-items: center; justify-content: center; height: 100vh; }
  .container { background: #1a1f3c; padding: 30px; border-radius: 12px; max-width: 400px; width: 90%; }
  h2 { text-align: center; color: #00bfff; }
  label, input { display: block; width: 100%; margin-bottom: 12px; }
  input { padding: 10px; border-radius: 8px; border: none; font-size: 16px; }
  input[type="submit"] { background: #00bfff; color: white; cursor: pointer; transition: 0.3s; }
  input[type="submit"]:hover { background-color: #009acd; }
</style>
</head>
<body>
  <div class="container">
    <h2>🔧 Connexion WIFI</h2>
    <form action="/connectwifi">
      <label for="ssid">SSID</label>
      <input name="ssid" type="text" required>
      <label for="password">Mot de passe</label>
      <input name="password" type="password" required>
      <input type="submit" value="Se connecter">
    </form>
  </div>
</body>
</html>
)rawliteral";

String getCurrentTimestamp() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    return "1970-01-01 00:00:00";  // fallback
  }

  char buffer[20];
  strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
  return String(buffer);
}

void setupWiFiConfig() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP("M5_Config", "12345678");
  Serial.println("[WiFi] Mode AP : M5_Config");

  // Route vers page config uniquement
  server.on("/", []() {
    server.send(200, "text/html", wifiConfigPage);
  });

  server.on("/connectwifi", []() {
    String ssid = server.arg("ssid");
    String pass = server.arg("password");

    server.send(200, "text/plain", "Connexion... Redémarrage");
    delay(1000);

    preferences.begin("wifi", false);
    preferences.putString("ssid", ssid);
    preferences.putString("password", pass);
    preferences.end();

    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid.c_str(), pass.c_str());

    unsigned long t0 = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - t0 < 10000) {
      delay(500);
      Serial.print(".");
    }

    if (WiFi.status() == WL_CONNECTED) {
      Serial.println("\n Connecté au WiFi !");
      Serial.println(WiFi.localIP());
      delay(1500);
      ESP.restart();  
    } else {
      Serial.println("\n Échec de connexion, redémarrage en mode config.");
      delay(3000);
      ESP.restart();
    }
  });

  Serial.print("[WiFi] IP locale : ");
  Serial.println(WiFi.softAPIP());
  server.begin();  //  Démarre le serveur HTTP en mode AP

}


void setupServer(SensorManager& manager) {
    g_manager = &manager;
    configTime(0, 0, "pool.ntp.org");
    SPIFFS.begin(true);

    // Routes
    server.on("/", []() {
        server.send(200, "text/html", htmlPage);
    });

    server.on("/start", []() {
        measurementActive = true;
        server.send(200, "text/plain", "OK");
    });

    server.on("/stop", []() {
        measurementActive = false;
        server.send(200, "text/plain", "STOP");
    });

    server.on("/download", []() {
        File f = SPIFFS.open("/mesures.csv", "r");
        if (!f) {
            server.send(404, "text/plain", "Fichier non trouvé");
            return;
        }
        server.streamFile(f, "text/csv");
        f.close();
    });

    server.on("/reset", []() {
        File f = SPIFFS.open("/mesures.csv", FILE_WRITE);
        if (f) {
            f.println("Date_Heure;scd30_co2;scd30_temp;scd30_hum;scd40_co2;scd40_temp;scd40_hum;sgp30_eco2;sgp30_tvoc;mhz16_co2;pm1;pm2_5;pm10");
            f.close();
            server.send(200, "text/plain", "CSV reset done");
        } else {
            server.send(500, "text/plain", "Erreur création CSV");
        }
    });

server.on("/data", []() {
  String json = "{";
  json += "\"time\":" + String(millis() / 1000) + ",";
  json += "\"scd30_co2\":" + String(g_scd30_co2, 1) + ",";
  json += "\"scd30_temp\":" + String(g_scd30_temp, 1) + ",";
  json += "\"scd30_hum\":" + String(g_scd30_hum, 1) + ",";
  json += "\"scd40_co2\":" + String(g_scd40_co2, 1) + ",";
  json += "\"scd40_temp\":" + String(g_scd40_temp, 1) + ",";
  json += "\"scd40_hum\":" + String(g_scd40_hum, 1) + ",";
  json += "\"sgp30_eco2\":" + String(g_sgp30_eco2) + ",";
  json += "\"sgp30_tvoc\":" + String(g_sgp30_tvoc) + ",";
  json += "\"mhz16_co2\":" + String(g_mhz16_co2) + ",";
  json += "\"pm1\":" + String(g_pm1) + ",";
  json += "\"pm2_5\":" + String(g_pm2_5) + ",";
  json += "\"pm10\":" + String(g_pm10);
  json += "}";
  server.send(200, "application/json", json);
});
}

void autoConnectWiFi() {
  preferences.begin("wifi", true);
  String ssid = preferences.getString("ssid", "");
  String password = preferences.getString("password", "");
  preferences.end();

  if (ssid.isEmpty()) {
    Serial.println("[WiFi] Aucun identifiant enregistré → config");
    setupWiFiConfig();  // attend /connectwifi
    return;
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid.c_str(), password.c_str());
  Serial.printf("[WiFi] Connexion à %s...\n", ssid.c_str());

  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 10000) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ Connexion réussie !");
    Serial.print("IP : ");
    Serial.println(WiFi.localIP());

    // Démarrer serveur ici si connecté
    server.begin();
    Serial.println("[WiFi] Serveur Web lancé en mode STATION");

  } else {
    Serial.println("\n❌ Connexion échouée → config");
    setupWiFiConfig();  // bascule en mode AP + server.begin() déjà dedans
  }
}

void handleClient() {
  server.handleClient();
}

bool isMeasurementActive() {
  return measurementActive;
}

void updateSensorValues(float scd30_co2, float scd30_temp, float scd30_hum,
                        float scd40_co2, float scd40_temp, float scd40_hum,
                        uint16_t sgp30_eco2, uint16_t sgp30_tvoc,
                        int mhz16_co2,
                        uint16_t pm1, uint16_t pm2_5, uint16_t pm10) {
  g_scd30_co2 = scd30_co2;
  g_scd30_temp = scd30_temp;
  g_scd30_hum = scd30_hum;

  g_scd40_co2 = scd40_co2;
  g_scd40_temp = scd40_temp;
  g_scd40_hum = scd40_hum;

  g_sgp30_eco2 = sgp30_eco2;
  g_sgp30_tvoc = sgp30_tvoc;

  g_mhz16_co2 = mhz16_co2;

  g_pm1 = pm1;
  g_pm2_5 = pm2_5;
  g_pm10 = pm10;
  if (measurementActive) {
    File f = SPIFFS.open("/mesures.csv", FILE_APPEND);
    if (f) {
      String timestamp = getCurrentTimestamp();
      f.printf("%s;%.1f;%.1f;%.1f;%.1f;%.1f;%.1f;%u;%u;%d;%u;%u;%u\n",
              timestamp.c_str(),
              g_scd30_co2, g_scd30_temp, g_scd30_hum,
              g_scd40_co2, g_scd40_temp, g_scd40_hum,
              g_sgp30_eco2, g_sgp30_tvoc,
              g_mhz16_co2,
              g_pm1, g_pm2_5, g_pm10);
      f.close();
    } else {
      Serial.println("[CSV] Erreur ouverture du fichier !");
    }
  }
}


void attachSensorManager(SensorManager* manager) {
    g_manager = manager;
}
