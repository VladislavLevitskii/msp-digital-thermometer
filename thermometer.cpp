#pragma once

#include "c_definitions.hpp"
#include <limits.h>
#include "timer.hpp"

class Thermometer {
public:

    enum class RESOLUTION {
        BIT_9,
        BIT_10,
        BIT_11,
        BIT_12
    };

    /*
        Set the resolution of the thermometer

        Return true if successfull, return false otherwise
    */
    static bool set_resolution(RESOLUTION res) {
        if (!reset_and_detect()) {
            return false;
        }

        send_byte(SKIP_ROM_BYTE); // skip ROM
        send_byte(WRITE_SCRATCHPAD_BYTE); // write scratchpad

        send_byte(0x0); // USER BYTE 1
        send_byte(0x0); // USER BYTE 2
        send_byte(((int)res) << 5);

        if (!reset_and_detect()) {
            return false;
        }

        return true;
    }

    /*
        Connects the thermometer, sends conversion command, waits and returns measured value.
        Can be time consuming.
        Lights LED during conversion and communication
        
        @return temperature multiplied by 10000, LONG_MIN when there is no thermometer
    */
    static long get_temp() {
        light_on_led();

        // ===== READING THE RESOLUTION ======

        if (!reset_and_detect()) {
            return LONG_MIN;
        }

        RESOLUTION res = get_resolution();

        // ======== START CONVERSION ==============

        if (!reset_and_detect()) {
            return LONG_MIN;
        }

        send_byte(SKIP_ROM_BYTE); // skip ROM
        send_byte(START_CONVERSION_BYTE); // start conversion

        if (!reset_and_detect()) {
            return LONG_MIN;
        }

        // =============== WAITING ==============

        int conversion_microseconds_wait_value = conversion_time_us(res);
        
        start_timer3_A2(conversion_microseconds_wait_value);
        timer_stopped = false;
        enable_global_interrupts();
        while (!timer_stopped) {}
        disable_global_interrupts();
        stop_timer3_A2();

        // ================== READING THE TEMPERATURE ===============

        if (!reset_and_detect()) {
            return LONG_MIN;
        }
        
        send_byte(SKIP_ROM_BYTE); // skip ROM
        send_byte(READ_SCRATCHPAD_BYTE); // send scratchpad
        
        int LSB_temp = read_byte();
        int MSB_temp = read_byte();
        
        if (!reset_and_detect()) {
            return LONG_MIN;
        }
        
        light_off_led();
        
        return transform_temp(LSB_temp, MSB_temp);
    }

private:
    static const unsigned int SKIP_ROM_BYTE = 0xCC;
    static const unsigned int READ_SCRATCHPAD_BYTE = 0xBE;
    static const unsigned int WRITE_SCRATCHPAD_BYTE = 0x4E;
    static const unsigned int START_CONVERSION_BYTE = 0x44;
    static const unsigned int CONVERSION_UNIT_US = 3072;

    static RESOLUTION get_resolution() {
        send_byte(SKIP_ROM_BYTE); // skip ROM
        send_byte(READ_SCRATCHPAD_BYTE); // send scratchpad
        
        read_byte();
        read_byte();
        read_byte();
        read_byte();
        
        int config = read_byte();
        return (RESOLUTION)((config >> 5) & 0b11);
    }

    static int conversion_time_us(RESOLUTION res) {
        if (res == RESOLUTION::BIT_9) {
            return CONVERSION_UNIT_US;
        } else if (res == RESOLUTION::BIT_10) {
            return CONVERSION_UNIT_US * 2;
        } else if (res == RESOLUTION::BIT_11) {
            return CONVERSION_UNIT_US * 4;
        } else {
            return CONVERSION_UNIT_US * 8;
        }
    }

    static long transform_temp(int LSB_temp, int MSB_temp) {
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
        return result;
    }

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
