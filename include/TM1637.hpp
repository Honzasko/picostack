#ifndef TM1637_HPP
#define TM1637_HPP

#pragma once
#include <cstdint>

class TM1637{
    private:
        std::uint8_t CLK;
        std::uint8_t DIO;
        void writeByte(std::uint8_t byte);
        void start();
        void stop();
        bool waitAck();

    public:
        TM1637(std::uint8_t _CLK,std::uint8_t _DIO);
        void setDigits(std::uint8_t a,std::uint8_t b,std::uint8_t c,std::uint8_t d);
};

#endif