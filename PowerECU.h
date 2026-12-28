#pragma once
#include "ECU.h"

class PowerECU : public ECU{
    private:
    uint16_t voltage;
    uint16_t current;
    
    public:
    PowerECU(uint16_t initialVoltage, uint16_t initialCurrent);
    CANMessage createMessage() const;
    void updateSensors();
};