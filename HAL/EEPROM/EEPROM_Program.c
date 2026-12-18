#include "../../LIB/BIT_MATH.h"
#include "../../LIB/STD_TYPES.h"
#include "../../LIB/FCPU_Config.h"
#include <util/delay.h>

#include "../../MCAL/TWI/TWI_Interface.h"

#include "EEPROM_Interface.h"
#include "EEPROM_Config.h"
#include "EEPROM_Private.h"

void EEPROM_voidSendDataByte(u16 Copy_u16LocationAddress, u8 Copy_u8DataByte)
{
    u8 Local_u8AddressBacket;

    Local_u8AddressBacket = EEPROM_FIXED_ADDRESS | (u8)(((Copy_u16LocationAddress >> 8)& 0x07) << 1);

    /*Send Start condition*/
    TWI_EnumSendStartCondition();

    /*Send the address packet*/
    TWI_EnumSendSlaveAddressWithWrite(Local_u8AddressBacket);

    /*Send the rest of 8bit data location*/
    TWI_MasterWriteDataBytes((u8)Copy_u16LocationAddress);

    /*Send the data byte to memory location*/
    TWI_MasterWriteDataBytes(Copy_u8DataByte);


    /*Send Stop condition*/
    TWI_voidSendStopCondition();

    /*Delay until the write cycle is finished*/
    _delay_ms(10);


}

void EEPROM_voidu8ReadDataByte(u16 Copy_u16LocationAddress, u8 *Copy_pu8DataByte)
{
    u8 Local_u8AddressBacket ;

    if (Copy_pu8DataByte == NULL)
    {
        return;
    }
    *Copy_pu8DataByte = 0u;

    Local_u8AddressBacket = EEPROM_FIXED_ADDRESS | (u8)((Copy_u16LocationAddress >> 8)& 0x07);   

    /*Send Start condition*/
    TWI_EnumSendStartCondition();

    /*Send the address packet*/
    TWI_EnumSendSlaveAddressWithWrite(Local_u8AddressBacket);

    /*Send the rest of 8bit data location*/
    TWI_MasterWriteDataBytes((u8)Copy_u16LocationAddress);


    /*Repeated Start*/
    TWI_EnumSendRepeatedStart();

    /*Send slave address backet with read req*/
    TWI_EnumSendSlaveAddressWithRead(Local_u8AddressBacket);

    TWI_MasterReadDataBytes(Copy_pu8DataByte);

    /*Stop Condition*/
    TWI_voidSendStopCondition();


}

u8 EEPROM_u8Ping(void)
{
    if (TWI_EnumSendStartCondition() != NoError)
    {
        return 0u;
    }

    if (TWI_EnumSendSlaveAddressWithWrite(EEPROM_FIXED_ADDRESS) != NoError)
    {
        TWI_voidSendStopCondition();
        return 0u;
    }

    TWI_voidSendStopCondition();
    _delay_ms(2);
    return 1u;
}