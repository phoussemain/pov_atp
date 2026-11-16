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



void USART_Init(unsigned int ubrr)
{
    /*Set baud rate */
    UBRR0H = (unsigned char)(ubrr>>8);
    UBRR0L = (unsigned char)ubrr;
    //NO DOUBLE SPEED
    UCSR0A &= ~(1<<1);
    /* Enable receiver and transmitter */
    UCSR0B = (1<<RXEN0)|(1<<TXEN0);
    /* Set frame format: 8data, 2stop bit */
    UCSR0C = (0b011<<UCSZ00);
}

void USART_Transmit(unsigned char data)
{
    /* Wait for empty transmit buffer */
    while (!(UCSR0A & (1<<UDRE0)));
    /* Put data into buffer, sends the data */
    UDR0 = data;
}

void uart_send_string(unsigned char* message)
{
    uint8_t i = 0;
    while (1){  
        if (message[i] == 0)
        {
            break; 
        }
        USART_Transmit(message[i]);
        i++ ;
    }
}

unsigned char uart_receive_byte(void)
{
    /* Wait for data to be received */
    while (!(UCSR0A & (1 << RXC0))); // on attend jusqu'a qu'un signal arrive, propriéte du '!'
    
    /* Get and return received data from buffer */
    return UDR0;
}
bool uart_receive_string(char *buffer, uint8_t max_length)
{
    uint8_t i =0;
    char c;

    while (i < max_length - 1)
    {
        c = uart_receive_byte();  // Read single byte

        // Stop receiving if Enter key (\r or \n) is pressed
        if (c == '\r' || c == '\n')
        {
            buffer[i] = '\0';  // Null-terminate the string
            return true;
        }

        buffer[i] = c;  // Store character in buffer
        i++;
    }

    buffer[i] = '\0';  // Null-terminate the string
    return false ;
}


