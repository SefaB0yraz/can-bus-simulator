#include <iostream>
#include <stdexcept>
#include <thread>
#include <chrono>
#include "CANMessage.h"
#include "ECU.h"
#include "CANBus.h"
#include "FlightECU.h"
#include "PowerECU.h"

using namespace std;
int main(){
    
    //uint8_t dlc = 2;
    uint16_t altitude = 1250;
    uint16_t airspeed = 250;
    uint16_t voltage = 12000;
    uint16_t current = 1500;
    //std::array<uint8_t, 8> data{};
    //data[0]= telemetryData/256;
    //data[1]= telemetryData%256;
    

    ECU telemetry("Telemetry ECU");
    ECU power("Power ECU");
    //ECU flight("Flight ECU");
    ECU navigation("Navigation ECU");

    CANBus bus; 
    FlightECU flightECU(altitude, airspeed);
    PowerECU powerECU(voltage, current);


    bus.connectECU(&telemetry);

    for (int i=0; i<10; i++){
        cout<< "Iteration: "<< i+1 << endl;
        flightECU.updateSensors();
        bus.queueMessage(flightECU.createMessage());
        powerECU.updateSensors();
        bus.queueMessage(powerECU.createMessage());
        bus.processAllMessages();
        cout<<"-----------------------------------"<<endl;
        this_thread::sleep_for(std::chrono::milliseconds(500));
    }

}