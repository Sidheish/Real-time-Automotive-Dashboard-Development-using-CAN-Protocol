#include <LPC21xx.H>
//#define SW (IOPIN0>>16&1)
//#define LED (1<<17)
//unsigned int flag;
////unsigned int count;
//extern int c;
void delay_ms(unsigned int ms)
{
	T0PC = 0;
	T0PR = 15000-1;  // for 1sec delay
	T0TC = 0;
	T0TCR = 1;			// start the timer0
	while(T0TC<ms);	// wait for overflow condition
	T0TCR = 0;			// stop the timer

}
void delay_sec(unsigned int sec)
{
	//c++;
	T0PC = 0;
	T0PR = 60000000-1;  // for 1sec delay
	T0TC = 0;
	T0TCR = 1;			// start the timer0
	while(T0TC<sec);		// wait for overflow condition		
	T0TCR = 0;	// stop the timer
	
//	for(int i=0; i<3; i++){
//	IOCLR0 = led;
//		delay_ms(200);
//	IOSET0 = led;
//		delay_ms(200);
//	}


}
