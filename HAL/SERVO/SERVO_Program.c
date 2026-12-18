#include "../../LIB/STD_TYPES.h"
#include "../../MCAL/TIMER/TIMER_Interface.h"

#include "SERVO_Config.h"
#include "SERVO_Private.h"
#include "SERVO_Interface.h"

void SERVO_voidInit(void)
{
    TIMER_voidInitServo();
    SERVO_voidSetAngle(SERVO_CLOSED);
}

void SERVO_voidSetAngle(u8 Copy_u8Angle)
{
    TIMER_voidSetServoAngle(Copy_u8Angle);
}
