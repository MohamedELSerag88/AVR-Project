#ifndef EXIT_INTERFACE_H
#define EXIT_INTERFACE_H



typedef enum
{
    OK,
    NOK
}EIXT_ERORR_ST;


void EXIT_voidINT0Init(void);
void EXIT_voidINT1Init(void);
void EXIT_voidINT2Init(void);

EIXT_ERORR_ST EXIT_EnumSetSenceControl(u8 Copy_u8IntNumber, u8 Copy_u8Sense);
EIXT_ERORR_ST EXIT_EnumEnableInterrupt(u8 Copy_u8IntNumber);
EIXT_ERORR_ST EXIT_EnumDisableInterrupt(u8 Copy_u8IntNumber);

EIXT_ERORR_ST EXIT_EnumSetCallback(void(*Copy_pfCallBackFunc)(void), u8 Copy_u8IntNumber);



#endif 