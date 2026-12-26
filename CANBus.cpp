#include "CANBus.h"
#include <iostream>
using namespace std;

void CANBus::connectECU(ECU* ecu){
    if (ecu!=nullptr){
        ecus.push_back(ecu);}
}
void CANBus::sendMessage(const CANMessage& msg){
    messageQueue.push_back(msg);
    

}
void CANBus::processNextMessage(){
    if (messageQueue.empty()){return;}
    size_t winnerIndex = 0;
    for (size_t i = 1; i < messageQueue.size(); i++){
        if (messageQueue[i].getId() < messageQueue[winnerIndex].getId()){
        winnerIndex = i;
        }
    }
    CANMessage winnerMessage = messageQueue[winnerIndex];
    messageQueue.erase(messageQueue.begin() + winnerIndex);
    for (ECU* ecu: ecus){
        ecu->receiveMessage(winnerMessage);
    }

}

void CANBus::processAllMessages(){
    while (!messageQueue.empty()){
        processNextMessage();
    }
}