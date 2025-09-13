#include "SCD55100X_library.h"
#include "font5x5.h"

#include <avr/pgmspace.h>

//this gives user flexibility of using any faverable pins
SCD55100X_display::SCD55100X_display(byte pin_load, byte pin_sdata, byte pin_sdclk){
	_pin_load = pin_load;
	_pin_sdata = pin_sdata;
	_pin_sdclk = pin_sdclk;
}

SCD55100X_display::begin(){
	pinMode(_pin_load, OUTPUT);
	pinMode(_pin_sdata, OUTPUT);
	pinMode(_pin_sdclk, OUTPUT);
}

SCD55100X_display::_writeByte(byte data){
	// pull the load pin to low to write the data
	digitalWrite(_pin_load, LOW);
	
	// using the the shiftout function of Arduino to write data with LSBfirst 
	shiftOut(_pin_sdata, _pin_sdclk, LSBFIRST, data);
	
	digitalWrite(_pin_load, HIGH);
	delayMicroseconds(1); // delay required before next wirte statement
	
}
// sets all the leds to a brightness level of 53% and is cleared by loading another brightness control word
SCD55100X_display::lampTest(){
	_writeByte(0xF8);
	delay(2000);
	_writeByte(0xF0);
}

SCD55100X_display::clear(){
	_writeByte(0xC0);
}

SCD55100X_display::brightness(byte level){
	byte brightness_cmd = 0xF0; //default 100% brightness
	
	switch(level){
		case 0: brightness_cmd = 0xFF; break; //0% brightness
		case 1: brightness_cmd = 0xF6; break; //6.6% brightness
		case 2: brightness_cmd = 0xF5; break; //13% brightness
		case 3: brightness_cmd = 0xF4; break; //20% brightness
		case 4: brightness_cmd = 0xF3; break; //27% brightness
		case 5: brightness_cmd = 0xF2; break; //40% brightness
		case 6: brightness_cmd = 0xF1; break; //53% brightness
		case 7: brightness_cmd = 0xF0; break; //100% brightness
	}
	
	_writeByte(brightness_cmd);
}

//dsiplays a single character at a specific position 
SCD55100X_display::displayChar(byte position, char c){
	if (position >= MATRIX_DIGITS) return;
		
	
	_writeByte(OPCODE_CHAR_ADDR | position);
	
	const byte row_opcode[] = {OPCODE_ROW0, OPCODE_ROW1, OPCODE_ROW2, OPCODE_ROW3, OPCODE_ROW4};
	int font_index = (c - 0x20)*MATRIX_ROW;

	for(int row = 0; row < MATRIX_ROW; row++){
		byte pixel_data = pgm_read_byte_near(Font5x5 + font_index + row);
		
		byte command = row_opcode[row] | (pixel_data & 0x1F);
		_writeByte(command);
	}
}

SCD55100X_display::setCursor(byte position){
	_cursor_position = position;
}

SCD55100X_display::print(const char str[]){
	int len = strlen(str);
	for (int i = 0; i < len; i++){
		char c = str[i];
		if (_cursor_position >= MATRIX_DIGITS) break;
		displayChar(_cursor_position, c);
		_cursor_position++;
	}
}

SCD55100X_display::setDot(byte digit, byte row, byte col, bool on){
	if(digit < MATRIX_DIGITS && row < MATRIX_ROW && col < MATRIX_COL){
		_martix_dots[digit][row][col] = on;
	}
}

SCD55100X_display::update(){
	byte row_opcode[] = {OPCODE_ROW0, OPCODE_ROW1, OPCODE_ROW2, OPCODE_ROW3,OPCODE_ROW4};
	
	for(byte d = 0; d < MATRIX_DIGITS; d++){
		_writeByte(OPCODE_CHAR_ADDR | d);

		for(byte r = 0; r < MATRIX_ROW; r++){
			byte row_data = 0;
			
			for(byte c = 0; c < MATRIX_COL; c++){
				if(_matrix_dots[d][r][c]){
					row_data |= (1 << c);
				}
			}
			_writeByte(row_opcode[r] | row_data);
		}
	}
}