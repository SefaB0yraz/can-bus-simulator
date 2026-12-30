# CAN Bus Simulator (C++)

A hardware-free, software-based **Classical CAN (Controller Area Network)** simulator written in modern C++. It models virtual ECUs communicating over a shared broadcast bus with ID-based arbitration, acceptance filtering, and big-endian payload encoding/decoding.

## Features Implemented

- **`CANMessage`**: Represents a Classical CAN frame with standard 11-bit ID (`<= 0x7FF`), DLC (`0–8`), and an 8-byte payload (`std::array<uint8_t, 8>`). Rejects invalid ID and DLC values with `std::invalid_argument`.
- **`ECU` (Base Class)**: Supports node naming, dynamic acceptance filtering (`addFilter`), and broadcast reception. An empty filter list acts as accept-all (promiscuous mode).
- **`FlightECU` (`0x100`, DLC `4`)**: Generates simulated `altitude` (1000–2000 m) and `airspeed` (200–300 km/h) using `std::mt19937` and packs them in big-endian format.
- **`PowerECU` (`0x300`, DLC `4`)**: Generates simulated `voltage` (11000–13000 mV) and `current` (1000–2000 mA) using `std::mt19937` and packs them in big-endian format.
- **`CANBus`**: Manages connected ECU pointers (`std::vector<ECU*>`), queues pending frames, performs **ID-based arbitration** (lowest numerical ID transmitted first), broadcasts frames to all connected nodes, and stores transmitted frame history.
- **Live Simulation Loop**: Runs 10 iterations at 500 ms intervals using `std::chrono` and `std::this_thread::sleep_for`, decoding received `0x100` and `0x300` payloads to the terminal.

> **Note:** Arbitration currently uses numerical ID comparison to model priority outcomes rather than bit-level dominant (`0`) / recessive (`1`) arbitration.

## Project Structure

```text
can-bus-simulator/
├── CANMessage.h / CANMessage.cpp   # Frame representation & ID/DLC validation
├── ECU.h / ECU.cpp                 # Base virtual node & acceptance filtering
├── FlightECU.h / FlightECU.cpp     # Altitude & airspeed producer (ID 0x100)
├── PowerECU.h / PowerECU.cpp       # Voltage & current producer (ID 0x300)
├── CANBus.h / CANBus.cpp           # Shared bus, arbitration, broadcast & history
└── main.cpp                        # Simulation loop & setup
```

## Build & Run

Requires a C++17 (or C++11+) compiler such as `g++`.

```bash
g++ main.cpp CANMessage.cpp ECU.cpp CANBus.cpp FlightECU.cpp PowerECU.cpp -o can_sim
```

On Windows (PowerShell):
```powershell
.\can_sim.exe
```

On Linux / macOS:
```bash
./can_sim
```

## Example Output

```text
Iteration: 1
[Telemetry ECU] Message Received: ID 0x100
[ Telemetry ECU ]Altitude:1265meters
[ Telemetry ECU ]Airspeed:276km/h
[Telemetry ECU] Message Received: ID 0x300
[ Telemetry ECU ]Voltage:11881mV
[ Telemetry ECU ]Current:1564mA
-----------------------------------
Iteration: 2
[Telemetry ECU] Message Received: ID 0x100
[ Telemetry ECU ]Altitude:1145meters
[ Telemetry ECU ]Airspeed:287km/h
[Telemetry ECU] Message Received: ID 0x300
[ Telemetry ECU ]Voltage:12478mV
[ Telemetry ECU ]Current:1705mA
-----------------------------------
```

## Future Improvements

- Separate `NavigationECU` (`0x200`) and dedicated `TelemetryECU` (`override` decoding) classes
- Explicit `dlc >= 4` bounds checking before decoding payloads in `receiveMessage()`
- Print payload bytes inside `CANBus::printMessageHistory()`
- Bit-level dominant/recessive arbitration simulation
- CAN error handling (CRC, ACK, bit/stuff/form errors, retransmission, TEC/REC, Bus-Off)
- CSV logging and automated unit tests
