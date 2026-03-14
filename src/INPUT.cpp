#include <core.hpp>
#include <cstdint>
#include <hardware/gpio.h>
#include <hardware/timer.h>
#include <pico/stdlib.h>
#include <INPUT.hpp>
#include <pico/types.h>
#include <pico/time.h>

static void (*callbacks[30])(void) = {nullptr}; 
static bool up[30];
 
 
static BitButton sets[30]; 
static bool timerEnabled = false;
static struct repeating_timer debounce;
static void (*callbacks_bit[30])(void) = {nullptr}; 
static unsigned char setCount = 0;
static bool last_irq_state[30]; 
static bool last_bit_state[30]; 

void shared(std::uint8_t gpio, void* func){
    gpio_init(gpio);
    gpio_set_dir(gpio, false);
    callbacks[gpio % 30] = reinterpret_cast<void (*)()>(func);
}

void gpio_callback(uint gpio, uint32_t events){
    
    if(callbacks[gpio] != nullptr){
        busy_wait_ms(50);
        if((events & GPIO_IRQ_EDGE_FALL) && up[gpio]){
            if(last_irq_state[gpio] == false){
                callbacks[gpio]();
                last_irq_state[gpio] = true;
            }
            last_irq_state[gpio] = false;
            
        }
        if((events & GPIO_IRQ_EDGE_RISE) && !up[gpio])
        {
            if(!last_irq_state[gpio]){
                callbacks[gpio]();
                last_irq_state[gpio] = true;
            }
            last_irq_state[gpio] = false;
        }
       
        
     
    }

}

bool timer_callback(struct repeating_timer *t){
    for(unsigned char i  = 0;i  < setCount;i++){
        BitButton temp = sets[i];
        gpio_put(temp.l, true);
        busy_wait_ms(10);
        if(gpio_get(temp.r)) {

            if(!last_bit_state[i]) callbacks_bit[i]();
            last_bit_state[i] = true;
        }
        else {
            last_bit_state[i] = false;
        }
        gpio_put(temp.l, false);
    }
    return true;
}


 void Input::RegisterPullUpButton(std::uint8_t gpio, void* func){
    gpio = gpio % 30;
    if(!Core::reservePin(gpio)) return;
    shared(gpio, func);
    gpio_pull_up(gpio);
    up[gpio] = true;    
    gpio_set_irq_enabled_with_callback(gpio, GPIO_IRQ_EDGE_FALL, true, &gpio_callback);

 }

 void Input::RegisterPullDownButton(std::uint8_t gpio, void *func){
    gpio = gpio % 30;
    if(!Core::reservePin(gpio)) return;
    shared(gpio, func);
    gpio_pull_down(gpio);
    gpio_set_irq_enabled_with_callback(gpio, GPIO_IRQ_EDGE_RISE, true, &gpio_callback);
 }

void Input::RegisterBitButton(BitButton gpio, void *func){
    if(setCount == 30) return;
    gpio.l =  gpio.l % 30; 
    gpio.r = gpio.r % 30; 
    gpio_init(gpio.l);
    gpio_set_dir(gpio.l, true);
    gpio_init(gpio.r);
    gpio_set_dir(gpio.r, false);
    gpio_pull_down(gpio.r);
    callbacks_bit[setCount] = reinterpret_cast<void (*)()>(func);
    sets[setCount] = gpio;
    setCount++;
    if(!timerEnabled){
        add_repeating_timer_ms( 50, &timer_callback, nullptr, &debounce);
        timerEnabled  = true;
    }
}