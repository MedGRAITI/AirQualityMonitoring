/*
Nom du fichier : SensorMHZ16.hpp
Auteur :  GRAITI Mohammed
Responsable : Laurent Oyhenart
Langage : C++
Description : Classe dérivée de Sensor pour le capteur MH-Z16, 
              mesurant le CO₂ via UART, avec fonctions d’initialisation, de lecture et de calibration du point zéro.
*/

#ifndef SENSOR_MHZ16_HPP
#define SENSOR_MHZ16_HPP

#include "Sensor.hpp"
#include <HardwareSerial.h>

class SensorMHZ16 : public Sensor {
  private:
    HardwareSerial& serial;
    uint8_t request[9] = { 0xFF, 0x01, 0x86, 0x00, 0x00, 0x00, 0x00, 0x00, 0x79 };
    uint8_t zeroPoint[9] = { 0xFF, 0x01, 0x87, 0x00, 0x00, 0x00, 0x00, 0x00, 0x78 };

  public:
    SensorMHZ16(HardwareSerial& s);
    bool begin() override;
    void read() override;
    String toJSON() const override;
    void calibrateZeroPoint();
    int getCO2() const { return value; }

};

#endif
