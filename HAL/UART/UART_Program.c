#include "../../LIB/STD_TYPES.h"
#include "../../MCAL/USART/USART_Interface.h"

#include "UART_Config.h"
#include "UART_Private.h"
#include "UART_Interface.h"

void UART_voidSendString(const char *Copy_pchString)
{
    if (Copy_pchString == NULL)
    {
        return;
    }

    while (*Copy_pchString != 0)
    {
        UART_voidTransmit((u8)(*Copy_pchString));
        Copy_pchString++;
    }
}

void UART_voidSendNumber(s32 Copy_s32Number)
{
    char Local_chDigits[12];
    u8 Local_u8Count = 0u;

    if (Copy_s32Number < 0)
    {
        UART_voidTransmit('-');
        Copy_s32Number = -Copy_s32Number;
    }

    if (Copy_s32Number == 0)
    {
        UART_voidTransmit('0');
        return;
    }

    while (Copy_s32Number > 0 && Local_u8Count < 11u)
    {
        Local_chDigits[Local_u8Count] = (char)('0' + (Copy_s32Number % 10));
        Copy_s32Number /= 10;
        Local_u8Count++;
    }

    while (Local_u8Count > 0u)
    {
        Local_u8Count--;
        UART_voidTransmit((u8)Local_chDigits[Local_u8Count]);
    }
}

u8 UART_u8PollLine(char *Copy_pchLine, u8 Copy_u8MaxLen)
{
    static char Local_chBuf[UART_LINE_MAX];
    static u8 Local_u8Len = 0u;
    static u8 Local_u8LastCr = 0u;
    u8 Local_u8Byte;
    u8 Local_u8Index;

    if (Copy_pchLine == NULL || Copy_u8MaxLen < 2u)
    {
        return 0u;
    }

    while (UART_u8ReceiveByte(&Local_u8Byte) == 1u)
    {
        if (Local_u8Byte == '\n' && Local_u8LastCr == 1u)
        {
            Local_u8LastCr = 0u;
            continue;
        }

        Local_u8LastCr = (Local_u8Byte == '\r') ? 1u : 0u;

        if (Local_u8Byte == '\r' || Local_u8Byte == '\n')
        {
            if (Local_u8Byte == '\r')
            {
                UART_voidTransmit('\r');
                UART_voidTransmit('\n');
            }
            else
            {
                UART_voidTransmit('\n');
            }

            Local_chBuf[Local_u8Len] = 0;
            Local_u8Index = 0u;
            while (Local_chBuf[Local_u8Index] != 0 && Local_u8Index + 1u < Copy_u8MaxLen)
            {
                Copy_pchLine[Local_u8Index] = Local_chBuf[Local_u8Index];
                Local_u8Index++;
            }
            Copy_pchLine[Local_u8Index] = 0;
            Local_u8Len = 0u;
            return 1u;
        }

        if (Local_u8Byte == 8u || Local_u8Byte == 127u)
        {
            if (Local_u8Len > 0u)
            {
                Local_u8Len--;
                UART_voidTransmit('\b');
                UART_voidTransmit(' ');
                UART_voidTransmit('\b');
            }
            continue;
        }

        UART_voidTransmit(Local_u8Byte);

        if (Local_u8Len + 1u < UART_LINE_MAX)
        {
            Local_chBuf[Local_u8Len] = (char)Local_u8Byte;
            Local_u8Len++;
        }
    }

    return 0u;
}
