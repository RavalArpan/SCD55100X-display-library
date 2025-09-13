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
	 SCD55100X_display(byte pin_load, byte pin_sdclk, byte pin_sdata); //constructor that initilazies the library with correct pin configuration
	 void begin(); // function used in setup() to set all three pin to OUTPUT
	 void lampTest(); // function to verify the working of the display and the helper function _writeByte
	 
	 void clear(); //this will clear the display scree and any data stored in the buffer
	 void brightness(byte level); //7 levels of brightness can be set using this function
	 
	 void displayChar(byte position, char c);
	 void setCursor(byte position);
	 void print(const char str[]);
	 
	 void setDot(byte digit, byte row, byte col, bool on);
	 void update();
	 
	 private:
	 //private variables
	 // variables to hold the values of load, data, and clk pins
	 byte _pin_load;
	 byte _pin_sdata;
	 byte _pin_sdclk;
	 
	 byte _cursor_position;
	 
	 // Internal buffer for manual dot control and scrolling
	 bool _matrix_dots[MAX_DIGITS][MATRIX_ROW][MATRIX_COL];
	 
	 // private helper functions
	 void _writeByte(byte data);
 }