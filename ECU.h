#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include "CANMessage.h"

class ECU{
    private:
    std::string name;
    std::vector<uint16_t> acceptedIds;

    public:

    ECU(const std::string& name);
    const std::string& getName() const;

    void addFilter(uint16_t id);
    bool acceptsMessage(uint16_t id) const;
    void receiveMessage(const CANMessage& msg) const;






};