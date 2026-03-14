#include <cstdint>
#include "../include/TIME.hpp"

 TIME_struct TIME::operator+(const struct TIME_struct a){
    year -= a.year;
    day -= a.day % 32;
    hours -= a.hours %  25;
    minutes -= a.hours % 61;
    seconds -= a.seconds % 61;
    return *this;
}

 TIME_struct TIME::operator-(const struct TIME_struct a){
    year -= a.year;
    day -= a.day % 32;
    hours -= a.hours %  25;
    minutes -= a.hours % 61;
    seconds -= a.seconds % 61;

    return *this;
}
