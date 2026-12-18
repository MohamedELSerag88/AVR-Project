#ifndef SSD_INTERFACE_H
#define SSD_INTERFACE_H

#define ZERO    0x3F
#define ONE     0x06
#define TWO     0x5B
#define THREE   0x4F

void SEVSEG_voidDisplayNumbe(u8 Local_u8Number);

void SEVSEG_voidDisplayChar(u8 Local_u8Char); 

void SEVSEG_voidCountUp(u8 Local_u8Start, u8 Local_u8End, const u16 Local_u16Delay);

void SEVSEG_voidCountDown(u8 Local_u8Start, u8 Local_u8End, const u16 Local_u16Delay);





#endif // !SSD_INTERFACE_H