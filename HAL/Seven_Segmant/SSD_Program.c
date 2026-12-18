#include <util/delay.h>
#include "../../LIB/STD_TYPES.h"
#include "SSD_Interface.h"
#include "SSD_Config.h"

#include "../../MCAL/1_DIO/DIO_Interface.h"


void SEVSEG_voidDisplayNumbe(u8 Local_u8Number)
{
    switch(Local_u8Number)
    {
        case 0 : DIO_EnumSetPortValue(SEVEN_SEG_PORT, ZERO);break;
        case 1 : DIO_EnumSetPortValue(SEVEN_SEG_PORT,ONE);break;
        case 2 : DIO_EnumSetPortValue(SEVEN_SEG_PORT,TWO);break;
        case 3: DIO_EnumSetPortValue(SEVEN_SEG_PORT,THREE);break;
        default: break;
    }
}

void SEVSEG_voidCountUp(u8 Local_u8Start, u8 Local_u8End, const u16 Local_u16Delay)
{
    u8 Local_u8LoopCounter;
    for(Local_u8LoopCounter = Local_u8Start ; Local_u8LoopCounter <= Local_u8End; Local_u8LoopCounter++)
    {   
        SEVSEG_voidDisplayNumbe(Local_u8LoopCounter);
        _delay_ms(1000);

    }
}