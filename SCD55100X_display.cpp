#include "SCD55100X_library.h"
#include "font5x5.h"

#include <avr/pgmspace.h>

SCD55100X_display::SCD55100X_display(byte pin_load, byte pin_sdata, byte pin_sdclk){
	_pin_load = pin_load;
	_pin_sdata = pin_sdata;
	_pin_sdclk = pin_sdclk;
}