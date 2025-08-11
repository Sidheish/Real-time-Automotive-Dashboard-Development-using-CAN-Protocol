/*can1_driver.c*/
#include <LPC21xx.H>
#include "header.h"
#define LED1 (1<<17)
#define LED2 (1<<18)
#define LED3 (1<<19)

extern CAN1 r1;
extern unsigned int flag;
unsigned int *ptr=(unsigned int*)0xE0038000;
void can1_init(void){
	PINSEL1|=0x40000;//P0.25-->RD1
	VPBDIV=1;//PCLK==60MHz
	C1MOD=0x1;//Select reset mode
	C1BTR=0x001C001D;//125Kbps baudrate
	
	/*AF setting for INI testing*/
	ptr[0]=0x22012202;//ID 0x201 & 0x202
	ptr[1]=0x22032100;//ID 0x203 & 0x100
	ptr[2]=0x20332000;//ID 0x055

	/*AF setting for embC testing*/
	/*ptr[0]=0x02010202;//ID 0X201 & 0X202
		ptr[1]=0x02030100;//ID 0X203& 0X100
		ptr[2]=0x00330000;//ID 0X055
	*/
	SFF_sa=0;
	SFF_GRP_sa=0xC;
	EFF_sa=0xC;
	EFF_GRP_sa=0xC;
	ENDofTable=0x0C;
	AFMR=0x2;//Enable AF sertings
	C1MOD=0x0;//1Release reset mode
}
void CAN1_Rx_Handler(void) __irq{
	r1.id=C1RID;
	r1.dlc=(C1RFS>>16)&0xF;//extract dlc
	r1.rtr=(C1RFS>>30)&1;//extract rtr
	if(r1.rtr==0){//if data-frame
		r1.byteA=C1RDA;
		r1.byteB=C1RDB;
	}
	C1CMR=(1<<2);//*	
	flag=1;
  VICVectAddr=0;
}

//void timer0_handler(void) __irq{
//	if(left_blink){
//		if(IOPIN0 & LED3){
//			IOCLR0 = LED3;
//			lcd_cmd(0X80);
//			lcd_cgram1();
//			lcd_data(0);
//		}										
//		else{
//			IOSET0 = LED3;
//		}
//	
//	}
//	if(right_blink){
//	
//		if(IOPIN0 & LED2){
//			IOCLR0 = LED2;
//			lcd_cgram2();
//			lcd_data(1);
//		}
//		else
//			IOSET0 = LED2;
//		
//	}
//	
//	T0IR = 1<<0;			// Clear interrupt flag
//	VICVectAddr = 0;
//}

//void config_vic_for_timer(void){
//	VICIntSelect = 0; 
//	VICVectAddr0=(unsigned int)timer0_handler;
//	VICVectCntl0 = 4 | (1<<5);//Assign CAN1 Rx intr to slot1
//	VICIntEnable|=(1<<4);//En CAN1 Rx Intr in VIC peripheral
//	
//}

//void timer0_init(void){
//		
//	T0PC = 0;
//	T0PR = 15000-1;		// 60000 = 1ms tick
//	T0MR0 = 500;  // 1000ms = 1sec
//	T0MCR = 3; //Interrupt and reset on MR0
//	T0TCR = 1;

//}

void config_vic_for_can1(void){
	VICVectAddr5=(unsigned int)CAN1_Rx_Handler;
	VICVectCntl5=26|(1<<5);//Assign CAN1 Rx intr to slot1
	VICIntEnable|=(1<<26);//En CAN1 Rx Intr in VIC peripheral
	C1IER=1;//En CAN1 Rx intr in CAN1 Peri	
}

//void can1_init(void){
//	VPBDIV=1;
//	PINSEL1|=0x40000;
//	C1MOD=0x1;//reset mode
//	AFMR=2;//accept all incoming msgs
//	C1BTR=0x001C001D;//125Kbps baudrate
//	C1MOD=0;//release reset mode
//}

//#define RBS (C1GSR&1)
//void can1_rx(CAN1 *ptr){
//	while(RBS==0);//waiting for DF /RF to receive
//	ptr->id=C1RID;
//	ptr->dlc=(C1RFS>>16)&0xF;//extract dlc
//	ptr->rtr=(C1RFS>>30)&1;//extract rtr
//	if(ptr->rtr==0){//if data-frame
//		ptr->byteA=C1RDA;
//		ptr->byteB=C1RDB;
//	}
//	C1CMR=(1<<2);//*release rxbuf	
//}

//#define TCS ((C1GSR>>3)&1)
//void can1_tx(CAN1 v){
//	C1TID1=v.id;//set identifier
//	C1TFI1=v.dlc<<16;//set DLC=8,RTR=0,FF=0
//	if(v.rtr==0){//if data-frame
//		C1TDA1=v.byteA;
//		C1TDB1=v.byteB;
//	}	
//	else//if remoteframe
//		C1TFI1|=(1<<30);//rtr=1
//	C1CMR=1|(1<<5);//Select Txbuf1 & start xmission
//	while(TCS==0);
//}

void display_speed(unsigned char speed){
	
  lcd_cmd(0XC0);
	unsigned int kmph = (speed*180)/255;
	lcd_string("S1:");
	lcd_data((kmph/100)+48);
	lcd_data(((kmph/10)%10)+48);
	lcd_data(kmph%10+48);
	lcd_string("Kmph");

}
void display_temp(unsigned char temp){

	lcd_cmd(0XC8);
	lcd_string("ET=");
	lcd_data((temp/100)+48);
	lcd_data(((temp/10)%10)+48);
	lcd_data(temp%10+48);
	lcd_cmd(0XDF); // Degree symbol
	lcd_string("C");

}




