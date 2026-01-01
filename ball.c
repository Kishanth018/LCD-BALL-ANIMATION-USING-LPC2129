#include<lpc21xx.h>
#include"lcd_header.h"
void cgram_write(void);
unsigned char cgram_lut[]={0x06,0x09,0x09,0x06,0x00,0x00,0x00,0x00,
													 0x00,0x00,0x00,0x06,0x09,0x09,0x0f,0x00};

int main()
{
	unsigned char j,i=0,k=0,symbol=0;
	LCD_INIT();
	cgram_write();
	while(1)
		{
			for(j=0;j<16;j++)
			{
				if(j%2==0)
				{
					LCD_CMD(0x80+i);
					i=i+2;             //used to skip 1 address
				}
				else
				{
					LCD_CMD(0xc1+k);
					k=k+2;             //used to skip 1 address
				}
				
				LCD_DATA(symbol++);      //lcd_data(0),lcd_data(1)used for 2 symbol we have two different symbols 
				delay_millisecond(300);
				LCD_CMD(0x01);         //used to clear the address after symbol appear on the address
				if(symbol==2)          
					symbol=0;			
			}
			i=0,k=0; //reset i and k for continous animation
	}
}
void cgram_write(void)
{
	unsigned char i;
	LCD_CMD(0x40);
	for(i=0;i<16;i++)
	{
		LCD_DATA(cgram_lut[i]);
	}
}

