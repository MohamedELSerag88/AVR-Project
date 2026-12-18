#include "../../LIB/BIT_MATH.h"
#include "../../LIB/STD_TYPES.h"
#include "../../LIB/FCPU_Config.h"

#include "USART_Reg.h"
#include "USART_Config.h"
#include "USART_Private.h"
#include "USART_Interface.h"



void UART_voidInit(void)
{
    u8 Local_u8UCSRval= 0u; /* 0000 0000*/
    u16 Local_u16Ubrr;

    /*Enable Transmitter*/
    SET_BIT(UCSRB,UCSRB_TXEN); 

    /*Reciver Enable*/
    SET_BIT(UCSRB,UCSRB_RXEN);

    /*Select AsynMode*/
    CLR_BIT(Local_u8UCSRval,UCSRC_UMSEL);


    /*Disable Parity*/
    CLR_BIT(Local_u8UCSRval,UCSRC_UPM0);
    CLR_BIT(Local_u8UCSRval, UCSRC_UPM1);

    /*Select 1 stop bit*/
    CLR_BIT(Local_u8UCSRval,UCSRC_USBS);


    /*Data size : 8 bit*/
    SET_BIT(Local_u8UCSRval,UCSRC_UCSZ0);
    SET_BIT(Local_u8UCSRval,UCSRC_UCSZ1);


    /*Reg select : UCSRC*/
    SET_BIT(Local_u8UCSRval, UCSRC_URSEL);

    UCSRC = Local_u8UCSRval;

    /* 9600 baud from the crystal. UBRRH bit7 must stay 0 or this write hits UCSRC. */
    Local_u16Ubrr = (u16)((F_CPU / (16UL * 9600UL)) - 1UL);
    UBRRL = (u8)Local_u16Ubrr;
    UBRRH = (u8)((Local_u16Ubrr >> 8) & 0x0Fu);

}
void UART_voidTransmit(u8 Copy_u8Data)
{
    /*wait untill tranmsint buffer is ready*/
    while((GET_BIT(UCSRA,UCSRA_UDRE)) == 0);

    UDR = Copy_u8Data;
}
u8 UART_voidReceive(void)
{
    while((GET_BIT(UCSRA,UCSRA_RXC)) == 0);

    return UDR;
}

u8 UART_u8ReceiveByte(u8 *Copy_pu8Data)
{
    if (Copy_pu8Data == NULL)
    {
        return 0u;
    }

    if (GET_BIT(UCSRA, UCSRA_RXC) == 0u)
    {
        return 0u;
    }

    *Copy_pu8Data = UDR;
    return 1u;
}
