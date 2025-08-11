/*
Nom du fichier : Sensor.hpp
Auteur :  GRAITI Mohammed
Responsable : Laurent Oyhenart
Langage : C++
Description : Classe dérivée de Sensor pour le capteur SCD30, 
            mesurant le CO₂, la température et l’humidité relative, avec export des données en JSON.
*/
#ifndef SENSOR_SCD30_HPP
#define SENSOR_SCD30_HPP

#include "Sensor.hpp"
#include <SensirionI2cScd30.h>

class SensorSCD30 : public Sensor {
private:
    SensirionI2cScd30 scd30;     // capteur SCD30
    float temperature;           // Température mesurée
    float humidity;              // Humidité relative

public:
    SensorSCD30();

    bool begin() override;
    void read() override;
    String toJSON() const override;
    
    float getCO2() const { return value; }
    float getTemperature() const { return temperature; }
    float getHumidity() const { return humidity; }
};

#endif  // SENSOR_SCD30_HPP
