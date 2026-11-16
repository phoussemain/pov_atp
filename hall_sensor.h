#ifndef HALL_SENSOR_H
#define HALL_SENSOR_H
#include <stdbool.h>
#include <stdint.h>
// 
extern volatile bool hall_sensor_triggered;  // Contains the "extern" flag so main.c can read it, and the init function.
// since extern on a variable tells you to go look for it elsewhere we write it here in the header so that it knows to look here for it 
extern volatile uint16_t full_rotation_ticks;

void init_hall_sensor(void);
void init_timer1(void);
// 
 #endif

 // will need more definition of available functions 