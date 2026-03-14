# Picostack
Wrappers for Pico SDK and common hardware. Documentation is available in documentation folder.
## Table of content
[Supported hardware](#support_hw)<br>
[Wrappers for SDK functions](#wrps)<br>
[Setup](#setup)

<a name="support_hw"/>

## Supported hardware
- Servo
    - SG90(only positioning version)
- Timer displays
    - TM1637

<a name="wrps"/>

## Wrappers for SDK functions
- GPIO
- ADC
- PWM

<a name="setup"/>

## Setup
- Clone repository to project folder
```
git clone  https://github.com/Honzasko/picostack.git
```
- Add  this line  to **CMakeLists.txt** after ``pico_sdk_init()``
```cmake
add_subdirectory(picostack)
```



