#include "../../LIB/STD_TYPES.h"
#include "../../MCAL/1_DIO/DIO_Interface.h"
#include "KPD_Config.h"
#include "KPD_Interface.h"

static const u8 KPD_u8Cols[3] = { KPD_COL1, KPD_COL2, KPD_COL3 };

static const u8 KPD_u8Keys[3][3] =
{
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 9}
};

u8 KPD_u8GetKeyPressed(void)
{
    u8 Local_u8Col;
    u8 Local_u8Row;
    u8 Local_u8Level = 1u;

    /* Only PD2, PD3, and PD7. A loop from pin 2 through pin 7 also pulses the servo and the lamps. */
    for (Local_u8Col = 0u; Local_u8Col < 3u; Local_u8Col++)
    {
        DIO_EnumSetPinValue(DIO_PORTD, KPD_u8Cols[Local_u8Col], DIO_LOW);

        for (Local_u8Row = KPD_R1; Local_u8Row <= KPD_R3; Local_u8Row++)
        {
            DIO_EnumGetPinValue(DIO_PORTA, Local_u8Row, &Local_u8Level);

            if (Local_u8Level == 0u)
            {
                DIO_EnumSetPinValue(DIO_PORTD, KPD_u8Cols[Local_u8Col], DIO_HIGH);
                return KPD_u8Keys[Local_u8Row - KPD_R1][Local_u8Col];
            }
        }

        DIO_EnumSetPinValue(DIO_PORTD, KPD_u8Cols[Local_u8Col], DIO_HIGH);
    }

    return 0u;
}
