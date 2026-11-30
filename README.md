# Embedded Labs: PIC18 and microcontroller projects

![MCU](https://img.shields.io/badge/MCU-PIC18F4550-red) ![C](https://img.shields.io/badge/Embedded%20C-XC8-blue)
![Proteus](https://img.shields.io/badge/simulated-Proteus-orange) [![simulations](https://github.com/abdullah-bin-masaud/Embedded-Labs/actions/workflows/ci.yml/badge.svg)](https://github.com/abdullah-bin-masaud/Embedded-Labs/actions/workflows/ci.yml)

Embedded systems work from my Computer Engineering degree, collected in one place (each folder keeps its
full commit history). Firmware is Embedded C for the PIC18F4550 (MPLAB X + XC8), circuits were verified in
Proteus, and every lab has a Python model of its logic that runs in CI.

| Lab | What it does | Concepts |
|---|---|---|
| [pic18-attendance-system](pic18-attendance-system/) | Counts people entering/leaving a room with two IR sensors (direction from the order the beams break) and logs attendance | external interrupts, sensor sequencing, LCD output, state machine |
| [pic18-signal-unit](pic18-signal-unit/) | Interrupt-driven pulse acquisition, stores readings in on-chip EEPROM and streams them over UART to a PC monitor | ISRs, EEPROM read/write, UART protocol, Python serial monitor |
| [sensor-alert-circuits](sensor-alert-circuits/) | Three automation circuits: 4-level water-level indicator, automatic street light (LDR), fire/smoke alarm (MQ-2 + IR flame) | ADC thresholds, hysteresis, transistor drivers, alarms |

Run the logic simulations:
```bash
for d in pic18-attendance-system pic18-signal-unit sensor-alert-circuits; do (cd $d && python simulation/*.py); done
```

More advanced embedded work: [STM32 FreeRTOS sensor node](https://github.com/abdullah-bin-masaud/STM32-FreeRTOS-Sensor-Node)
(register-level drivers, Renode simulation in CI) and [ESP32 IoT monitoring](https://github.com/abdullah-bin-masaud/ESP32-IoT-Monitoring).
