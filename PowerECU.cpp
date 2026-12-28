#include "PowerECU.h"
#include <random>
using namespace std;

PowerECU::PowerECU(uint16_t initialVoltage, uint16_t initialCurrent): ECU("Power ECU"){
    voltage = initialVoltage;
    current = initialCurrent;
}

CANMessage PowerECU::createMessage() const{
    array<uint8_t, 8> data{};
    data[0]=voltage/256;
    data[1]=voltage%256;
    data[2]=current/256;
    data[3]=current%256;

    return CANMessage(0x300, 4, data);
}
void PowerECU::updateSensors(){
    static std::mt19937 x(random_device{}());
    voltage = uniform_int_distribution<uint16_t>(11000, 13000)(x);
    current= uniform_int_distribution<uint16_t>(1000, 2000)(x);

}