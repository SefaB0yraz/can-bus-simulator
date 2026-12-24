#pragma once
#include <cstdint>
#include <array>

class CANMessage{
    private:
    uint16_t id;
    uint8_t dlc;
    std::array<uint8_t, 8> data;

    public:
    CANMessage (uint16_t id, uint8_t dlc, const std::array<uint8_t, 8> &data);
    uint16_t getId() const;
    uint8_t getDlc() const;
    const std::array<uint8_t, 8>&getData() const;








};