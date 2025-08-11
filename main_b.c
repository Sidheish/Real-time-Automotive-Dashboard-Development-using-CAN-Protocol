#include <LPC21xx.H>
#include "header.h"

#define LED1 (1<<17) // Headlight
#define LED2 (1<<18) // Right Indicator
#define LED3 (1<<19) // Left Indicator

CAN1 r1;
unsigned int flag = 0;
unsigned int right_blink = 0, left_blink = 0;


int main() {
    can1_init();               // Initialize CAN
    lcd_init();                // Initialize LCD
    config_vic_for_can1();     // Enable CAN interrupt

    IODIR0 |= (LED1 | LED2 | LED3);   // Set pins as output
    IOSET0 |= LED1 | LED2 | LED3;     // Initially turn OFF LEDs

    //lcd_cmd(0x80);
    //lcd_string("Node B");

    while (1) {
        // Process received CAN message
        if (flag == 1) {
            flag = 0;

            if (r1.rtr == 0) {
                switch (r1.id) {
                    case 0x055: // Speed
                        display_speed((unsigned char)r1.byteA & 0xFF);
                        break;

                    case 0x100: // Temperature
                        display_temp((unsigned char)r1.byteA & 0xFF);
                        break;

                    case 0x201: // Headlight
                        if ((r1.byteA & 0xFF) == 0x10) {
                            IOCLR0 = LED1; // Turn ON
                            lcd_cmd(0x89);
                            lcd_string("*");
                        } else if ((r1.byteA & 0xFF) == 0x11) {
                            IOSET0 = LED1; // Turn OFF
                        }
                        break;

                    case 0x202: // Right Indicator
                        if ((r1.byteA & 0xFF) == 0x12) {
                            right_blink = 1;
                        } else if ((r1.byteA & 0xFF) == 0x13) {
                            right_blink = 0;
                            IOSET0 = LED2; //Ensure OFF
                        }
                        break;

                    case 0x203: // Left Indicator
                        if ((r1.byteA & 0xFF) == 0x14) {
                            left_blink = 1;
                        } else if ((r1.byteA & 0xFF) == 0x15) {
                            left_blink = 0;
                            IOSET0 = LED3; // Ensure OFF
                        }
                        break;
                }
            }
        }

        // Left Indicator Blinking Logic
        if (left_blink) {
            IOCLR0 = LED3; // Turn ON
            lcd_cmd(0x8F);
            lcd_cgram2();
            lcd_data(1);
            delay_ms(100);
            IOSET0 = LED3; // Turn OFF
            delay_ms(100);
        }

        // Right Indicator Blinking Logic
        if (right_blink) {
            IOCLR0 = LED2; // Turn ON
            lcd_cmd(0x80);
            lcd_cgram1();
            lcd_data(0);
            delay_ms(100);
            IOSET0 = LED2; // Turn OFF
            delay_ms(100);
        }
    }
}
