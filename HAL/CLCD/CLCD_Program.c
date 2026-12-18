#include "../../LIB/STD_TYPES.h"
#include "../../LIB/BIT_MATH.h"
#include "../../LIB/FCPU_Config.h"
#include <util/delay.h>

#include "../../MCAL/1_DIO/DIO_Interface.h"

#include "CLCD_Interface.h"
#include "CLCD_Private.h"
#include "CLCD_Config.h"

static void voidSendEnablePulse(void)
{
    DIO_EnumSetPinValue(CLCD_CTRL_PORT,CLCD_EN_PIN,DIO_HIGH);
    _delay_ms(2);
    DIO_EnumSetPinValue(CLCD_CTRL_PORT,CLCD_EN_PIN,DIO_LOW);
    _delay_us(50);
}


static void voidSendLCDHalfDataPort(u8 Copy_u8Nipple)
{
    DIO_EnumSetPinValue(CLCD_DATA_PORT,CLCD_D4_PIN,GET_BIT(Copy_u8Nipple, 0));
    DIO_EnumSetPinValue(CLCD_DATA_PORT,CLCD_D5_PIN,GET_BIT(Copy_u8Nipple, 1));
    DIO_EnumSetPinValue(CLCD_DATA_PORT,CLCD_D6_PIN,GET_BIT(Copy_u8Nipple, 2));
    DIO_EnumSetPinValue(CLCD_DATA_PORT,CLCD_D7_PIN,GET_BIT(Copy_u8Nipple, 3));
}

void CLCD_voidInit(void)
{
    _delay_ms(40);

#if CLCD_OP_MODE == EIGHT_BIT_MODE
    CLCD_voidSendCommand(0b00111000); // Function set: 2 lines, 5x7


#elif CLCD_OP_MODE == FOUR_BIT_MODE
    voidSendLCDHalfDataPort(0b0010);
    voidSendEnablePulse();
    voidSendLCDHalfDataPort(0b0010);
    voidSendEnablePulse();
    voidSendLCDHalfDataPort(0b1000);
    voidSendEnablePulse();



#endif
    CLCD_voidSendCommand(0x0C); /* Display on, cursor off, blink off */
    _delay_ms(1);

    CLCD_voidSendCommand(0b00000110); // Entry mode: increment, no shift
    _delay_ms(1);

    CLCD_voidSendCommand(1);          // Clear display
    _delay_ms(2);                     // <-- critical: give clear time to finish
}

void CLCD_voidSendCommand(u8 Copy_u8Command)
{   
    /**Set RS Pin to low for command mode */
    DIO_EnumSetPinValue(CLCD_CTRL_PORT,CLCD_RS_PIN,DIO_LOW);

    /**Send the command to data Pins. R/W is wired low on the kit. */
#if CLCD_OP_MODE == EIGHT_BIT_MODE
    DIO_EnumSetPortValue(CLCD_DATA_PORT,Copy_u8Command);
    voidSendEnablePulse();


#elif CLCD_OP_MODE == FOUR_BIT_MODE
    voidSendLCDHalfDataPort(Copy_u8Command>>4); /*Send the most 4bits on lcd*/
    voidSendEnablePulse();


    voidSendLCDHalfDataPort(Copy_u8Command); /*Send the least 4 bit on lcd*/
    voidSendEnablePulse();


#endif


 


}


void CLCD_voidSendData(u8 Copy_u8Data)
{
    /**Set RS Pin to high for data mode */
    DIO_EnumSetPinValue(CLCD_CTRL_PORT,CLCD_RS_PIN,DIO_HIGH);

    /**Send the data. R/W is wired low on the kit. */
#if CLCD_OP_MODE == EIGHT_BIT_MODE
    DIO_EnumSetPortValue(CLCD_DATA_PORT,Copy_u8Data);
    voidSendEnablePulse();


#elif CLCD_OP_MODE == FOUR_BIT_MODE
    voidSendLCDHalfDataPort(Copy_u8Data>>4); /*Send the most 4bits on lcd*/
    voidSendEnablePulse();


    voidSendLCDHalfDataPort(Copy_u8Data); /*Send the least 4 bit on lcd*/
    voidSendEnablePulse();


#endif

}

void CLCD_voidSendString(const char * Copy_chString)
{
    if(Copy_chString != NULL)
    {
        u8 Local_u8LoopCouner = 0u;
        while(Copy_chString[Local_u8LoopCouner] != '\0')
        {
            CLCD_voidSendData(Copy_chString[Local_u8LoopCouner]);
            Local_u8LoopCouner++;
        }
    }

}

void CLCD_voidGoToXY(u8 Copy_u8XPos, u8 Copy_u8YPos)
{
    u8 Local_u8DDRamAdd = 0u;

    if(Copy_u8YPos == 0u)
    {
        Local_u8DDRamAdd = Copy_u8XPos;
    }
    else if(Copy_u8YPos == 1u)
    {
        Local_u8DDRamAdd = 0x40 + Copy_u8XPos;
    }

    SET_BIT(Local_u8DDRamAdd,7);

    CLCD_voidSendCommand(Local_u8DDRamAdd);
}


void CLCD_voidSendCustomCharacter(u8 * Copy_u8Pattern, u8 Copy_u8PatternNumber, u8 Copy_u8XPos, u8 Copy_u8YPos)
{
    u8 Local_u8CGRamAdd = Copy_u8PatternNumber * 8u;

    u8 Local_u8LoopCounter;

    SET_BIT(Local_u8CGRamAdd, 6);

    /*Set CGRam Address*/
    CLCD_voidSendCommand(Local_u8CGRamAdd);

    for(Local_u8LoopCounter = 0; Local_u8LoopCounter < 8u; Local_u8LoopCounter++)
    {
        CLCD_voidSendData(Copy_u8Pattern[Local_u8LoopCounter]);
    }

    CLCD_voidGoToXY(Copy_u8XPos,Copy_u8YPos);

   /*Display The pattern Wrriten inside the CGRAM*/
    CLCD_voidSendData(Copy_u8PatternNumber);


}

void CLCD_voidSendNumber(s32 Copy_s32Number)
{
	char Local_chNumberArr[10];
	u8 Local_u8RightDigit;
	u8 Local_u8Counter=0;

	if (Copy_s32Number == 0)
	{
		CLCD_voidSendData('0');
		return ;
	}
	else if(Copy_s32Number < 0)
	{
		CLCD_voidSendData('-');
		Copy_s32Number *= -1;
	}
	while(Copy_s32Number != 0)
	{
		Local_u8RightDigit = Copy_s32Number%10;		/*Extract the right most digit*/
		Copy_s32Number /=10;						/*Get rid of the right most digit*/
		Local_chNumberArr[Local_u8Counter]= Local_u8RightDigit + '0'; /*convert to ascii value*/
		Local_u8Counter++;
	}
	while (Local_u8Counter > 0u)
	{
		Local_u8Counter--;
		CLCD_voidSendData((u8)Local_chNumberArr[Local_u8Counter]);
	}
}