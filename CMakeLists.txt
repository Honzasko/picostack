cmake_minimum_required(VERSION 3.13)

add_library(picostack STATIC
    src/TM1637.cpp
    src/GPIO.cpp
    src/servo/SG90.cpp
    src/PWM.cpp
    src/ADC.cpp
    src/TIME.cpp
    src/core.cpp
    src/INPUT.cpp
)

target_include_directories(picostack PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(picostack 
    pico_stdlib
    hardware_pwm
    hardware_clocks
    hardware_adc
)