#include "../../LIB/STD_TYPES.h"
#include "../../LIB/BIT_MATH.h"


#include "EXIT_Private.h"
#include "EXIT_Interface.h"
#include "EXIT_Reg.h"
#include "EXIT_Config.h"

static void (*EXIT_pfINTCallBackFunc[3])(void)={NULL};

void EXIT_voidINT0Init(void)
{
  /*Check INIT0 Sense Control*/

#if EXIT_INT0_SENSE == LOW_LEVEL
    CLR_BIT(MCUCR,MCUCR_ISC00);
    CLR_BIT(MCUCR,MCUCR_ISC01);
#elif EXIT_INT0_SENSE == ON_CHANGE
    SET_BIT(MCUCR,MCUCR_ISC00);
    CLR_BIT(MCUCR,MCUCR_ISC01);
#elif EXIT_INT0_SENSE == FALLING_EDGE
    CLR_BIT(MCUCR,MCUCR_ISC00);
    SET_BIT(MCUCR,MCUCR_ISC01);

#elif EXIT_INT0_SENSE == RISING_EDGE
    SET_BIT(MCUCR,MCUCR_ISC00);
    SET_BIT(MCUCR,MCUCR_ISC01);
#else
#error "Wrong EXIT_INT0_SENSE Configuration Options"
#endif

#if EXIT_INT0_INITAL_STATE == ENABLED
    SET_BIT(GICR,GICR_INT0);
#elif EXIT_INT0_INITAL_STATE == DISABLED
    CLR_BIT(GICR,GICR_INT0);
#error "Wrong EXIT_INT0_INITAL_STATE Configuration Option"
#endif
}


void EXIT_voidINT1Init(void)
{
  /*Check INIT1 Sense Control*/

#if EXIT_INT1_SENSE == LOW_LEVEL
    CLR_BIT(MCUCR,MCUCR_ISC10);
    CLR_BIT(MCUCR,MCUCR_ISC11);
#elif EXIT_INT1_SENSE == ON_CHANGE
    SET_BIT(MCUCR,MCUCR_ISC10);
    CLR_BIT(MCUCR,MCUCR_ISC11);
#elif EXIT_INT1_SENSE == FALLING_EDGE
    CLR_BIT(MCUCR,MCUCR_ISC10);
    SET_BIT(MCUCR,MCUCR_ISC11);

#elif EXIT_INT1_SENSE == RISING_EDGE
    SET_BIT(MCUCR,MCUCR_ISC10);
    SET_BIT(MCUCR,MCUCR_ISC11);
#else
#error "Wrong EXIT_INT0_SENSE Configuration Options"
#endif   

#if EXIT_INT1_INITAL_STATE == ENABLED
    SET_BIT(GICR,GICR_INT1);
#elif EXIT_INT1_INITAL_STATE == DISABLED
    CLR_BIT_BIT(GICR,GICR_INT1);
#error "Wrong EXIT_INT1_INITAL_STATE Configuration Option"
#endif
}

void EXIT_voidINT2Init(void)
{

#if EXIT_INT2_SENSE == FALLING_EDGE
    CLR_BIT(MCUCSR,MCUCSR_ISC2);

#elif EXIT_INT2_SENSE == RISING_EDGE
    SET_BIT(MCUCSR,MCUCSR_ISC2);
#else
#error "Wrong EXIT_INT0_SENSE Configuration Options"
#endif   

#if EXIT_INT2_INITAL_STATE == ENABLED
    SET_BIT(GICR,GICR_INT2);
#elif EXIT_INT2_INITAL_STATE == DISABLED
    CLR_BIT_BIT(GICR,GICR_INT2);
#error "Wrong EXIT_INT2_INITAL_STATE Configuration Option"
#endif
}


