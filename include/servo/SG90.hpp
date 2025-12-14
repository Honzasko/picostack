#ifndef SG90_HPP
#define SG90_HPP

#pragma once
#include <cstdint>


class SG90  {
private:
    std::uint8_t currentPos;
    std::uint8_t pin;
    bool signal;
public:
    SG90(std::uint8_t pwm);
    void setPos(std::uint8_t pos);
    bool isMoving();
};

#endif