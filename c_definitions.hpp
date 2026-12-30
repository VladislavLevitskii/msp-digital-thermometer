#pragma once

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
}
