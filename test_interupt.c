// test generated with gemini 
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "hall_sensor.h"
#include "led_driver.h"

int main(void) 
{
    // Initialize hardware
    init_leds();
    init_hall_sensor();
    
    // Enable global interrupts
    sei(); 

    // Start with zero LEDs on
    set_leds(0x0000); 

    while (1) 
    {
        if (hall_sensor_triggered == true) 
        {
            hall_sensor_triggered = false; // Reset flag immediately

            // Turn ALL LEDs ON
            set_leds(0xFFFF); 

            // Keep LEDs on for 500ms so you can actually see them flash
            _delay_ms(500); 

            // Turn LEDs back OFF, waiting for the next magnet pass
            set_leds(0x0000); 
        }
    }
}