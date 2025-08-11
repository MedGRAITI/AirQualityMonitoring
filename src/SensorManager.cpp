/*
Nom du fichier : SensorManager.cpp
Auteur :  GRAITI Mohammed
Responsable : Laurent Oyhenart
Langage : C++/Arduino
Description : Implémentation de SensorManager, gérant l’ajout, l’initialisation,
             la lecture et l’export JSON des données de tous les capteurs.
*/

#include "SensorManager.hpp"

void SensorManager::addSensor(Sensor* sensor) {
    sensors.push_back(sensor);
}

void SensorManager::beginAll() {
    for (Sensor* s : sensors) {
        Serial.print("[DEBUG] Initialisation : ");
        Serial.println(s->getName());
        if (!s->begin()) {
            Serial.println("Erreur init capteur !");
        }
    } 
}

void SensorManager::readAll() {
    for (Sensor* s : sensors) {
        if (s) {
            if (s->isAvailable()) {
                s->read();
            } else {
                Serial.printf(" %s non disponible\n", s->getName().c_str());
            }
        }
    }
}


String SensorManager::toJSON() const {
    String json = "{";
    json += "\"time\":" + String(millis() / 1000);

    for (size_t i = 0; i < sensors.size(); ++i) {
        if (sensors[i]) {
            String sensorJson = sensors[i]->toJSON();
            if (sensorJson.length() > 0) {
                json += "," + sensorJson;
            }
        }
    }

    json += "}";
    return json;
}



