#ifndef CLCD_PRIVATE_H
#define CLCD_PRIVATE_H

#define EIGHT_BIT_MODE      1u
#define FOUR_BIT_MODE       2u


static void voidSendEnablePulse(void);
static void voidSendLCDHalfDataPort(u8 Copy_u8Nipple);

#endif