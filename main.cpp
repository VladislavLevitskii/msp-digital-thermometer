#pragma once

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

	Thermometer::set_resolution(Thermometer::RESOLUTION::BIT_12);

	while (1) {
		disable_global_interrupts();
		volatile long temp = Thermometer::get_temp();
		enable_global_interrupts();
	}

}
