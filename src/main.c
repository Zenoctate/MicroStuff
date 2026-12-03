#include "globaldefs.h"
#include "memory.h"
#include "usart.h"
#include "time.h"
#include "spi.h"
#include "i2c.h"
#include "libs/serial.h"
#include "component/oled_i2c.h"

#define OLED_ADDR 0x78 // (0x3C << 1) write bit added
#define PAGE 2
#define COL 64

uint8_t oled_cmd[] = {
    OLED_ADDR,
    0x00,
    0xAE,
    0xD5, 0x80,
    0xA8, 31, // (uint8_t)(OLED_HEIGHT - 1),
    0xD3, 0x00,
    0x40,
    0x8D, 0x14,
    0x20, 0x02,
    0xA1,
    0xC8,
    0xDA, 0x02, // (uint8_t)(OLED_HEIGHT == 32 ? 0x02 : 0x12),
    0x81, 0x8F,
    0xD9, 0xF1,
    0xDB, 0x40,
    0xA4,
    0xA6
};

uint8_t oled_on[] = {
    OLED_ADDR,
    0x00,
    0xAF
};

uint8_t oled_addr[] = {
    OLED_ADDR,
    0x00,
    (uint8_t)(0xB0 | PAGE),
    (uint8_t)(COL & 0x0F),
    (uint8_t)(0x10 | (COL >> 4))
};

uint8_t oled_buf[] = {
    OLED_ADDR,
    0x40,
    0xff, 0x01, 0x01, 0xff
};

void main() {
    load_SRAM();    // Always first
    init_timer0();
    init_usart0();
    // init_spi();
    init_i2c();
    __asm__ __volatile__("sei" ::: "memory"); // Enable interrupts

    // // Set D10 as RESET to Atmega8a
    // *DDRB |= bit2;
    // *PORTB |= bit2;
    // delay(1000);
    // *PORTB &= ~bit2;

    // A hello test message
    serialSend("Hello from microcontroller\r\n");

    // // Communicate with Atmega8a (Programming enable)
    // transmit_spi(0xAC);
    // transmit_spi(0x53);
    // uint8_t response = transmit_spi(0x00);
    // transmit_spi(0x00);

    // if(response == 0x53) {
    //     serialSend("Successful connection!!\r\n");
    // } else {
    //     serialSend("Failure...\r\n");
    // }

    oled_send(oled_cmd, sizeof(oled_cmd));
    oled_send(oled_on, sizeof(oled_on));
    oled_send(oled_addr, sizeof(oled_addr));
    oled_send(oled_buf, sizeof(oled_buf));

    while (1) {
        uint8_t wow = wait_receive_usart0();
        transmit_usart0(wow);
    }
}

