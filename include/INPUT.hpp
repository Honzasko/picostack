#define INPUT_HPP
#ifdef INPUT_HPP

#pragma once
#include <cstdint>

typedef struct {
std::uint8_t l;
std::uint8_t r; 

}BitButton;

namespace Input { 

    void RegisterPullUpButton(std::uint8_t gpio, void* func);
    void RegisterPullDownButton(std::uint8_t  gpio, void* func);
    void RegisterBitButton(BitButton gpio, void* func);

};


#endif