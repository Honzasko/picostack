# INPUT
- Its just global namespace
- Its for binding input buttons to functions, the hard work is done
- It has just 3 functions
## RegisterPullUpButton
- has two arguments, one for gpio and second for pointer to function as callback
- When button is released it call callback

## RegisterPullDownButton
- has two arguments, one for gpio and second for pointer to function as callback
- When button is pushed it call callback

## RegisterBitButton
- Its made for keypads where for example button is L1 + R1
- has two arguments, one for BitButton struct and second for pointer to function as callback
### BitButton struct
- has only two variables
- l - gpio that is for output to determine if button is pushed
- r - gpio that is set to pull down and read input from l side and is used to determine if button is pushed 
- both gpios are uint8_t