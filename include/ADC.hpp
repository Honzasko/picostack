#ifndef ADC_HPP
#define ADC_HPP

#pragma once
#include <pico/stdlib.h>

class ADC {
    private:
        uint pin;
        bool init;

    public:
        ADC(uint _pin);
        uint readRaw();
        float getVoltage();



};

 #endif