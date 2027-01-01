#include "timer.hpp"

#pragma vector=TIMER3_A0_VECTOR
__interrupt void timer_stopping() {
	_low_power_mode_off_on_exit();
}

void Timer::start(uint16_t max_value) {
	start_timer3_A2(max_value);
	enable_global_interrupts();
}

void Timer::dispose() {
	disable_global_interrupts();
	stop_timer3_A2();
}
