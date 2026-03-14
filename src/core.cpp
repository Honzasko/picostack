#include "../include/core.hpp"

bool pins[30]; 


bool Core::reservePin(uint pin){
    if(pins[pin % 31]) return false;
    pins[pin % 31] = true;
    return true;
}

