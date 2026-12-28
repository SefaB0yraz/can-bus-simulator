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
     
        if(msg.getId()==0x100){
        cout<<"[ "<< name <<" ]"<<"Altitude:"<< msg.getData()[0]*256 + msg.getData()[1] << "meters" << endl;
        cout<<"[ "<< name <<" ]"<<"Airspeed:"<< msg.getData()[2]*256 + msg.getData()[3] << "km/h" << endl;  
        }
        else if(msg.getId()==0x300){
        cout<<"[ "<< name <<" ]"<<"Voltage:"<< msg.getData()[0]*256 + msg.getData()[1] << "mV" << endl;
        cout<<"[ "<< name <<" ]"<<"Current:"<< msg.getData()[2]*256 + msg.getData()[3] << "mA" << endl;  
        }
    }
}



