#include "CANMessage.h"
#include <stdexcept>

uint16_t CANMessage::getId() const{
return id;
}
uint8_t CANMessage::getDlc() const{
return dlc;
}
const std::array<uint8_t, 8>& CANMessage::getData() const{
return data;
}
CANMessage::CANMessage(uint16_t id, uint8_t dlc, const std::array<uint8_t, 8> &data){
if (id>0x7FF){
throw std::invalid_argument("Invalid CAN ID: must be <= 0x7FF");//test için gemini 
}
else if (dlc>8){
throw std::invalid_argument("Invalid CAN DLC: must be <= 8");
}
else{
this->id=id;
this->dlc=dlc;
this->data=data;
}
}