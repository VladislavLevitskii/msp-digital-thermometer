#include <msp430.h> 
#include "thermometer.cpp"

#include "c_definitions.hpp"

inline void setup() {
	PM5CTL0 = PM5CTL0 & (0xFFFE);
	WDTCTL = WDTPW | WDTHOLD;	// stop watchdog timer

	init_gpio();
	init_button();
	init_clock();
	init_thermometer();
	init_led();
	return;
}

void main()
{
	setup();

	if (Thermometer::reset_and_detect()) {
		light_on_led();
	}

	Thermometer::send_byte(0xCC); // skip ROM
	Thermometer::send_byte(0x44); // start conversion

	for (volatile long i = 0; i < 2'000'000; ++i) {}

	Thermometer::reset_and_detect();
	Thermometer::send_byte(0xCC); // skip ROM
	Thermometer::send_byte(0xBE); // send scratchpad
	
	volatile int LSB_temp = Thermometer::read_byte();
	volatile int MSB_temp = Thermometer::read_byte();
	
	Thermometer::reset_and_detect();
	
	volatile int temp = (MSB_temp << 8) | LSB_temp;

	while (1) {
	}

}
