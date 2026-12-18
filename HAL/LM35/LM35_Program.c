#include "../../LIB/STD_TYPES.h"
#include "../../MCAL/ADC/ADC_Interface.h"

#include "LM35_Config.h"
#include "LM35_Private.h"
#include "LM35_Interface.h"

u8 LM35_u8GetTemp(void)
{
    u16 Local_u16Adc;
    u16 Local_u16Temp;

    Local_u16Adc = ADC_u16GetChannelReading(LM35_ADC_CHANNEL);
    /* 10 mV per degree, 10-bit ADC, AVCC = 5 V. */
    Local_u16Temp = (u16)((Local_u16Adc * 500UL) / 1024UL);

    if (Local_u16Temp > 255u)
    {
        Local_u16Temp = 255u;
    }

    return (u8)Local_u16Temp;
}
