#pragma once
#include <vector>
#include "CANMessage.h"
#include "ECU.h"


class CANBus {
    private:
    std::vector<ECU*> ecus;
    std::vector<CANMessage> messageQueue;
    std::vector<CANMessage> messageHistory;


    public:
    void connectECU(ECU* ecu);
    void queueMessage(const CANMessage& msg);
    void processNextMessage();
    void processAllMessages();
    void printMessageHistory() const;

};