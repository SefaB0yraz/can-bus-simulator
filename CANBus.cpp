#include "CANBus.h"
#include <iostream>
using namespace std;

void CANBus::connectECU(ECU* ecu){
    if (ecu!=nullptr){
        ecus.push_back(ecu);}
}
void CANBus::sendMessage(const CANMessage& msg){
    messageQueue.push(msg);

}
void CANBus::processNextMessage(){
    if (messageQueue.empty()){return;}
    CANMessage msg=messageQueue.front();
    messageQueue.pop();
    for (ECU* ecu: ecus){
        ecu->receiveMessage(msg);
    }

}

void CANBus::processAllMessages(){
    while (!messageQueue.empty()){
        processNextMessage();
    }
}