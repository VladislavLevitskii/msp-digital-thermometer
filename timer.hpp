#pragma once

#include <msp430.h>
#include "c_definitions.hpp"

/*
Used for waiting some time in a sleep mode.
*/
class Timer {

public:

    /*
    Start the timer with 0 and when it reaches max_value it triggers 
    interrupt that will awake the CPU.

    Enables global interrupts
    */
    static void start(uint16_t max_value);

    /*
    Disables global interrupts, and disables the timer
    */
    static void dispose();
};
