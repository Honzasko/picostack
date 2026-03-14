#define PWM_HPP
#ifdef PWM_HPP

#pragma once 
#include <cstdint>
#include <hardware/pwm.h>
#include <pico/stdlib.h> 

class PWM{
    private:
        std::uint8_t pin;
        pwm_config config;
        uint slice_num;
        float clkdiv;
        bool init;

    public:
        PWM(std::uint8_t _pin,float _clkdiv);
        void setFrequency(uint hz);
        void start();
        void stop();
        void pulse(uint us);
};

#endif