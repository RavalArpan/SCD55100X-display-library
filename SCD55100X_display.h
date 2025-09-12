#ifndef SCD55100X_DISPLAY_H
#define SCD55100X_DISPLAY_H

#define MAX_DIGITS 10
#define MATRIX_ROW 5
#define MATRIX_COL 5

#define OPCODE_CHAR_ADDR B10100000
#define OPCODE_ROW0 B00000000
#define OPCODE_ROW1 B00100000
#define OPCODE_ROW2 B01000000
#define OPCODE_ROW3 B01100000
#define OPCODE_ROW4 B10000000

#include <Arduino.h>
 
 class SCD55100X_display{
	 public:
	 SCD55100X_display(byte pin_load, byte pin_sdclk, byte pin_sdata);
	 
	 private:
	 byte _pin_load;
	 byte _pin_sdata;
	 byte _pin_sdclk;
	 
 }