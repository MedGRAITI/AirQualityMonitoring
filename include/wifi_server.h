/*
Nom du fichier : wifi_server.h
Auteur :  GRAITI Mohammed
Responsable : Laurent Oyhenart
Langage : C++
Description : Module de gestion Wi-Fi et serveur web pour la configuration réseau, 
            l’accès aux données capteurs et la mise à jour des mesures.
*/
#pragma once

#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include "SensorManager.hpp"

// Accès à l’état de la mesure (true = actif)
bool isMeasurementActive();

// Fonctions principales
void setupWiFiConfig(); 
void autoConnectWiFi();                      // Interface de configuration (SSID/password)
void setupServer(SensorManager& manager);    // Serveur web avec accès aux capteurs
void handleClient();                         // Appelé dans loop()
void updateSensorValues(float scd30_co2, float scd30_temp, float scd30_hum,
                        float scd40_co2, float scd40_temp, float scd40_hum,
                        uint16_t sgp30_eco2, uint16_t sgp30_tvoc,
                        int mhz16_co2,
                        uint16_t pm1, uint16_t pm2_5, uint16_t pm10);
void attachSensorManager(SensorManager* manager);

