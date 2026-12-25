#include <iostream>
#include <stdexcept>
#include "CANMessage.h"
#include "ECU.h"
using namespace std;
int main(){
uint16_t id = 0x100;
uint8_t dlc = 2;
std::array<uint8_t, 8> data = {0x12, 0x34};

ECU telemetry("Telemetry ECU");
ECU power("Power ECU");
power.addFilter(0x300);

CANMessage message(id, dlc, data);
cout << "ID: " << hex << message.getId() << endl;
try {
    CANMessage bozukMesaj(0x800, 2, data); // 0x800 > 0x7FF olduğu için throw fırlatır
} catch (const invalid_argument& e) {
    cout << "Hata yakalandi: " << e.what() <<endl;
}

telemetry.receiveMessage(message);
power.receiveMessage(message);

}