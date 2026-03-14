#include "../include/TM1637.hpp"
#include "core.hpp"
#include <cstdint>
#include <pico/stdlib.h>
#include <pico/types.h>

const uint8_t DIGITS[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

TM1637::TM1637(uint8_t _CLK, uint8_t _DIO) {
    if(!Core::reservePin(_CLK) & !Core::reservePin(_DIO)) return;

    CLK = _CLK % 30;
    DIO = _DIO % 30;
    gpio_init(CLK);
    gpio_init(DIO);
    gpio_set_dir(CLK, GPIO_OUT);
    gpio_set_dir(DIO, GPIO_OUT);
  
    gpio_put(CLK, true);
    gpio_put(DIO, true);

    init = true;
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

void TM1637::setDigits(uint8_t a, uint8_t b, uint8_t c, uint8_t d,bool dots) {
    if(!init) return;
    start();
    writeByte(0x40);
    stop();

    start();    
    writeByte(0xC0);
    writeByte(DIGITS[a % 10]);
    if(dots){
        writeByte(DIGITS[b % 10] | 0x80);
    }
    else writeByte(DIGITS[b % 10]);
    writeByte(DIGITS[c % 10]);
    writeByte(DIGITS[d % 10]);
    stop();

    start();
    writeByte(0x8F); 
    stop();
}

void TM1637::splitNum(uint num, std::uint8_t* data) {
    data[1] = num  % 10;
    data[0] = (num / 10) % 10;
}


void TM1637::displayMinutesSeconds(TIME time){
      if(!init) return;
      uint8_t minutes[2] = {0,0};
      splitNum(time.minutes, &minutes[0]);
      uint8_t seconds[2] = {0,0};
      splitNum(time.seconds, &seconds[0]);  

      setDigits(minutes[0], minutes[1], seconds[0], seconds[1], true);

}

