/* INPUT: Reads `hall_sensor_triggered` and `uart_command_ready`.
 * OUTPUT: Calls `set_leds()` with data from sequences.
 * MODIFIES: The overall system state (e.g., current active pattern).
 * ====================================================================== */
#include "hall_sensor.h"
#include "uart.h"
#include "led_driver.h"
#include "sequences.h"
//
int current_sequence_index = 0;
//
int main() {
//     // 1. Setup everything
    init_hall_sensor();
    init_uart();
    init_leds();
//     
//     // 2. Enable Global Interrupts so ISRs can run
    sei(); 
//
//     // 3. The Main Loop
    while (1) {
//         
//         // Check if Bluetooth sent a new command to change display but could maybe be toggled off if it slows it down 
        if (uart_command_ready == true) {
            uart_command_ready = false; // Reset flag immediately
//             
            char cmd = get_latest_command();
            if (cmd == 'A') {
                // Change to a different LED pattern array
            }
        }
//
        // Check if the wheel/magnet completed a rotation
        if (hall_sensor_triggered == true) {
            hall_sensor_triggered = false; // Reset flag immediately
            
//             // Fetch the next 16-bit frame from sequences array
            uint16_t next_frame = my_led_animation[current_sequence_index];
//             
            // Send it to the MBI5024 driver
            set_leds(next_frame);
//             
            // Advance the index for the next rotation
            current_sequence_index++;
//         }
//     }
// }
#include <util/delay.h>
#include <avr/interrupt.h>
#include <avr/io.h> 
#include <stdbool.h>
#define F_CPU 13000000UL
#define BAUD 38400 //9600
#define MYUBRR ((F_CPU / (16UL * BAUD)) - 1)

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

int blink(void)
{
    DDRD |= (1 << PD6); // PD6 en sortie , Data Direction Registers pour le port en question
    while (1)
    {

        PORTD |= (1 << PD6); // PB5 à 1
        _delay_ms(2000); // Délai (temps en millisecondes)
        PORTD &= ~(1 << PD6); // PB5 à 1
        _delay_ms(2000); // Délai (temps en millisecondes)
    }
}

void main(void)
{
    USART_Init(MYUBRR);
    // blink();

    unsigned char *message = "bonjour" ;
    uart_send_string(message);

    uint8_t max_lenght = 32;
    char chunk[max_lenght];

    while (1)
        {
            bool is_line_complete = false;

            // Welcome banner printed to computer screen
            uart_send_string("\r\n============================\r\n");
            uart_send_string("   AVR USART Console Test   \r\n");
            uart_send_string("============================\r\n");
            uart_send_string("Type a command and press Enter:\r\n> ");

            // Keep reading chunks until we reach the newline character
            while (!is_line_complete)
            {
                is_line_complete = uart_receive_string(chunk, max_lenght);

                // Process or echo this chunk of data
                uart_send_string("\r\n[AVR Processed]: \"");
                uart_send_string(chunk);
                uart_send_string("\"\r\n> ");
            }

            uart_send_string("--- Full message processed ---\r\n");
        }

}