#include "../../LIB/STD_TYPES.h"
#include "../../LIB/BIT_MATH.h"

#include "ADC_Private.h"
#include "ADC_Reg.h"
#include "ADC_Config.h"
#include "ADC_Interface.h"

void ADC_INIT(void)
{
    /*Configure the voltage referacne mode*/
#if ADC_REF_VOLT == AREF_REF
    CLR_BIT(ADMUX,ADMUX_REFS0);
    CLR_BIT(ADMUX,ADMUX_REFS1);
#elif ADC_REF_VOLT == AVCC_REF
    SET_BIT(ADMUX, ADMUX_REFS0);
    CLR_BIT(ADMUX,ADMUX_REFS1);
#elif ADC_REF_VOLT == INTERNAL_2560mV_REF
    SET_BIT(ADMUX,ADMUX_REFS0);
    SET_BIT(ADMUX,ADMUX_REFS1);
#else
    #error "Invaild ADC Referance voltage selection"
#endif
/*Configure the ADC Reseloution*/
#if ADC_RESELUTION == EGHIT_BIT
    SET_BIT(ADMUX, ADMUX_ADLAR);
#elif ADC_RESELUTION == TEN_BIT
    CLR_BIT(ADMUX, ADMUX_ADLAR);
#else 
    #error "Wrong ADC RESELUTION Configuration"

#endif

#if ADC_INT_STATE == ENABLED  
    SET_BIT(ADCSRA,ADCSRA_ADIE);
#elif ADC_INT_STATE == DISABLED
    CLR_BIT(ADCSRA,ADCSRA_ADIE);

#else 
    #error "Wrong ADC Interrupt state"
#endif

    /*Set the prescaler information*/
    ADCSRA &= PERSCALER_MASK;
    ADCSRA |= PERSECALER_VAL;


    /*ADC Enable*/
    SET_BIT(ADCSRA,ADCSRA_ADEN);

}

u16 ADC_u16GetChannelReading(u8 Copy_u8Channel)
{
    /*Configure the analog channel*/
    ADMUX &= CHANNEL_MASK;
    ADMUX |= Copy_u8Channel;


    /*Start converstion from analog to digital*/
    SET_BIT(ADCSRA,ADCSRA_ADSC);


    /*Wait untill converstion process is done*/
    while(GET_BIT(ADCSRA, ADCSRA_ADIF) == 0);


    /*(Clear/reset) the ADC Interrupt flag*/
    SET_BIT(ADCSRA,ADCSRA_ADIF);
#if ADC_RESELUTION == EGHIT_BIT
    return ADCH;
#elif ADC_RESELUTION == TEN_BIT
    return ADC;
#else 
    #error "Wrong ADC RES"
#endif
}