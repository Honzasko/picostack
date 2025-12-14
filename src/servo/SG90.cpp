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
    pin = pwm;
    signal = false;
    gpio_set_function(pin, GPIO_FUNC_PWM);
    uint slice = pwm_gpio_to_slice_num(pin);

    pwm_config config =  pwm_get_default_config();
    pwm_config_set_clkdiv(&config,125.0f);
    pwm_config_set_wrap(&config, 20000);
    pwm_init(slice, &config, true);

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
        pwm_set_gpio_level(pin, time);
        sleep_ms(10);

    }
    signal = false;
}



