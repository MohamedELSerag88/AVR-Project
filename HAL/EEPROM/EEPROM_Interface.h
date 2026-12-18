#ifndef EEPROM_INTERFACE_H
#define EEPROM_INTERFACE_H


void EEPROM_voidSendDataByte(u16 Copy_u16LocationAddress, u8 Copy_u8DataByte);

void EEPROM_voidu8ReadDataByte(u16 Copy_u16LocationAddress, u8 *Copy_pu8DataByte);

/* 1 when the 24C16 acknowledges block 0, otherwise 0. */
u8 EEPROM_u8Ping(void);

#endif 