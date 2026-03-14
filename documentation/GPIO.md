# GPIO wrapper
- Include GPIO.hpp
```c++
 #include "GPIO.hpp"
```
## Functions
### Constructor
-  Used to initialze the object. Has two arguments.
```C++
GPIO(std::uint8_t _pin,std::uint8_t _mode)
 ```
 - arguments:
    - _pin  - number of gpio pin
    - _mode - define mode usage, use ``GPIO_OUT`` for output and ``GPIO_IN`` for input

### low
- Set gpio output to 0
```C++
void low()
```
### high
- Set gpio output to 1
```C++
void high()
```
### read
- Read input from gpio(0 or 1)
```C++
bool read()
```
