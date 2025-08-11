/*
Nom du fichier : SensorSGP40.cpp
Auteur :  GRAITI Mohammed
Responsable : Laurent Oyhenart
Langage : C++/Arduino
Description : Implémentation de la classe SensorSGP30 pour la mesure du eCO₂, 
            TVOC via I²C, avec initialisation, lecture et export JSON.
*/

#include "SensorSGP30.hpp"
#include <Wire.h>

SensorSGP30::SensorSGP30()
    : Sensor("SGP30", "ppm"), tvoc(0) {}

bool SensorSGP30::begin() {
    Wire.begin();
    if (!sgp.begin()) {
        Serial.println("[SGP30] Capteur non détecté !");
        setAvailable(false);
        return false;
    }

    sgp.IAQinit();
    delay(1000);
    sgp.setHumidity(0);  
    Serial.println("[SGP30] Initialisation réussie.");
    setAvailable(true);  
    return true;
}

void SensorSGP30::read() {
    if (!sgp.IAQmeasure()) {
        Serial.println("[SGP30] Measurement failed");
        return;
    }

    value = sgp.eCO2;
    tvoc = sgp.TVOC;

    if (value == 400 && tvoc == 0) {
        Serial.println("[SGP30] Still warming up...");
        return;
    }

    Serial.printf("[SGP30] eCO2: %.0f ppm | TVOC: %d ppb\n", value, tvoc);
}

String SensorSGP30::toJSON() const {
    String json = "{";
    json += "\"name\":\"" + name + "\",";
    json += "\"eco2\":" + String(value, 0) + ",";
    json += "\"tvoc\":" + String(tvoc);
    json += "}";
    return json;
}
