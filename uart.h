/* Look: Exposes the command flag and the function to read the command.
 * ====================================================================== */
#ifndef UART_H
#define UART_H
#include <stdbool.h>


extern volatile bool uart_command_ready; //tells to look for this volatile variable here and makes sure it is acessible and shared through all files 
void init_uart(void);
char get_latest_command(void);
//
#endif