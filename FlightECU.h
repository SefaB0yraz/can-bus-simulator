#pragma once
#include "ECU.h"

class FlightECU : public ECU{
    private:
    uint16_t altitude;
    uint16_t airspeed;
    
    public:
    FlightECU(uint16_t initialAltitude, uint16_t initialAirspeed);
    CANMessage createMessage() const;
    void updateSensors();

};