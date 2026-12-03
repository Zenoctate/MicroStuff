#include "component/oled_i2c.h"
#include "libs/serial.h"

uint8_t oled_send(uint8_t *command, uint8_t length) {
    if(start_i2c()) { return 1; }

    for(uint8_t i = 0; i < length; i++) {
        if(write_i2c(*command)) { return 2; }
        command++;
    }

    if(stop_i2c()) { return 3; }
    return 0;
}