#include "FlightECU.h"
#include <random>
using namespace std;

FlightECU::FlightECU(uint16_t initialAltitude, uint16_t initialAirspeed): ECU("Flight ECU"){
    airspeed=initialAirspeed;
    altitude=initialAltitude;
}

CANMessage FlightECU::createMessage() const{
    array<uint8_t, 8> data{};
    data[0]=altitude/256;
    data[1]=altitude%256;
    data[2]=airspeed/256;
    data[3]=airspeed%256;

    return CANMessage(0x100, 4, data);
}
void FlightECU:: updateSensors(){
    static std::mt19937 x(random_device{}());
    altitude = uniform_int_distribution<uint16_t>(1000, 2000)(x);
    airspeed= uniform_int_distribution<uint16_t>(200, 300)(x);

}