#include "../include/PWM.hpp"
#include "core.hpp"
#include <cstdint>
#include <hardware/gpio.h>
#include <hardware/pwm.h>
#include <hardware/clocks.h>
#include <pico/stdlib.h>

PWM::PWM(std::uint8_t _pin, float _clkdiv){
    if(!Core::reservePin(_pin)) return;

    pin = _pin % 30;
    gpio_set_function(pin, GPIO_FUNC_PWM);
    slice_num = pwm_gpio_to_slice_num(pin);
    config = pwm_get_default_config();
    pwm_config_set_clkdiv(&config, _clkdiv);
    clkdiv = _clkdiv;
    init = true;
}

void PWM::setFrequency(uint hz){
    if(!init) return;
    uint val = (125000000 / (hz * clkdiv)) - 1;
    pwm_config_set_wrap(&config, val);
}

void PWM::start(){
    if(!init) return; 
    pwm_init(slice_num, &config, true);
}

void PWM::stop(){
    if(!init) return;
    pwm_init(slice_num, &config, false);
}

void PWM::pulse(uint us){
    if(!init) return;
    pwm_set_gpio_level(pin, us);
}

