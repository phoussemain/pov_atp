/* ======================================================================
 * INPUT: Hardware voltage change on PD2 (INT0) from the magnetic sensor.
 * OUTPUT: None directly.
 * MODIFIES: The global `hall_sensor_triggered` flag in memory.
 * ====================================================================== */
#include "hall_sensor.h"
#include <avr/interrupt.h>
#include <avr/io.h>
#include <stdbool.h>
#include <stdint.h>
//
volatile bool hall_sensor_triggered = false; // basically volatile tells the compiler to watch out as this value might often change 

// This variable will store the exact duration of 1 full rotation
volatile uint16_t full_rotation_ticks = 0; 


void init_hall_sensor(void)
{
    // 1. Set PD2 (INT0) as an input
    DDRD &= ~(1 << PD2);

    // Optional: Enable internal pull-up resistor on PD2
    // If your Hall sensor does not have a physical pull-up resistor on the board, 
    // uncomment the next line to keep the line HIGH when the magnet is absent.
    // PORTD |= (1 << PD2);

    // 2. Configure INT0 to trigger on a Falling Edge
    // EICRA (External Interrupt Control Register A) controls the trigger mode.
    // Setting ISC01 to 1 and ISC00 to 0 configures the falling edge trigger.
    EICRA |= (1 << ISC01);
    EICRA &= ~(1 << ISC00);

    // 3. Enable the INT0 external interrupt
    // EIMSK (External Interrupt Mask Register) turns on the specific interrupt.
    EIMSK |= (1 << INT0);
}
//
ISR(INT0_vect) 
{
    // 1. Read Timer1 (The "stopwatch" counter)
    // TCNT1 holds the number of ticks since the last magnet pass
    full_rotation_ticks = TCNT1; 
    
    // 2. Reset the stopwatch instantly for the next rotation
    TCNT1 = 0; 
    
    // 3. Set the flag for the main loop
    hall_sensor_triggered = true;
}

void init_timer1(void)
{
    // Configure Timer1 in Normal Mode with a 256 Prescaler
    TCCR1A = 0;
    TCCR1B = (1 << CS12); 
}
