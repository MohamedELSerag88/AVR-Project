#include "../../LIB/BIT_MATH.h"
#include "../../LIB/STD_TYPES.h"


#include "SPI_Reg.h"
#include "SPI_Config.h"
#include "SPI_Interface.h"
#include "SPI_Private.h"


void SPI_voidInit(void)
{

#if SPI_NODE == MASTER
    SET_BIT(SPCR, SPCR_MSTR);
#elif SPI_NODE == SALVE
    CLR_BIT(SPCR,SPCR_MSTR);
#else
#error "Wrong SPI_NODE Option"
#endif

#if SPI_NODE == MASTER
    SET_BIT(SPCR, SPCR_SPR0);
    SET_BIT(SPCR,SPCR_SPR1);
    CLR_BIT(SPSR,SPSR_SPI2X);
#endif


/*SPI Enable*/
    SET_BIT(SPCR,SPCR_SPE);

}

u8 SPI_u8Transecive(u8 Copy_u8Data)
{
    SPDR = Copy_u8Data;
    while(GET_BIT(SPSR,SPSR_SPIF) == 0);
    return SPDR;

}