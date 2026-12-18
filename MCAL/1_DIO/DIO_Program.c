#include "../../LIB/STD_TYPES.h"
#include "../../LIB/BIT_MATH.h"

#include "DIO_COnfig.h"
#include "DIO_Interface.h"
#include "DIO_Private.h"
#include "DIO_Reg.h"
#include "../2_PORT/PORT_Reg.h"
#include "../2_PORT/PORT_Interface.h"




DIO_Erros DIO_EnumSetPinValue(u8 Copy_u8Port, u8 Copy_u8Pin, u8 Copy_u8Value)
{
	DIO_Erros Local_EnumErrorState = DIO_OK;

	if(Copy_u8Pin<=DIO_PIN7)
	{
		if(Copy_u8Value == DIO_LOW)
		{
			switch(Copy_u8Port)
			{
				case DIO_PORTA:CLR_BIT(PORTA,Copy_u8Pin);break;
				case DIO_PORTB:CLR_BIT(PORTB,Copy_u8Pin);break;
				case DIO_PORTC:CLR_BIT(PORTC,Copy_u8Pin);break;
				case DIO_PORTD:CLR_BIT(PORTD,Copy_u8Pin);break;
				default:Local_EnumErrorState = DIO_INVAILD_PORT;break;
			}
		}
		else if(Copy_u8Value == DIO_HIGH)
		{
			switch(Copy_u8Port)
			{
				case DIO_PORTA:SET_BIT(PORTA,Copy_u8Pin);break;
				case DIO_PORTB:SET_BIT(PORTB,Copy_u8Pin);break;
				case DIO_PORTC:SET_BIT(PORTC,Copy_u8Pin);break;
				case DIO_PORTD:SET_BIT(PORTD,Copy_u8Pin);break;
				default:Local_EnumErrorState = DIO_INVAILD_PORT;break;
			}
		}
		else
		{
			Local_EnumErrorState = DIO_INVAIL_DIR;
		}
		
	}
	else
	{
		Local_EnumErrorState = DIO_INVAILD_PIN;
	}




	return Local_EnumErrorState;
}

DIO_Erros DIO_EnumGetPinValue(u8 Copy_u8Port, u8 Copy_u8Pin, u8 * Copy_ptrPinValue)
{
	DIO_Erros Local_EnumErrorState = DIO_OK;
	if(Copy_u8Pin<=DIO_PIN7)
	{
		switch(Copy_u8Port)
		{
			case DIO_PORTA: *Copy_ptrPinValue = GET_BIT(PINA,Copy_u8Pin);break;
			case DIO_PORTB: *Copy_ptrPinValue = GET_BIT(PINB,Copy_u8Pin);break;
			case DIO_PORTC: *Copy_ptrPinValue = GET_BIT(PINC,Copy_u8Pin);break;
			case DIO_PORTD: *Copy_ptrPinValue = GET_BIT(PIND,Copy_u8Pin);break;
			default: Local_EnumErrorState = DIO_INVAILD_PORT;break;
		}
	}
	else
	{
		Local_EnumErrorState = DIO_INVAILD_PIN;
	}




	return Local_EnumErrorState;
}





DIO_Erros DIO_EnumSetPortValue(u8 Copy_u8Port, u8 Copy_u8Value)
{
	DIO_Erros Local_EnumErrorState = DIO_OK;

	switch(Copy_u8Port)
	{
		case DIO_PORTA: PORTA = Copy_u8Value; break;
		case DIO_PORTB: PORTB = Copy_u8Value; break;
		case DIO_PORTC: PORTC = Copy_u8Value; break;
		case DIO_PORTD: PORTD = Copy_u8Value; break;
		default: Local_EnumErrorState = DIO_INVAILD_PORT; break;
	}

	return Local_EnumErrorState;
}

DIO_Erros DIO_EnumTooglePinValue(u8 Copy_u8Port, u8 Copy_u8Pin)
{
	DIO_Erros Local_EnumErrorState = DIO_OK;

	if (Copy_u8Pin <= DIO_PIN7)
	{
		switch (Copy_u8Port)
		{
			case DIO_PORTA: TOG_BIT(PORTA, Copy_u8Pin); break;
			case DIO_PORTB: TOG_BIT(PORTB, Copy_u8Pin); break;
			case DIO_PORTC: TOG_BIT(PORTC, Copy_u8Pin); break;
			case DIO_PORTD: TOG_BIT(PORTD, Copy_u8Pin); break;
			default: Local_EnumErrorState = DIO_NOK; break;
		}
	}
	else
	{
		Local_EnumErrorState = DIO_NOK;
	}

	return Local_EnumErrorState;
}