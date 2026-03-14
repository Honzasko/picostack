#include "pico/stdlib.h"
#include <hardware/gpio.h>
#include "../include/GPIO.hpp"
#include <cstdint>
#include "core.hpp"

GPIO::GPIO(std::uint8_t _pin,std::uint8_t _mode){
    if(!Core::reservePin(_pin)) return;

    pin = _pin % 30;
    gpio_init(pin);

    if(_mode == GPIO_OUT) gpio_set_dir(pin, true);
    else if(_mode == GPIO_IN) gpio_set_dir(pin, false);

    mode = _mode;
    init = true;
}

void GPIO::high(){
    if(!init)  return;
    if(mode == GPIO_OUT) gpio_put(pin, true);
}

void GPIO::low() {
    if(!init)  return;
    if(mode == GPIO_OUT) gpio_put(pin, false);
}

bool GPIO::read(){
    if(!init)  return false;
     if(mode == GPIO_IN) return gpio_get(pin);
     return false;
}