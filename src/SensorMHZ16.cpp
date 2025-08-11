/*
Nom du fichier : SensorMHZ16.cpp
Auteur :  GRAITI Mohammed
Responsable : Laurent Oyhenart
Langage : C++/Arduino
Description : Implémentation de la classe SensorMHZ16 pour la mesure du CO₂ via UART,
             avec initialisation, lecture, calibration et export JSON.
*/
#include "SensorMHZ16.hpp"

SensorMHZ16::SensorMHZ16(HardwareSerial& s)
    : Sensor("MH-Z16", "ppm"), serial(s) {}

bool SensorMHZ16::begin() {
    serial.begin(9600, SERIAL_8N1);
    delay(200);

    serial.write(request, 9);
    serial.flush();
    delay(100);

    uint8_t response[9] = {0};
    int i = 0;
    while (serial.available() && i < 9) {
        response[i++] = serial.read();
    }

    if (response[0] == 0xFF && response[1] == 0x86) {
        Serial.println("[MH-Z16] Initialisation réussie");
        setAvailable(true);
        return true;
    } else {
        Serial.println("[MH-Z16] Capteur non détecté ou réponse invalide");
        setAvailable(false);
        return false;
    }
}

void SensorMHZ16::read() {
    if (!isAvailable()) return;

    uint8_t response[9] = {0};
    serial.write(request, 9);
    serial.flush();
    delay(100);

    int i = 0;
    while (serial.available() && i < 9) {
        response[i++] = serial.read();
    }

    if (response[0] == 0xFF && response[1] == 0x86) {
        value = response[2] * 256 + response[3];
        Serial.printf("[MH-Z16] CO2: %.0f ppm\n", value);
    } else {
        Serial.println("[MH-Z16] Erreur de lecture");
        value = -1;
    }
}

String SensorMHZ16::toJSON() const {
    String json = "{";
    json += "\"name\":\"" + name + "\",";
    json += "\"co2\":" + String(value, 0);
    json += "}";
    return json;
}

void SensorMHZ16::calibrateZeroPoint() {
    serial.write(zeroPoint, 9);
    serial.flush();
}
