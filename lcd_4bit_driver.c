#include <LPC21xx.H>
#include "headernew.h"
void lcd_init()
 {           
	IODIR1 = 0XFE<<16;	// Setting p1.17 to p 1.23 as output direction
	PINSEL2=0;
	lcd_cmd(0x03);	// Wake up call for lcd
	lcd_cmd(0X02);	// Enable 4 bit mode
	lcd_cmd(0X28);	// Enable 1st and 2nd rows of lcd
	lcd_cmd(0X0E); // enable cursor 
	lcd_cmd(0X01);	// Clear Screen

}
void lcd_cmd(unsigned char cmd)
{
	IOCLR1 = 	0XFE<<16;	// Clear all gpio pins
	IOSET1 = (cmd&0XF0)<<16;	// Higher nibble writing in data pins
	IOCLR1 = 1<<17;	// RS = 0
	IOCLR1 = 1<<18;	// RW = 0
	IOSET1 = 1<<19;	// EN = 1
	delay_ms(2);
	IOCLR1 = 1<<19;	// EN = 0
	
	IOCLR1 = 	0XFE<<16;	// Clear all gpio pins
	IOSET1 = (cmd&0X0F)<<20;	// Lower nibble writing in data pins
	IOCLR1 = 1<<17;	// RS = 0
	IOCLR1 = 1<<18;	// RW = 0
	IOSET1 = 1<<19;	// EN = 1
	delay_ms(2);
	IOCLR1 = 1<<19;	// EN = 0
	

}
void lcd_data(unsigned char data)
{
	IOCLR1 = 	0XFE<<16;	// Clear all gpio pins
	IOSET1 = (data&0XF0)<<16;	// Higher nibble writing in data pins
	IOSET1 = 1<<17;	// RS = 1
	IOCLR1 = 1<<18;	// RW = 0
	IOSET1 = 1<<19;	// EN = 1
	delay_ms(2);
	IOCLR1 = 1<<19;	// EN = 0
	
	IOCLR1 = 	0XFE<<16;	// Clear all gpio pins
	IOSET1 = (data&0X0F)<<20;	// Lower nibble writing in data pins
	IOSET1 = 1<<17;	// RS = 1
	IOCLR1 = 1<<18;	// RW = 0
	IOSET1 = 1<<19;	// EN = 1
	delay_ms(2);
	IOCLR1 = 1<<19;	// EN = 0
	

}
void lcd_string(char *p)
{
	while(*p)
	{
		lcd_data(*p);
		p++;
	}
}
void lcd_integer(int num)
{
	int a[10],i;
	if(num==0)
	{
		lcd_data('0');
	}
	if(num<0)
	{
		lcd_data('-');
		num = -num;
	}
	i=0;
	while(num>0)
	{
		a[i] = num%10+48;
		num = num/10;
		i++;
	}
	
	for(i=i-1; i>=0; i--)
	{
		lcd_data(a[i]);
	}

}
/*void lcd_float(float num)
{
	int n1,n2;
	n1 = (int)num;
	n2 = 
	int a[10];
	int i;
	if(n==0)
	{
		lcd_data('0');
	}
	if(n<0)
	{
		lcd_data('-');
		n = -n;
	}
	i=0;
	while(i!= '.' && n>0)
	{
		a[i]= n%10+48;
		n = n/10;
		i++;
	}
	lcd_data('.');
	i++;
	while(n>0)
	{
		a[i] = n%1+48;
		n = n/10;
		i++;
	}
	for(i =i-1; i>=0; i++)
	{
		lcd_data(a[i]);
	}

}*/
void lcd_cgram()
{
		unsigned char a[] = {0X00, 0X0A,0X1F, 0X1F, 0X0E,0X04, 0X00, 0X00};
		lcd_cmd(0X40);
		for(int i=0; i<8; i++)
		{
			lcd_data(a[i]);
		}

}
