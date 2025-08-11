/*
Nom du fichier : SensorSGP30.hpp
Auteur :  GRAITI Mohammed
Responsable : Laurent Oyhenart
Langage : C++
Description : Classe dérivée de Sensor pour le capteur de gaz SGP30, 
            mesurant le CO₂ équivalent et les composés organiques volatils (TVOC) avec export JSON des données.
*/

#ifndef SENSOR_SGP30_HPP
#define SENSOR_SGP30_HPP

#include "Sensor.hpp"
#include <Adafruit_SGP30.h>

class SensorSGP30 : public Sensor {
private:
    Adafruit_SGP30 sgp;
    uint16_t tvoc;

public:
    SensorSGP30();

    bool begin() override;
    void read() override;
    String toJSON() const override;
    uint16_t getCO2() const { return value; }
    uint16_t getTVOC() const { return tvoc; }

};

#endif  // SENSOR_SGP30_HPP
