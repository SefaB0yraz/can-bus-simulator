#include <iostream>
#include <stdexcept>
#include "CANMessage.h"

int main(){
uint16_t id = 0x100;
uint8_t dlc = 2;
std::array<uint8_t, 8> data = {0x12, 0x34};


CANMessage message(id, dlc, data);
std::cout << "ID: " << std::hex << message.getId() << std::endl;
try {
    CANMessage bozukMesaj(0x800, 2, data); // 0x800 > 0x7FF olduğu için throw fırlatır
} catch (const std::invalid_argument& e) {
    std::cout << "Hata yakalandi: " << e.what() << std::endl;
}



}