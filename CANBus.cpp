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
    messageHistory.push_back(winnerMessage);

}

void CANBus::processAllMessages(){
    while (!messageQueue.empty()){
        processNextMessage();
    }
}


void CANBus::printMessageHistory() const{
    if (messageHistory.empty()){
        cout<<"[CAN BUS] No messages transmitted."<<endl;
        return;
    }

    cout << "[CAN BUS] Message History:" << endl;
    for (size_t i=0; i< messageHistory.size(); i++){
        cout << (i + 1) << ") ID: 0x" << hex << messageHistory[i].getId()
             <<dec<<" | DLC: " << static_cast<int>(messageHistory[i].getDlc()) << " | Data: "
             << endl;
        
    
    }

}