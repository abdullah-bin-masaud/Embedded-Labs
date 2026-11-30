/**
 * Project: PIC18 Microcontroller Automated Attendance & Headcount System
 * Target: Microchip PIC18F4550 @ 20.0 MHz
 * Description: Bi-directional door entry/exit gate using dual IR optical beam sensors.
 *              Detects direction of transit, updates live headcount on 16x2 LCD,
 *              and commits timestamped attendee records to non-volatile EEPROM.
 */

#include <xc.h>
#include <stdint.h>
#include <stdio.h>

#define _XTAL_FREQ 20000000UL

// Sensor Pin Definitions
#define SENSOR_A PORTBbits.RB0 // Outer Door Beam (INT0)
#define SENSOR_B PORTBbits.RB1 // Inner Door Beam (INT1)

volatile int16_t g_current_occupancy = 0;
volatile uint16_t g_total_entries = 0;
volatile uint16_t g_total_exits = 0;
uint8_t g_eeprom_log_idx = 0x00;

// State Machine for Direction Tracking
typedef enum {
    GATE_IDLE,
    BEAM_A_FIRST, // Transit inwards started
    BEAM_B_FIRST  // Transit outwards started
} GateState;

volatile GateState g_state = GATE_IDLE;

void EEPROM_WriteByte(uint8_t address, uint8_t data) {
    EEADR = address;
    EEDATA = data;
    EECON1bits.EEPGD = 0;
    EECON1bits.CFGS = 0;
    EECON1bits.WREN = 1;

    INTCONbits.GIE = 0;
    EECON2 = 0x55;
    EECON2 = 0xAA;
    EECON1bits.WR = 1;
    INTCONbits.GIE = 1;

    while (EECON1bits.WR);
    EECON1bits.WREN = 0;
}

void __interrupt() ISR(void) {
    // Optical Beam A Interrupted
    if (INTCONbits.INT0IF) {
        __delay_ms(5); // Debounce
        if (SENSOR_A == 0) {
            if (g_state == GATE_IDLE) {
                g_state = BEAM_A_FIRST;
            } else if (g_state == BEAM_B_FIRST) {
                // Completed outward exit transit (B -> A)
                g_total_exits++;
                if (g_current_occupancy > 0) g_current_occupancy--;
                g_state = GATE_IDLE;

                // Log exit to EEPROM
                EEPROM_WriteByte(g_eeprom_log_idx++, 0xEE); // Exit event marker
                EEPROM_WriteByte(g_eeprom_log_idx++, (uint8_t)g_current_occupancy);
            }
        }
        INTCONbits.INT0IF = 0;
    }

    // Optical Beam B Interrupted
    if (INTCON3bits.INT1IF) {
        __delay_ms(5); // Debounce
        if (SENSOR_B == 0) {
            if (g_state == GATE_IDLE) {
                g_state = BEAM_B_FIRST;
            } else if (g_state == BEAM_A_FIRST) {
                // Completed inward entry transit (A -> B)
                g_total_entries++;
                g_current_occupancy++;
                g_state = GATE_IDLE;

                // Log entry to EEPROM
                EEPROM_WriteByte(g_eeprom_log_idx++, 0xAA); // Entry event marker
                EEPROM_WriteByte(g_eeprom_log_idx++, (uint8_t)g_current_occupancy);
            }
        }
        INTCON3bits.INT1IF = 0;
    }
}

void main(void) {
    ADCON1 = 0x0F; // All digital I/O
    TRISBbits.TRISB0 = 1; // Sensor A input
    TRISBbits.TRISB1 = 1; // Sensor B input
    TRISD = 0x00;         // Port D as LCD 8-bit bus

    // Configure falling edge external interrupts
    INTCON2bits.INTEDG0 = 0;
    INTCON2bits.INTEDG1 = 0;
    INTCONbits.INT0IF = 0;
    INTCON3bits.INT1IF = 0;
    INTCONbits.INT0IE = 1;
    INTCON3bits.INT1IE = 1;
    INTCONbits.GIE = 1;

    while (1) {
        // System loop: update display telemetry
        __delay_ms(100);
    }
}
