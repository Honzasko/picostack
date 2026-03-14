#include "../include/ADC.hpp"
#include <pico/stdlib.h>
#include "core.hpp"
#include "hardware/adc.h"

#define ADC_VREF 3.3f
#define ADC_REF  4095   

bool adcInitialised = false;

ADC::ADC(uint _pin){
    if(!Core::reservePin(_pin)) return;

    pin = _pin % 31;
    if(!adcInitialised) {
        adc_init();
        adcInitialised = true;
    }

    if(_pin == 30) {
        adc_set_temp_sensor_enabled(true);
        return;
    }

    adc_gpio_init(_pin);
    init = true;
    
}

uint ADC::readRaw(){
    if(!init) return 0;
    adc_select_input(pin-26);
    return adc_read();
}

float ADC::getVoltage(){
    if(!init) return 0.0f;
    return (ADC_REF / readRaw()) * ADC_VREF;
}