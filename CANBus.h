#pragma once
#include <vector>
#include <queue>
#include "CANMessage.h"
#include "ECU.h"


class CANBus {
    private:
    std::vector<ECU*> ecus;
    std::queue<CANMessage> messageQueue;
    
    public:
    void connectECU(ECU* ecu);
    void sendMessage(const CANMessage& msg);
    void processNextMessage();
    void processAllMessages();


};