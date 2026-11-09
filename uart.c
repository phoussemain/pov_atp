#include <avr/interrupt.h>
#include "uart.h"


sei(); // Active les interruptions globalement . Set Enable Interrupt 
cli(); // Désactive les interruptions globalement . Clear Interrupt 


/* INPUT: Serial bits on PD0 (RXD).
 * OUTPUT: Serial bits on PD1 (TXD) if acknowledging commands.
 * MODIFIES: The internal ring buffer array and `uart_command_ready` flag.
 * ====================================================================== */
volatile bool uart_command_ready = false;
char ring_buffer[32];
// 
void init_uart() {
//     Set baud rate to 38400.
//     Enable RX hardware interrupt.
}
//
ISR(USART_RX_vect) {
//     // This runs instantly when a byte arrives from Bluetooth
//     Read incoming byte from UDR0 register.
//     Save byte into ring_buffer.
//     If (byte == '\n' OR buffer is full) {
//         uart_command_ready = true;
//     }
}
//
char get_latest_command() {
//     Pull the completed string out of the ring_buffer.
//     Return it to main.c.
}