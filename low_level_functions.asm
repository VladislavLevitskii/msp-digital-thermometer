; comment

    .cdecls CPP
    %{
        #include <msp430.h>
    %}

    .text

    .def init_button, get_state_button_1
    .def init_clock, init_gpio, init_thermometer
    .def wait_microseconds
    .def get_one_wire_state
    .def pull_down_one_wire
    .def pull_up_one_wire
    .def init_led
    .def light_on_led
    .def light_off_led
    .def start_timer3_A2
    .def stop_timer3_A2
    .def get_flag_timer3_A2
    .def get_value_timer3_A2
    .def enable_global_interrupts
    .def disable_global_interrupts

init_gpio:
    MOV #0xFFFF, &PADIR
    MOV #0xFFFF, &PBDIR

    MOV #0, &PAREN
    MOV #0, &PBREN

    MOV #0, &PAOUT
    MOV #0, &PBOUT

    MOV #0, &PAIES

    MOV #0, &PAIE

    BIC #0x1, &PM5CTL0

    RET

; prepare p2.0 pin for  wire communication
; requires external 4.7 k ohm resistor 
init_thermometer:
    BIC.B #0x1, &P2REN ; disable resistor
    BIC.B #0x1, &P2OUT ; setting P2.0 OUT to low (OUT register should not be changed!)
    BIC.B #0x1, &P2DIR ; setting to input (because we don't wanna send 0)
    RET


; 8 cycles just for call and return 
; every microsecond will add 5 cycles from NOPS, 1 cycle from DEC, 
; JNZ are 2 cycles

; 8 cycles per 1 number in argument
; 0 will overflow

; requires 8 MHz clock
wait_microseconds:
    NOP
    NOP
    NOP
    NOP
    NOP
    DEC R12
    JNZ wait_microseconds
    RET

; takes 12 cycles -> 1.5 microseconds
get_one_wire_state:
    MOV.B &P2IN, R12 ; 3 cycles
    AND.B #0x1, R12 ; 1 cycle
    RET

; takes 12 cycles -> 1.5 microseconds
pull_down_one_wire:
    BIS.B #0x1, &P2DIR ; setting to output direction -> leads to sending 0
    RET

; takes 12 cycles -> 1.5 microseconds
pull_up_one_wire:
    BIC.B #0x1, &P2DIR ; setting to input direction -> leads to sending 1
    RET

; this function is time consuming (around 200 ms)
init_clock: ; setting around 8MHz using FLL
    BIS #0x40, SR ; disable FLL

    BIS #0x10, &CSCTL3 ; setting REFOCLK as reference clock (2**15 Hz) - 0b01
    BIC #0x20, &CSCTL3
    
    CLR &CSCTL0 ; clear CSCTL0

    BIS.B #0x6, &CSCTL1 ; setting 0b011 in DCORSEL (8 MHz)
    BIC.B #0x8, &CSCTL1

    MOV #243, &CSCTL2 ; setting 243 to FLLN -> f_DCOCLKDIV is 7'995'392 Hz
    ; and sets FLLD to 0b000 -> ÷ 1

    NOP
    NOP
    NOP

    BIC #0x40, SR ; enable FLL

init_clock_loop:
    BIT #0x0300, &CSCTL7 ; test FLLUNLOCK to be 0b00 -> FLL is locked
    JNZ init_clock_loop

    RET

init_button:
    BIS.B #0x08, &P2REN ; enable resistors
    BIS.B #0x08, &P2OUT ; enable pull up 
    RET
    
get_state_button_1:
    CLR R12
    MOV.B &P2IN, R12
    AND.B #0x08, R12
    RRAM #0x3, R12 ; shift to the LSb so we can make a bool return value 
    XOR #0x1, R12 ; XOR so 1 means is being clicked
    RET

init_led:
    BIS.B #0x1, &P1DIR
    RET

light_on_led:
    BIS.B #0x1, &P1OUT
    RET

light_off_led:
    BIC.B #0x1, &P1OUT
    RET

enable_global_interrupts:
    NOP
    EINT
    NOP
    RET


disable_global_interrupts:
    NOP
    DINT
    NOP
    RET

; resets Timer 3 in A
; fill unsigned value to CCR0
; compare mode
start_timer3_A2:
    BIS #0x4, &TA3CTL ; TACLR for reset
    MOV R12, &TA3CCR0
    MOV #CCIE, &TA3CCTL0 ; enable compare interrupt
    MOV #0x0110, &TA3CTL ; up mode + ACLK source clock
    RET

stop_timer3_A2:
    MOV #0x0, &TA3CTL ; halt mode
    RET

; return TAIFG
get_flag_timer3_A2:
    MOV &TA3CTL, R12
    AND #0x1, R12
    RET

get_value_timer3_A2:
    MOV &TA3R, R12
    RET
