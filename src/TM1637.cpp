#include "../include/TM1637.hpp"
#include "pico/stdlib.h"
#include <hardware/gpio.h>

const uint8_t DIGITS[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

TM1637::TM1637(uint8_t _CLK, uint8_t _DIO) {
    CLK = _CLK;
    DIO = _DIO;
    gpio_init(CLK);
    gpio_init(DIO);
    gpio_set_dir(CLK, GPIO_OUT);
    gpio_set_dir(DIO, GPIO_OUT);
  
    gpio_put(CLK, true);
    gpio_put(DIO, true);
}

void TM1637::start() {
    gpio_put(DIO, true);
    gpio_put(CLK, true);
    sleep_us(50);
    gpio_put(DIO, false);
    sleep_us(50);
    gpio_put(CLK, false);
}

void TM1637::stop() {
    gpio_put(CLK, false);
    gpio_put(DIO, false);
    sleep_us(50);
    gpio_put(CLK, true);
    sleep_us(50);
    gpio_put(DIO, true);
    sleep_us(50);
}

bool TM1637::waitAck() {
    gpio_put(CLK, false);
    sleep_us(50);
    
    gpio_set_dir(DIO, GPIO_IN);
    sleep_us(50);
    
    gpio_put(CLK, true);
    sleep_us(50);
    bool ack = !gpio_get(DIO);
    
    gpio_put(CLK, false);
    sleep_us(50);
    
    gpio_set_dir(DIO, GPIO_OUT);
    return ack;
}

void TM1637::writeByte(uint8_t byte) {
    for (int i = 0; i < 8; i++) {
        gpio_put(CLK, false);
        sleep_us(50);
        
        gpio_put(DIO, (byte & 0x01)); 
        sleep_us(50);
        
        gpio_put(CLK, true);
        sleep_us(50);
        
        byte = byte >> 1; 
    }
    waitAck();
}

void TM1637::setDigits(uint8_t a, uint8_t b, uint8_t c, uint8_t d) {
    start();
    writeByte(0x40);
    stop();

    start();    
    writeByte(0xC0);
    writeByte(DIGITS[a % 10]);
    writeByte(DIGITS[b % 10] | 0x80);
    writeByte(DIGITS[c % 10]);
    writeByte(DIGITS[d % 10]);
    stop();

    start();
    writeByte(0x8F); 
    stop();
}