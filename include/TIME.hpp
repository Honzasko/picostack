#ifndef TIME_HPP
#define TIME_HPP

#pragma once
#include <cstdint>

typedef struct TIME_struct{
    std::uint8_t seconds;
    std::uint8_t minutes;
    std::uint8_t hours;
    std::uint8_t day;
    std::uint8_t month;
    std::uint32_t year;

TIME_struct operator+(const struct TIME_struct a);
TIME_struct operator-(const struct TIME_struct b) ;

}TIME;

#endif