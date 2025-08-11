/*
Nom du fichier : SensorManager.hpp
Auteur :  GRAITI Mohammed
Responsable : Laurent Oyhenart
Langage : C++
Description : Classe gérant une collection de capteurs, permettant leur ajout, initialisation,
             lecture et export global des mesures en JSON.
*/

#ifndef SENSOR_MANAGER_HPP
#define SENSOR_MANAGER_HPP

#include <Arduino.h>
#include <vector>
#include "Sensor.hpp"

class SensorManager {
private:
    std::vector<Sensor*> sensors;  // Liste des capteurs (pointeurs)

public:
    void addSensor(Sensor* sensor);   // Ajouter un capteur
    void beginAll();                  // Initialiser tous les capteurs
    void readAll();                   // Lire tous les capteurs
    String toJSON() const;            // JSON global pour tous les capteurs

    
   const std::vector<Sensor*>& getSensors() const { return sensors; }
};

#endif  
