#pragma once

#include "c_definitions.hpp"
#include <limits.h>

class Thermometer {
public:

    /*
        Connects the thermometer, sends conversion command, waits and returns measured value.
        Time consuming.
        Lights LED during conversion and communication
        
        @return temperature multiplied by 10000, LONG_MIN when there is no thermometer
    */
    static long get_temp() {
        light_on_led();
        if (!reset_and_detect()) {
            return LONG_MIN;
        }

        send_byte(SKIP_ROM_BYTE); // skip ROM
        send_byte(START_CONVERSION_BYTE); // start conversion

        for (volatile long i = 0; i < 2'000'000; ++i) {}

        if (!reset_and_detect()) {
            return LONG_MIN;
        }
        
        send_byte(SKIP_ROM_BYTE); // skip ROM
        send_byte(SEND_SCRATCHPAD_BYTE); // send scratchpad
        
        volatile int LSB_temp = read_byte();
        volatile int MSB_temp = read_byte();
        
        if (!reset_and_detect()) {
            return LONG_MIN;
        }

        int combined_bytes = (MSB_temp << 8) | LSB_temp;
        int shifted = combined_bytes >> 4; // compiler will optimise that variable away
        long result = (long)shifted; // but also it should execute arithmetic extend
        result *= 10000;
        
        // looks at last 4 bits and adds them to the result
        // documentation says that if the resolution will be smaller these bits will be zero (or some of them)
        // but we can still be sure that these 4 bits are behind a decimal point
        for (int i = 0; i < 4; ++i) {
            if ((combined_bytes >> i) & 1) {
                long difference = (1 << i) * 625;
                result += difference;
            }
        }
        
        light_off_led();
        
        return result;
    }

private:

    static const unsigned int SKIP_ROM_BYTE = 0xCC;
    static const unsigned int SEND_SCRATCHPAD_BYTE = 0xBE;
    static const unsigned int START_CONVERSION_BYTE = 0x44;

    static bool reset_and_detect() {
        pull_down_one_wire();
        wait_microseconds(600);
        pull_up_one_wire();
        wait_microseconds(70);
        bool presence = !get_one_wire_state();
        wait_microseconds(420);
        return presence;
    }

    static void send_byte(int byte) {
        for (int i = 7; i >= 0; --i) {
            if (byte & 0x1) {
                send_1();
            } else {
                send_0();
            }
            byte >>= 1;
        }
    }

    static int read_byte() {
        int result = 0;
        for (int i = 0; i < 8; ++i) {
            if (read_bit()) {
                result |= 1 << i;
            }
        }
        return result;
    }

    static void send_1() {
        pull_down_one_wire();
        pull_up_one_wire();
        wait_microseconds(80);
    }

    static void send_0() {
        pull_down_one_wire();
        wait_microseconds(80);
        pull_up_one_wire();
        wait_microseconds(5);
    }

    static bool read_bit() {
        pull_down_one_wire();
        pull_up_one_wire();
        wait_microseconds(5);
        bool result = get_one_wire_state();
        wait_microseconds(60);
        return result;
    }

};
