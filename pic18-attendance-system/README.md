# PIC18 Microcontroller Automated Attendance System

An automated entry/exit tracking and room headcount management system built on the Microchip **PIC18F4550** microcontroller, using dual optical infrared beam sensors, interrupt-driven transit direction detection, and persistent on-chip EEPROM logging.

## Principle of Operation
Two IR beam sensors (Sensor A and Sensor B) are positioned in sequence across an entrance portal:
- **Inward Transit (Entry):** Sensor A tripped first, followed by Sensor B $\rightarrow$ Headcount increments.
- **Outward Transit (Exit):** Sensor B tripped first, followed by Sensor A $\rightarrow$ Headcount decrements.

## Architecture
```
[ Outer IR Beam (RB0/INT0) ] ---> [ Directional Transit ] ---> [ Headcount Logic ]
[ Inner IR Beam (RB1/INT1) ] ---> [ State Machine       ] ---> [ EEPROM Logger    ]
                                                                [ 16x2 LCD Display ]
```

## Features
- **Bi-Directional Optical Gate:** High-priority external interrupts (`INT0`, `INT1`) reliably distinguish entering vs exiting pedestrians.
- **Non-Volatile Logging:** Every entry and exit event commits timestamped state records to PIC18 internal EEPROM.
- **Debouncing:** Fast 5ms software timing window filters ambient optical noise.
- **Software Simulation:** Includes Python-based transit simulator modeling pedestrian gate flow.

## Quickstart
```bash
python simulation/simulate_attendance.py
```
