#pragma once

#include "c_definitions.hpp"

class Thermometer {
public:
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

private:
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
