#include "pico/stdlib.h"
#include <hardware/gpio.h>
#include "../include/GPIO.hpp"
#include <cstdint>

GPIO::GPIO(std::uint8_t _pin,std::uint8_t _mode){
    gpio_init(_pin);
    pin = _pin;

    if(_mode == GPIO_OUT) gpio_set_dir(pin, true);
    else if(_mode == GPIO_IN) gpio_set_dir(pin, false);

    mode = _mode;
}

void GPIO::high(){
    if(mode == GPIO_OUT) gpio_put(pin, true);
}

void GPIO::low() {
    if(mode == GPIO_OUT) gpio_put(pin, false);
}

bool GPIO::read(){
     if(mode == GPIO_IN) return gpio_get(pin);
     return false;
}