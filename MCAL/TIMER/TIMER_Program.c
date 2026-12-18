#include "../../LIB/STD_TYPES.h"
#include "../../LIB/BIT_MATH.h"
#include "../../LIB/FCPU_Config.h"

#include <avr/interrupt.h>

#include "TIMER_Config.h"
#include "TIMER_Private.h"
#include "TIMER_Interface.h"

static volatile u32 TIMER_u32Millis = 0;
static u16 TIMER_u16ServoTop = 19999u;

static u8 TIMER_u8PickTick(u8 *Copy_pu8Cs, u8 *Copy_pu8Ocr)
{
    /* Timer2 prescalers. The first one that lands on a 1 ms period wins. */
    static const u16 Local_u16Scale[7] = {1u, 8u, 32u, 64u, 128u, 256u, 1024u};
    static const u8 Local_u8Bits[7] = {0x01u, 0x02u, 0x03u, 0x04u, 0x05u, 0x06u, 0x07u};
    u8 Local_u8Index;
    u32 Local_u32PerMs = F_CPU / 1000UL;

    for (Local_u8Index = 0u; Local_u8Index < 7u; Local_u8Index++)
    {
        u32 Local_u32Counts = Local_u32PerMs / Local_u16Scale[Local_u8Index];

        if (Local_u32Counts >= 2UL && Local_u32Counts <= 256UL)
        {
            *Copy_pu8Cs = Local_u8Bits[Local_u8Index];
            *Copy_pu8Ocr = (u8)(Local_u32Counts - 1UL);
            return 1u;
        }
    }

    return 0u;
}

void TIMER_voidInitTick(void)
{
    u8 Local_u8Cs = 0x04u;
    u8 Local_u8Ocr = 124u;

    (void)TIMER_u8PickTick(&Local_u8Cs, &Local_u8Ocr);

    TCNT2 = 0u;
    OCR2 = Local_u8Ocr;
    /* CTC, prescaler in the low 3 bits. */
    TCCR2 = (1u << WGM21) | Local_u8Cs;
    SET_BIT(TIMSK, OCIE2);
}

u32 TIMER_u32GetMillis(void)
{
    u32 Local_u32Ms;
    u8 Local_u8Sreg;

    Local_u8Sreg = SREG;
    cli();
    Local_u32Ms = TIMER_u32Millis;
    SREG = Local_u8Sreg;
    return Local_u32Ms;
}

void TIMER_voidInitDimmer(void)
{
    SET_BIT(DDRB, 3u);
    CLR_BIT(PORTB, 3u);
    TCNT0 = 0u;
    OCR0 = 0u;
    /* Fast PWM, OC0 disconnected, prescaler 64. 0% stays low. */
    TCCR0 = (1u << WGM00) | (1u << WGM01) | (1u << CS01) | (1u << CS00);
}

void TIMER_voidSetDimmer(u8 Copy_u8Percent)
{
    if (Copy_u8Percent > 100u)
    {
        Copy_u8Percent = 100u;
    }

    if (Copy_u8Percent == 0u)
    {
        CLR_BIT(TCCR0, COM01);
        CLR_BIT(TCCR0, COM00);
        CLR_BIT(PORTB, 3u);
        return;
    }

    OCR0 = (u8)(((u16)Copy_u8Percent * 255u) / 100u);
    SET_BIT(TCCR0, COM01);
    CLR_BIT(TCCR0, COM00);
}

void TIMER_voidInitServo(void)
{
    SET_BIT(DDRD, 5u);

    /* Mode 14, TOP = ICR1, 50 Hz with prescaler 8. OC1B stays a GPIO for the AC enable. */
    TIMER_u16ServoTop = (u16)((F_CPU / 400UL) - 1UL);
    TCCR1A = (1u << COM1A1) | (1u << WGM11);
    TCCR1B = (1u << WGM13) | (1u << WGM12) | (1u << CS11);
    ICR1 = TIMER_u16ServoTop;
    TIMER_voidSetServoAngle(0u);
}

void TIMER_voidSetServoAngle(u8 Copy_u8Angle)
{
    u16 Local_u16Min;
    u16 Local_u16Max;
    u16 Local_u16Ticks;

    if (Copy_u8Angle > 180u)
    {
        Copy_u8Angle = 180u;
    }

    /* 1.0 ms at 0 degrees, 2.0 ms at 180 degrees, prescaler 8. */
    Local_u16Min = (u16)((F_CPU / 8UL) / 1000UL);
    Local_u16Max = (u16)((F_CPU / 8UL) / 500UL);
    Local_u16Ticks = (u16)(Local_u16Min
        + ((u32)Copy_u8Angle * (u32)(Local_u16Max - Local_u16Min)) / 180UL);

    if (Local_u16Ticks > TIMER_u16ServoTop)
    {
        Local_u16Ticks = TIMER_u16ServoTop;
    }

    OCR1A = Local_u16Ticks;
}

ISR(TIMER2_COMP_vect)
{
    TIMER_u32Millis++;
}
