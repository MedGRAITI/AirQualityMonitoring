/*
Nom du fichier : SensorSCD40.cpp
Auteur :  GRAITI Mohammed
Responsable : Laurent Oyhenart
Langage : C++/Arduino
Description : Implémentation de la classe SensorSCD40 pour la mesure du CO₂, 
            de la température et de l’humidité via I²C, avec initialisation, lecture et export JSON.
*/
#include "SensorSCD40.hpp"
#include <Wire.h>

SensorSCD40::SensorSCD40()
    : Sensor("SCD40", "ppm"), temperature(NAN), humidity(NAN) {}

bool SensorSCD40::begin() {
    Wire.begin();
    Wire.beginTransmission(0x62);
    if (Wire.endTransmission() != 0) {
        Serial.println("[SCD40] Capteur introuvable à l'adresse 0x62 !");
        setAvailable(false);
        return false;
    }

    scd4x.begin(Wire, 0x62);
    scd4x.stopPeriodicMeasurement();
    delay(500);
    scd4x.startPeriodicMeasurement();

    setAvailable(true);
    Serial.println("[SCD40] Initialisation réussie");
    return true;
}

void SensorSCD40::read() {
    if (!isAvailable()) return;

    bool isDataReady = false;
    scd4x.getDataReadyStatus(isDataReady);
    if (!isDataReady) return;

    uint16_t co2 = 0;
    float temp = 0, hum = 0;
    uint16_t error = scd4x.readMeasurement(co2, temp, hum);

    if (error == 0 && co2 > 0 && co2 < 10000) {
        value = static_cast<float>(co2);
        temperature = temp;
        humidity = hum;

        Serial.printf("[SCD40] CO2: %.0f ppm | Temp: %.2f °C | RH: %.2f %%\n", value, temperature, humidity);
    } else {
        Serial.println("[SCD40] Erreur de lecture ou valeurs hors plage");
    }
}

String SensorSCD40::toJSON() const {
    String json = "{";
    json += "\"name\":\"" + name + "\",";
    json += "\"co2\":" + String(value, 0) + ",";
    json += "\"temperature\":" + String(temperature, 2) + ",";
    json += "\"humidity\":" + String(humidity, 2);
    json += "}";
    return json;
}