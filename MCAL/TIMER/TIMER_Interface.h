#ifndef TIMER_INTERFACE_H
#define TIMER_INTERFACE_H

void TIMER_voidInitTick(void);
u32 TIMER_u32GetMillis(void);

void TIMER_voidInitDimmer(void);
void TIMER_voidSetDimmer(u8 Copy_u8Percent);

void TIMER_voidInitServo(void);
void TIMER_voidSetServoAngle(u8 Copy_u8Angle);

#endif
