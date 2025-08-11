/*
Nom du fichier : main.cpp
Auteur :  GRAITI Mohammed
Responsable : Laurent Oyhenart
Langage : C++/Arduino
Description : Programme principal du M5Stack Core2 gérant l’initialisation des capteurs, 
              la connexion Wi-Fi, le serveur web et l’acquisition périodique des mesures.
*/

#include <M5Core2.h>
#include "SensorManager.hpp"
#include "wifi_server.h"

// Capteurs
#include "SensorSCD30.hpp"
#include "SensorSCD40.hpp"
#include "SensorSGP30.hpp"
#include "SensorMHZ16.hpp"
#include "SensorHM3301.hpp"

// Instances capteurs
SensorManager manager;
SensorSCD30 scd30;
SensorSCD40 scd40;
SensorSGP30 sgp30;
SensorMHZ16 mhz16(Serial2);  // UART : RX = 13, TX = 14
SensorHM3301 pmSensor;


// Mesure périodique
unsigned long lastReadTime = 0;
const unsigned long readInterval = 5000;  // 5 secondes

// Activation directe des mesures (debug)
extern bool measurementActive;

void setup() {
  M5.begin();
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setTextSize(2);
  Serial.begin(115200);
  delay(100);
  Serial.println("\n[M5] Démarrage...");

  // UART pour MH-Z16
  Serial2.begin(9600, SERIAL_8N1, 13, 14);

  // Ajout de TOUS les capteurs
  manager.addSensor(&scd30);
  manager.addSensor(&scd40);
  manager.addSensor(&sgp30);
  manager.addSensor(&mhz16);
  manager.addSensor(&pmSensor);

  // Initialisation
  manager.beginAll();

  // Wi-Fi + Serveur
  autoConnectWiFi();        // Essaie de se connecter avec les identifiants enregistrés
  attachSensorManager(&manager);  // pour rendre le manager visible par le serveur
  setupServer(manager);     // Lance les routes Web

  // Démarrage automatique des mesures (pour tests)
  measurementActive = true;
  Serial.println("[M5] Mesures activées automatiquement");
}

void loop() {
  M5.update();
  handleClient();
  M5.Lcd.setCursor(10, 10);
  M5.Lcd.setTextSize(2);
  M5.Lcd.setTextColor(WHITE, BLACK);
  M5.Lcd.print("WiFi : ");
  M5.Lcd.println(WiFi.SSID());

  M5.Lcd.setCursor(10, 40);
  M5.Lcd.print("IP   : ");
  M5.Lcd.println(WiFi.localIP());

  M5.Lcd.setCursor(10, 70);
  M5.Lcd.print("Etat : ");
  M5.Lcd.println(measurementActive ? "En cours..." : "Arrete");
  if (isMeasurementActive()) {
    unsigned long now = millis();
    if (now - lastReadTime >= readInterval) {
      Serial.println("[LOOP] Lecture capteurs...");
      manager.readAll();
      updateSensorValues(
        scd30.getCO2(), scd30.getTemperature(), scd30.getHumidity(),
        scd40.getCO2(), scd40.getTemperature(), scd40.getHumidity(),
        sgp30.getCO2(), sgp30.getTVOC(),
        mhz16.getCO2(),
        pmSensor.getPM1(), pmSensor.getPM2_5(), pmSensor.getPM10()
        );
     lastReadTime = now;
    } 
  }
}

