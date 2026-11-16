#include <avr/io.h>
#include <avr/interrupt.h>
#include "hall_sensor.h"
#include "led_driver.h"

int main(void) 
{
    init_leds();
    init_hall_sensor();
    init_timer1();
    
    sei(); 

    while (1) 
    {
        if (hall_sensor_triggered) 
        {
            hall_sensor_triggered = false;
            
            // Prevent division errors if the motor is stopped or starting up
            if (full_rotation_ticks < 12) continue; 

            // 1. Calculate timing for the 12 intervals
            uint16_t slice_ticks = full_rotation_ticks / 12;
            
            // 2. PWM Dimming: LEDs will only stay on for 5% of the slice time
            uint16_t on_ticks = slice_ticks / 20; 

            // 3. Send the "4 furthermost LEDs" pattern to the shift register ONCE
            // Use 0xF000 (top 4) or 0x000F (bottom 4) depending on your wiring
            set_leds(0xF000); 

            // 4. Render the 12 slices
            for (int i = 0; i < 12; i++) 
            {
                uint16_t slice_start = i * slice_ticks;

                // --- PWM ON PHASE ---
                // Pull PC1 (/OE) LOW to turn LEDs ON
                PORTC &= ~(1 << PC1); 
                
                // Wait until the "ON" duration is finished
                while (TCNT1 < (slice_start + on_ticks)) {
                    if (hall_sensor_triggered) break; // Emergency exit if magnet passes early
                }

                // --- PWM OFF PHASE ---
                // Pull PC1 (/OE) HIGH to turn LEDs OFF (This creates the dimming)
                PORTC |= (1 << PC1);

                // Wait until the rest of the slice is finished
                while (TCNT1 < (slice_start + slice_ticks)) {
                    if (hall_sensor_triggered) break; // Emergency exit if magnet passes early
                }

                if (hall_sensor_triggered) break;
            }
        }
    }
}