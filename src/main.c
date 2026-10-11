#include "globaldefs.h"
#include "memory.h"
#include "usart.h"
#include "time.h"
#include "spi.h"
#include "libs/serial.h"

void main() {
    load_SRAM();    // Always first
    init_timer0();
    init_usart0();
    init_spi();
    __asm__ __volatile__("sei" ::: "memory"); // Enable interrupts

    // Set D10 as RESET to Atmega8a
    *DDRB |= bit2;
    *PORTB |= bit2;
    delay(1000);
    *PORTB &= ~bit2;

    // A hello test message
    serialSend("Hello from microcontroller\r\n");

    // Communicate with Atmega8a (Programming enable)
    transmit_spi(0xAC);
    transmit_spi(0x53);
    uint8_t response = transmit_spi(0x00);
    transmit_spi(0x00);

    if(response == 0x53) {
        serialSend("Successful connection!!\r\n");
    } else {
        serialSend("Failure...\r\n");
    }

    while (1) {
        uint8_t wow = wait_receive_usart0();
        transmit_usart0(wow);
    }
}

