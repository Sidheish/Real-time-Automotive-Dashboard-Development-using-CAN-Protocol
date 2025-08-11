#include <LPC21xx.H>
void adc_init(void){
PINSEL1 |= 0X15400000;
	ADCR |= 0X00200400;
	
}
#define DONE ((ADDR>>31)&1)
unsigned int adc_read(int ch_num){
unsigned int result = 0;
	ADCR |= (1<<ch_num);	//Select channel number
	ADCR |= 1<<24; // Start the ADC
	while(DONE ==0); // loop runs until DONE bit becomes 1
	ADCR ^= (1<<24);			// stop ADC
		ADCR ^= (1<<ch_num);  		// Disselect ADC channel
	result = ADDR>>6&0x3FF;		// extract 10 bit ADC result 
	return result;		
}
