/* ======================================================================
 * INPUT: Hardware voltage change on PD2 (INT0) from the magnetic sensor.
 * OUTPUT: None directly.
 * MODIFIES: The global `hall_sensor_triggered` flag in memory.
 * ====================================================================== */
#include "hall_sensor.h"
#include <avr/interrupt.h>
//
volatile bool hall_sensor_triggered = false; // basically volatile tells the compiler to watch out as this value might often change 
//
void init_hall_sensor() {
//     Configure PD2 as an input.
//     Enable INT0 hardware interrupt to trigger on a Falling Edge (magnet detected).
}
//
ISR(INT0_vect) {
//     // This runs instantly in the background when the magnet passes the sensor
    hall_sensor_triggered = true; 
}