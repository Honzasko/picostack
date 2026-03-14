#ifndef GPIO_HPP
#define GPIO_HPP

#define GPIO_OUT 3
#define GPIO_IN  4
#pragma once
#include <cstdint>

class GPIO {
    private:
        std::uint8_t pin;
        std::uint8_t mode;
        bool init;
    
    public:
        GPIO(std::uint8_t _pin,std::uint8_t _mode);
        void low();
        void high();
        bool read();    



};

#endif