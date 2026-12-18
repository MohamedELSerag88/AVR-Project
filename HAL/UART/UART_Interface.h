#ifndef UART_INTERFACE_H
#define UART_INTERFACE_H

void UART_voidSendString(const char *Copy_pchString);
void UART_voidSendNumber(s32 Copy_s32Number);

/* Copies one finished line, without CR/LF. Returns 1 when a line is ready.
   Returns 0 at once when the phone has not sent a full line, so the keypad keeps running. */
u8 UART_u8PollLine(char *Copy_pchLine, u8 Copy_u8MaxLen);

#endif
