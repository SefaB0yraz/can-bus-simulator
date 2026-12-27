#include <iostream>
#include <stdexcept>
#include "CANMessage.h"
#include "ECU.h"
#include "CANBus.h"

using namespace std;
int main(){
    
    uint8_t dlc = 2;
    std::array<uint8_t, 8> data = {0x12, 0x34};

    ECU telemetry("Telemetry ECU");
    ECU power("Power ECU");
    ECU flight("Flight ECU");
    ECU navigation("Navigation ECU");
    CANBus bus; 

    bus.connectECU(&telemetry);
    bus.connectECU(&power);
    bus.connectECU(&flight);
    bus.connectECU(&navigation);

    power.addFilter(0x300);
    telemetry.addFilter(0x100);
    CANMessage msg1(0x100, dlc, data);
    CANMessage msg2(0x300, dlc, data);
    CANMessage msg3(0x400, dlc, data);

    bus.sendMessage(msg1);
    bus.sendMessage(msg2);
    bus.sendMessage(msg3);
    bus.processAllMessages();
    bus.printMessageHistory();




}