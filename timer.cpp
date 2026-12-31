#include "timer.hpp"

volatile bool timer_stopped = false;

#pragma vector=TIMER3_A0_VECTOR
__interrupt void timer_stopping() {
	timer_stopped = true;
}
