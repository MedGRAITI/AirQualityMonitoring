/*
Nom du fichier : SensorSCD30.cpp
Auteur :  GRAITI Mohammed
Responsable : Laurent Oyhenart
Langage : C++/Arduino
Description : Implémentation de la classe SensorSCD30 pour la mesure du CO₂, 
            de la température et de l’humidité via I²C, avec initialisation, lecture et export JSON.
*/
#include "SensorSCD30.hpp"
#include <Wire.h>

SensorSCD30::SensorSCD30()
    : Sensor("SCD30", "ppm"), temperature(NAN), humidity(NAN) {}

bool SensorSCD30::begin() {
    Wire.begin();
    scd30.begin(Wire, SCD30_I2C_ADDR_61);  

    uint16_t dataReady = 0;
    if (scd30.getDataReady(dataReady) != 0) {
        Serial.println("[SCD30] Capteur non détecté !");
        setAvailable(false);
        return false;
    }

    Serial.println("[SCD30] Initialisation terminée");
    scd30.stopPeriodicMeasurement();
    scd30.softReset();
    delay(2000);
    scd30.startPeriodicMeasurement(0);     // 0 = pression ambiante

    setAvailable(true);
    return true;
}

void SensorSCD30::read() {
    if (!isAvailable()) return;

    uint16_t dataReady = 0;
    scd30.getDataReady(dataReady);
    if (!dataReady) return;

    float co2 = 0, temp = 0, hum = 0;
    int16_t error = scd30.readMeasurementData(co2, temp, hum);
    if (error == 0 && co2 > 0 && co2 < 10000) {
        value = co2;
        temperature = temp;
        humidity = hum;

        Serial.printf("[SCD30] CO2: %.1f ppm | Temp: %.1f °C | RH: %.1f %%\n", value, temperature, humidity);
    }
}

String SensorSCD30::toJSON() const {
    String json = "{";
    json += "\"name\":\"" + name + "\",";
    json += "\"co2\":" + String(value, 1) + ",";
    json += "\"temperature\":" + String(temperature, 1) + ",";
    json += "\"humidity\":" + String(humidity, 1);
    json += "}";
    return json;
}