EIXT_ERORR_ST EXIT_EnumSetSenceControl(u8 Copy_u8IntNumber, u8 Copy_u8Sense)
{
    u8 EXIT_u8ErrorState = OK;

    switch(Copy_u8IntNumber)
    {
        case EXIT_INT0:
            switch(Copy_u8Sense)
            {
                case LOW_LEVEL:      CLR_BIT(MCUCR,MCUCR_ISC00);CLR_BIT(MCUCR,MCUCR_ISC01);break;
                case ON_CHANGE:      SET_BIT(MCUCR,MCUCR_ISC00);CLR_BIT(MCUCR,MCUCR_ISC01);break;
                case FALLING_EDGE:   CLR_BIT(MCUCR,MCUCR_ISC00);SET_BIT(MCUCR,MCUCR_ISC01);break;
                case RISING_EDGE:    SET_BIT(MCUCR,MCUCR_ISC00);SET_BIT(MCUCR,MCUCR_ISC01);break;
                default: EXIT_u8ErrorState = NOK;
            }
            break;
        case EXIT_INT1:
            switch(Copy_u8Sense)
            {
                case LOW_LEVEL:      CLR_BIT(MCUCR,MCUCR_ISC10);CLR_BIT(MCUCR,MCUCR_ISC11);break;
                case ON_CHANGE:      SET_BIT(MCUCR,MCUCR_ISC10);CLR_BIT(MCUCR,MCUCR_ISC11);break;
                case FALLING_EDGE:   CLR_BIT(MCUCR,MCUCR_ISC10);SET_BIT(MCUCR,MCUCR_ISC11);break;
                case RISING_EDGE:    SET_BIT(MCUCR,MCUCR_ISC10);SET_BIT(MCUCR,MCUCR_ISC11);break;
                default: EXIT_u8ErrorState = NOK;
            }
            break;
        case EXIT_INT2:
            switch(Copy_u8Sense)
            {
                case FALLING_EDGE: CLR_BIT(MCUCSR,MCUCSR_ISC2);break;
                case RISING_EDGE:  SET_BIT(MCUCSR,MCUCSR_ISC2);break;
                default: EXIT_u8ErrorState = NOK;
            }
            break;
            default: EXIT_u8ErrorState = NOK;

    }

    return EXIT_u8ErrorState;

}

EIXT_ERORR_ST EXIT_EnumEnableInterrupt(u8 Copy_u8IntNumber)
{
    u8 EXIT_u8ErrorState = OK;

    switch(Copy_u8IntNumber)
    {
        case EXIT_INT0:SET_BIT(GICR,GICR_INT0);break;
        case EXIT_INT1:SET_BIT(GICR,GICR_INT1);break;
        case EXIT_INT2:SET_BIT(GICR,GICR_INT2);break;
        default:EXIT_u8ErrorState = NOK;
    }

    return EXIT_u8ErrorState;
}
EIXT_ERORR_ST EXIT_EnumDisableInterrupt(u8 Copy_u8IntNumber)
{
    u8 EXIT_u8ErrorState = OK;

    switch(Copy_u8IntNumber)
    {
        case EXIT_INT0:CLR_BIT(GICR,GICR_INT0);break;
        case EXIT_INT1:CLR_BIT(GICR,GICR_INT1);break;
        case EXIT_INT2:CLR_BIT(GICR,GICR_INT2);break;
        default:EXIT_u8ErrorState = NOK;
    }

    return EXIT_u8ErrorState;
}

EIXT_ERORR_ST EXIT_EnumSetCallback(void(*Copy_pfCallBackFunc)(void), u8 Copy_u8IntNumber)
{
    u8 EXIT_u8ErrorState = OK;

    if(Copy_pfCallBackFunc != NULL)
    {
        EXIT_pfINTCallBackFunc[Copy_u8IntNumber] = Copy_pfCallBackFunc;
        /*                           EXIT_INT0*   = &LED_ON */
    }
    else
    {
        EXIT_u8ErrorState = NOK;
    }

    return EXIT_u8ErrorState;
}


void __vector_1 (void) __attribute__((signal));
void __vector_1(void)
{
  if(EXIT_pfINTCallBackFunc[EXIT_INT0]!=NULL)
  {
    EXIT_pfINTCallBackFunc[EXIT_INT0]();
  }
  else
  {
    //Do Nothing
  }
}

void __vector_2 (void) __attribute__((signal));
void __vector_2(void)
{
  if(EXIT_pfINTCallBackFunc[EXIT_INT1]!= NULL)
  {
    EXIT_pfINTCallBackFunc[EXIT_INT1]();
  }
  else
  {
    //Do Nothing
  }
}


void __vector_3 (void) __attribute__((signal));
void __vector_3(void)
{
   if(EXIT_pfINTCallBackFunc[EXIT_INT2] != NULL)
   {
        EXIT_pfINTCallBackFunc[EXIT_INT2]();
   }
   else
   {
        // Do nothing
   }
}