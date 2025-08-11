/* can1_driver.c*/

#include <LPC21xx.H>
#include "header.h"

// Declare flags as extern (must be defined as 'volatile' in main.c)
extern volatile unsigned int speed_flag;
extern volatile unsigned int temp_flag;

// Local millisecond counter
static unsigned int ms_count = 0;

// Timer0 ISR (1 ms tick)
void timer0_isr(void) __irq {
    ms_count++;

    if (ms_count % 1000 == 0)
        speed_flag = 1;

    if (ms_count % 5000 == 0)
        temp_flag = 1;

    if (ms_count >= 5000)
        ms_count = 0;

    T0IR = 1 << 0;      // Clear MR0 interrupt
    VICVectAddr = 0;    // End of ISR
}

// Configure VIC for Timer0 (IRQ)
void config_vic_for_timer(void) {
    VICIntSelect =0;               // IRQ not FIQ
    VICVectAddr1 = (unsigned int)timer0_isr; // ISR address in slot 1
    VICVectCntl1 = 4 | (1 << 5);             // Enable slot, INT#4 for Timer0
    VICIntEnable |= (1 << 4);                // Enable Timer0 interrupt
}

// Timer0 init: 1 ms tick using PCLK = 60 MHz
void timer0_init(void) {
    T0TCR = 0;            // Disable Timer0
    T0PC = 0;             // Prescale counter reset
    T0PR = 60000 - 1;     // (60MHz / 15000 = 4kHz) ? 1 ms tick
    T0MR0 = 1;         // Match every 1ms
    T0MCR = 3;            // Interrupt + Reset on MR0
    T0TCR = 1;            // Enable Timer0
}

// CAN1 initialization
void can1_init(void) {
		VPBDIV = 1;
    PINSEL1 |= 0x00040000;   // P0.25 as CAN1 TXD
    C1MOD = 1;               // Reset mode
    AFMR = 2;                // Accept all messages
    C1BTR = 0x001C001D;      // 125 kbps (example config)
    C1MOD = 0;               // Normal mode
}

// Transmission complete status
#define TCS ((C1GSR >> 3) & 1)

// CAN1 transmit
void can1_tx(CAN1 v) {
    C1TID1 = v.id;
    C1TFI1 = v.dlc << 16;

    if (v.rtr == 0) {
        C1TDA1 = v.byteA;
        C1TDB1 = v.byteB;
    } else {
        C1TFI1 |= (1 << 30); // Set RTR bit for remote frame
    }
		
    C1CMR = 1 | (1 << 5);    // Send using TxBuf1

    while (TCS == 0);        // Wait until transmission completes
}
