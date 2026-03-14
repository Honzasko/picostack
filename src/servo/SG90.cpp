#include <cstdint>
#include <hardware/gpio.h>
#include <hardware/clocks.h>
#include "hardware/pwm.h"
#include <pico/time.h>
#include <pico/types.h>
#include "../../include/servo/SG90.hpp"
#include "pico/stdlib.h"


SG90::SG90(std::uint8_t pwm){
    currentPos = 90;
    pin = new PWM(pwm,125.0f);
    signal = false;
    pin->setFrequency(50);
    pin->start();
    
}

bool SG90::isMoving(){
    return signal;
}

void SG90::setPos(std::uint8_t pos){
    if(pos > 180) pos = 180;
    
    if(currentPos == pos) return;

    signal = true;
    while (currentPos != pos) {
        if(currentPos < pos){
            currentPos++;
        }
        else currentPos--;
        uint time  = 1000 + (currentPos * 1000 / 180);
        pin->pulse(time);
        sleep_ms(20);

    }
    signal = false;
}



