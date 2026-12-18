#ifndef USART_INTERFACE_H
#define USART_INTERFACE_H

void UART_voidInit(void);
void UART_voidTransmit(u8 Copy_u8Data);
u8 UART_voidReceive(void);

/* Returns 1 and stores a byte when RXC is set. Returns 0 immediately otherwise. */
u8 UART_u8ReceiveByte(u8 *Copy_pu8Data);

#endif 