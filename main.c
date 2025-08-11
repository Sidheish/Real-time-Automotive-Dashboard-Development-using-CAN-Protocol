/*main.c*/
#include <LPC21xx.H>
#include "header.h"

#define SW1 ((IOPIN0 >> 14) & 1)   // Headlight
#define SW2 ((IOPIN0 >> 15) & 1)   // Right Indicator
#define SW3 ((IOPIN0 >> 16) & 1)   // Left Indicator
#define POT 0
#define TEMP 1

CAN1 v1;
unsigned int speed_flag = 0, temp_flag = 0;

int main() {
    unsigned int flag1 = 0, flag2 = 0, flag3 = 0;
    unsigned int speed_adc = 0, temp_adc = 0;

    // debounce locks
    unsigned char sw1_lock = 0, sw2_lock = 0, sw3_lock = 0;

    //VPBDIV = 1;
    can1_init();
    adc_init();
    timer0_init();
    config_vic_for_timer();

    v1.rtr = 0;
    v1.dlc = 1;

    while (1) {
        // Headlight
        if (SW1 == 0 && sw1_lock == 0) {
            sw1_lock = 1;
            flag1 ^= 1;
            v1.id = 0x201;
            //v1.byteA = (flag1) ? 0x10 : 0x11;
							if(flag1)
								v1.byteA = 0X10;
							else	
								v1.byteA = 0X11;
					can1_tx(v1);
        }
        if (SW1 == 1) 
				sw1_lock = 0;

        // Right indicator toggle
        if (SW2 == 0 && sw2_lock == 0) {
            sw2_lock = 1;
            flag2 ^= 1;
            v1.id = 0x202;
            //v1.byteA = (flag2) ? 0x12 : 0x13;
					if(flag2)
						v1.byteA = 0X12;
						else
							v1.byteA = 0X13;
            can1_tx(v1);
        }
        if (SW2 == 1) 
				sw2_lock = 0;

        // Left indicator 
        if (SW3 == 0 && sw3_lock == 0) {
            sw3_lock = 1;
            flag3 ^= 1;
            v1.id = 0x203;
            //v1.byteA = (flag3) ? 0x14 : 0x15;
						if(flag3)
							v1.byteA = 0X14;
						else
							v1.byteB = 0X15;
						
            can1_tx(v1);
        }
        if (SW3 == 1)
					sw3_lock = 0;

        // Speed ADC transmission every 1s
        if (speed_flag) {
            speed_flag = 0;
            speed_adc = adc_read(POT);
            v1.id = 0x055;
            v1.byteA = speed_adc & 0xFF;
            can1_tx(v1);
        }

        // Temperature ADC transmission every 5s
        if (temp_flag) {
            temp_flag = 0;
            temp_adc = adc_read(TEMP);
            v1.id = 0x100;
            v1.byteA = temp_adc & 0xFF;
            can1_tx(v1);
        }
    }
}
