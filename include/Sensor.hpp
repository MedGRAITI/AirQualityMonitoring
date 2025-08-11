/*
Nom du fichier : Sensor.hpp
Auteur :  GRAITI Mohammed
Responsable : Laurent Oyhenart
Langage : C++
Description : Définition d’une classe abstraite Sensor servant de base pour l’intégration de capteurs dans le système.
Elle gère les informations générales (nom, unité, valeur mesurée, disponibilité) et définit une interface commune pour :
Initialiser le capteur,Lire les données (read),Fournir une représentation JSON de la mesure (toJSON)
*/

#ifndef SENSOR_HPP
#define SENSOR_HPP

#include <Arduino.h>

class Sensor {
protected:
    String name;     // Nom du capteur (ex: "SCD30", "MH-Z16")
    String unit;     // Unité (ppm, °C, %RH, etc.)
    float value;     // Valeur mesurée principale 
    bool available;  // Capteur disponible après begin()

public:
    Sensor(const String& name, const String& unit)
        : name(name), unit(unit), value(0.0f), available(false) {} //Constructeur

    virtual ~Sensor() {}

    virtual bool begin() = 0;              // Initialisation du capteur
    virtual void read() = 0;               // Lecture des données depuis le capteur
    virtual String toJSON() const = 0;     // Représentation JSON de la mesure

    // Accès de base
    String getName() const { return name; }
    String getUnit() const { return unit; }
    float getValue() const { return value; }
    
    // Indicateur d’état
    bool isAvailable() const { return available; }

    // Méthode protégée pour les classes filles
    void setAvailable(bool ok) { available = ok; }
};

#endif
