/*
Nom du fichier : SensorHM3301.cpp
Auteur :  GRAITI Mohammed
Responsable : Laurent Oyhenart
Langage : C++/Arduino
Description : Implémentation de la classe SensorHM3301 pour la lecture des particules 
                fines (PM1.0, PM2.5, PM10) via I²C et export des données en JSON.
*/

#include "SensorHM3301.hpp"
#include <Wire.h>
#include "HM330X.h"

#define HM330X_I2C_ADDR 0x40
#define HM330X_FRAME_LENGTH 29

SensorHM3301::SensorHM3301()
    : Sensor("HM3301", "µg/m³"), pm1(0), pm2_5(0), pm10(0) {}

bool SensorHM3301::begin() {
    Wire.begin();
    Wire.beginTransmission(HM330X_I2C_ADDR);
    if (Wire.endTransmission() != 0) {
        Serial.println("[HM3301] Capteur introuvable !");
        setAvailable(false);
        return false;
    }
    Serial.println("[HM3301] Initialisation réussie.");
    setAvailable(true);
    return true;
}

void SensorHM3301::read() {
    if (!isAvailable()) return;

    Wire.beginTransmission(HM330X_I2C_ADDR);
    Wire.write(0x88);  // Lecture continue
    if (Wire.endTransmission() != 0) {
        Serial.println("[HM3301] Erreur de transmission");
        return;
    }
    delay(10);

    Wire.requestFrom(HM330X_I2C_ADDR, HM330X_FRAME_LENGTH);
    if (Wire.available() < HM330X_FRAME_LENGTH) {
        Serial.println("[HM3301] Données incomplètes");
        return;
    }

    uint8_t buffer[HM330X_FRAME_LENGTH];
    for (int i = 0; i < HM330X_FRAME_LENGTH; ++i) {
        buffer[i] = Wire.read();
    }

    pm1    = (buffer[6] << 8) | buffer[7];
    pm2_5  = (buffer[8] << 8) | buffer[9];
    pm10   = (buffer[10] << 8) | buffer[11];
    value  = pm2_5;

    Serial.printf("[HM3301] PM1.0: %u | PM2.5: %u | PM10: %u\n", pm1, pm2_5, pm10);
}

String SensorHM3301::toJSON() const {
    String json = "{";
    json += "\"name\":\"" + name + "\",";
    json += "\"unit\":\"" + unit + "\",";
    json += "\"pm1\":" + String(pm1) + ",";
    json += "\"pm2_5\":" + String(pm2_5) + ",";
    json += "\"pm10\":" + String(pm10);
    json += "}";
    return json;
}