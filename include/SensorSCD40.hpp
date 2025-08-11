/*
Nom du fichier : SensorSCD40.hpp
Auteur :  GRAITI Mohammed
Responsable : Laurent Oyhenart
Langage : C++
Description : Classe dérivée de Sensor pour le capteur SCD40, 
            mesurant le CO₂, la température et l’humidité relative, avec export des mesures en JSON.
*/

#ifndef SENSOR_SCD40_HPP
#define SENSOR_SCD40_HPP

#include "Sensor.hpp"
#include <SensirionI2cScd4x.h>

class SensorSCD40 : public Sensor {
private:
    SensirionI2cScd4x scd4x;
    float temperature;
    float humidity;

public:
    SensorSCD40();

    bool begin() override;
    void read() override;
    String toJSON() const override;
    float getCO2() const { return value; }
    float getTemperature() const { return temperature; }
    float getHumidity() const { return humidity; }
};

#endif  // SENSOR_SCD40_HPP
