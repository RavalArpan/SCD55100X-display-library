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