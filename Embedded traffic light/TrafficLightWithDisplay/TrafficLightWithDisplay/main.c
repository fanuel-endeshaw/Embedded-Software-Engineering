#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdbool.h>

const uint8_t seven_seg_codes[] = {
	0b11000000, 
	0b11111001, 
	0b10100100, 
	0b10110000, 
	0b10011001, 
	0b10010010, 
	0b10000010, 
	0b11111000, 
	0b10000000, 	
	0b10010000  
};


int first_num(int digit){
	return digit/10;
}
int second_num(int digit){
	return digit%10;
}
////////////////////////
void I2C_Init() {
	TWBR = 0x20; 
}

void I2C_Start() {
	TWCR = (1<<TWINT)|(1<<TWSTA)|(1<<TWEN);
	while(!(TWCR & (1<<TWINT)));
}

void I2C_Stop() {
	TWCR = (1<<TWINT)|(1<<TWSTO)|(1<<TWEN);
}

void I2C_Write(unsigned char data) {
	TWDR = data;
	TWCR = (1<<TWINT)|(1<<TWEN);
	while(!(TWCR & (1<<TWINT)));
}

unsigned char I2C_Read(unsigned char ack) {
	TWCR = (1<<TWINT)|(1<<TWEN)|(ack<<TWEA);
	while(!(TWCR & (1<<TWINT)));
	return TWDR;
}

// Convert BCD (RTC format) to Decimal
unsigned char bcd_to_decimal(unsigned char bcd) {
	return ((bcd >> 4) * 10) + (bcd & 0x0F);
}
////////////////////////
int main(void) {
	
	DDRC = 0xFF;
	DDRD = 0xFF;
	DDRA = 0xFF;
	DDRB = 0xFF;
	// initial statee
	PORTC = 0x00;
	PORTD = 0x00;
	PORTB = 0x00;
	PORTA = 0x00;
	
	///////////////
	I2C_Init();
	unsigned char hour, min;
	///////////////

	while (1) {
		//	int counter=30;
		int north_green=10;
		int east_red=10;
		int south_red=20;
		int west_red=30;
		bool n_red=false;
		bool e_red=true;
		bool s_red=true;
		bool w_red=true;
		bool first_stage=true;
		bool night=false;
		//////////////////
		I2C_Start();
		I2C_Write(0xD0); 
		I2C_Write(0x00); 
		I2C_Start();     
		I2C_Write(0xD1); 
		
		(void)I2C_Read(1);      
		min = bcd_to_decimal(I2C_Read(1));
		hour = bcd_to_decimal(I2C_Read(0));
		I2C_Stop();
		/////////////////
		
		if((hour>=11)&&(hour<18)){
			//18 = 11 oclock eth
			//11= 4oclock eth
			night=true;
		}
		
		/////////////////
		while(1){
			if(night){
				first_stage=true;
				PORTA=0b10010010;
				PORTC=0b00010000;
				_delay_ms(600);
				PORTA=0b00000000;
				PORTC=0b00000000;
				_delay_ms(400);
				
			}
			
			else{
				
				if(first_stage){
					PORTA=0b00100001;
					PORTC=0b00100100;
					north_green=10;
					east_red=10;
					south_red=20;
					west_red=30;
					n_red=false;
					e_red=true;
					s_red=true;
					w_red=true;
					first_stage=false;
					
				}
				/// north green
				if(!n_red&&north_green<6){
					first_stage=false;
					PORTA=0b00100010;
					PORTC=0b00100100;
					if(north_green==0){
						PORTA=0b01100100;
						PORTC=0b00100000;
						n_red=true;
						e_red=false;
						north_green=30;
						east_red=10;
					}
				}
				///////////////east green
				else if(!e_red&&east_red<6){
					PORTA=0b10100100;
					PORTC=0b00100000;
					if(east_red==0){
						PORTA=0b00100100;
						PORTC=0b00001100;
						s_red=false;
						e_red=true;
						
						east_red=30;
						south_red=10;
					}
				}
				////////////////////////////// south
				else if(!s_red&&south_red<6){
					PORTA=0b00100100;
					PORTC=0b00010100;
					if(south_red==0){
						PORTA=0b00001100;
						PORTC=0b00100100;
						s_red=true;
						w_red=false;
						
						west_red=10;
						south_red=30;
					}
				}
				/////////////////////////////////// west
				else if(!w_red&&west_red<6){
					PORTA=0b00010100;
					PORTC=0b0100100;
					if(west_red==0){
						PORTA=0b00100001;
						PORTC=0b00100100;
						w_red=true;
						n_red=false;
						
						west_red=30;
						north_green=10;
					}
				}
				//////////////////////////
				
				
				
				
				
				for (int i = 0; i < 42; i++) {
					
					PORTD = 0x00;
					///////////////	/////////////                north
					PORTB = seven_seg_codes[first_num(north_green)];
					PORTD = 0b00000001;
					_delay_ms(3);
					PORTD =  0b00000000;
					PORTB=seven_seg_codes[second_num(north_green)];
					PORTD = 0b00000010;
					_delay_ms(3);
					
					
					///////////////////                   east
					PORTD =  0b00000000;
					PORTB = seven_seg_codes[first_num(east_red)];
					PORTD = 0b00000100;
					_delay_ms(3);
					PORTD =  0b00000000;
					PORTB=seven_seg_codes[second_num(east_red)];
					PORTD = 0b00001000;
					_delay_ms(3);
					///////////////////////////   south
					PORTD =  0b00000000;
					PORTB = seven_seg_codes[first_num(south_red)];
					PORTD = 0b00010000;
					_delay_ms(3);
					PORTD =  0b00000000;
					PORTB=seven_seg_codes[second_num(south_red)];
					PORTD = 0b00100000;
					_delay_ms(3);
					//////////////////////////////      west
					PORTD =  0b00000000;
					PORTB = seven_seg_codes[first_num(west_red)];
					PORTD = 0b01000000;
					_delay_ms(3);
					PORTD =  0b00000000;
					PORTB=seven_seg_codes[second_num(west_red)];
					PORTD = 0b10000000;
					_delay_ms(3);
					
					
				}
				
				
				north_green--;
				east_red--;
				south_red--;
				west_red--;
			}
		}
	}
	return 0;
}