#include "../../LIB/STD_TYPES.h"
#include "../../LIB/BIT_MATH.h"

#include "GIE_Interface.h"
#include "GIE_Reg.h"


void GIE_voidEnableGlobal(void)
{
    SET_BIT(SREG,SREG_I);
}
void GIE_voidDisalbeGlobal(void)
{
    CLR_BIT(SREG,SREG_I);
}