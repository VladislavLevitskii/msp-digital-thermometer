#pragma once

#include <stdint.h>

extern "C" {
	void init_button();
	bool get_state_button_1();
	void init_clock();
	void init_gpio();
	void init_thermometer();
	void wait_microseconds(int number);
	bool get_one_wire_state();
	void pull_down_one_wire();
	void pull_up_one_wire();
	void init_led();
	void light_on_led();
	void light_off_led();
	void start_timer3_A2(uint16_t max_value);
	void stop_timer3_A2();
	bool get_flag_timer3_A2();
	unsigned int get_value_timer3_A2();
	void enable_global_interrupts();
	void disable_global_interrupts();
}
