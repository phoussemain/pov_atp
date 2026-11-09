/*Look: Exposes the function to send 16-bit patterns.
 * ====================================================================== */
#ifndef LED_DRIVER_H
#define LED_DRIVER_H
#include <stdint.h>
//
void init_leds(void);
void set_leds(uint16_t pattern);
//
#endif

