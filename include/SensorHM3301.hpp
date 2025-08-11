/*
Nom du fichier : SensorHM3301.hpp
Auteur :  GRAITI Mohammed
Responsable : Laurent Oyhenart
Langage : C++
Description : Classe dérivée de Sensor pour le capteur de particules HM3301, 
            gérant l’initialisation, la lecture des données PM1/PM2.5/PM10 et leur export en JSON.
*/

#pragma once
#include "Sensor.hpp"
#include "HM330X.h"

class SensorHM3301 : public Sensor {
public:
    SensorHM3301();

    bool begin() override;
    void read() override;
    String toJSON() const override;
    uint16_t getPM1() const { return pm1; }
    uint16_t getPM2_5() const { return pm2_5; }
    uint16_t getPM10() const { return pm10; }
private:
    HM330X hm330x;
    uint16_t pm1, pm2_5, pm10;

};
