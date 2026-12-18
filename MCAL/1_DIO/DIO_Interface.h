#ifndef DIO_INTERFACE_H
#define DIO_INTERFACE_H

/*macros for DIO Ports*/
#define DIO_PORTA	0u
#define DIO_PORTB	1u
#define DIO_PORTC	2u
#define DIO_PORTD	3u


/*macros for DIO pins*/
#define DIO_PIN0	0u
#define DIO_PIN1	1u
#define DIO_PIN2	2u
#define DIO_PIN3	3u
#define DIO_PIN4	4u
#define DIO_PIN5	5u
#define DIO_PIN6	6u
#define DIO_PIN7	7u


/*macros for DIO Directions*/
#define DIO_INPUT	0u
#define DIO_OUTPUT	1u
#define DIO_PORT_INPUT 0x00
#define DIO_PORT_OUTPUT 0xFF



/*macros for DIO Values*/
#define DIO_LOW		  0u
#define DIO_HIGH	  1u
#define DIO_PORT_LOW  0x00u
#define DIO_PORT_HIGH 0xFFu	

typedef enum 
{
	DIO_INVAILD_PIN,
	DIO_INVAILD_PORT,
	DIO_INVAIL_DIR,
	DIO_INVAIL_VALUE,
	DIO_OK,
	DIO_NOK
}DIO_Erros;

DIO_Erros DIO_EnumSetPinDirection(u8 Copy_u8Port, u8 Copy_u8Pin, u8 Copy_u8Direction);
DIO_Erros DIO_EnumSetPinValue(u8 Copy_u8Port, u8 Copy_u8Pin, u8 Copy_u8Value);
DIO_Erros DIO_EnumGetPinValue(u8 Copy_u8Port, u8 Copy_u8Pin, u8 * Copy_ptrPinValue);

DIO_Erros DIO_EnumSetPortDirection(u8 Copy_u8Port, u8 Copy_u8Direction);
DIO_Erros DIO_EnumSetPortValue(u8 Copy_u8Port, u8 Copy_u8Value);
DIO_Erros DIO_EnumTooglePinValue(u8 Copy_u8Port, u8 Copy_u8Pin);



#endif // !DIO_INTERFACE_H