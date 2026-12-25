#include "ECU.h"
#include <iostream>
#include <stdexcept>
using namespace std;

ECU::ECU(const string& name){
    this->name=name;
}

const string& ECU::getName() const{
    return name;
}

void ECU::addFilter(uint16_t id){
    if (id>0x7FF){
        throw invalid_argument("Invalid CAN ID: must be <= 0x7FF");
    }
    else{
        acceptedIds.push_back(id);
    }
}
bool ECU::acceptsMessage(uint16_t id) const{
    if (acceptedIds.empty()){
        return true;
    }
    for (const uint16_t acceptedId : acceptedIds){
        if (acceptedId==id){
        return true;
        }
   }
   return false;

}
void ECU::receiveMessage(const CANMessage& msg)const{
    if (acceptsMessage(msg.getId())){
        cout << "["<< name <<"] Message Received: ID 0x"<<hex<< msg.getId()<<dec<<endl;
    } 



}


