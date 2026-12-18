#include "../../LIB/STD_TYPES.h"
#include "../../LIB/BIT_MATH.h"
#include "../../LIB/FCPU_Config.h"
#include <util/delay.h>

#include "TWI_Interface.h"
#include "TWI_Config.h"
#include "TWI_Private.h"
#include "TWI_Reg.h"

/* TWINT is cleared by writing 1. A full register write also keeps TWEN set. */
#define TWI_TWCR_GO     ((1u << TWCR_TWINT) | (1u << TWCR_TWEN))
#define TWI_TWCR_START  ((1u << TWCR_TWINT) | (1u << TWCR_TWSTA) | (1u << TWCR_TWEN))
#define TWI_TWCR_STOP   ((1u << TWCR_TWINT) | (1u << TWCR_TWSTO) | (1u << TWCR_TWEN))

static u8 TWI_u8WaitInt(void)
{
    u32 Local_u32Guard = 60000UL;

    while (GET_BIT(TWCR, TWCR_TWINT) == 0u)
    {
        if (Local_u32Guard == 0u)
        {
            return 0u;
        }
        Local_u32Guard--;
    }
    return 1u;
}

void TWI_voidMasterInit(u8 Copy_u8Address)
{
    u16 Local_u16Twbr;

    if(Copy_u8Address != 0u)
    {
        TWAR = Copy_u8Address;
    }

    /* Prescaler 1, about 100 kHz, so a 4, 8, or 16 MHz crystal still talks to the 24C16. */
    CLR_BIT(TWSR,TWSR_TWPS0);
    CLR_BIT(TWSR, TWSR_TWPS1);

#if (F_CPU / 1000UL) <= 1600UL
    Local_u16Twbr = 1u;
#else
    Local_u16Twbr = (u16)(((F_CPU / 100000UL) - 16UL) / 2UL);
    if (Local_u16Twbr > 255u)
    {
        Local_u16Twbr = 255u;
    }
#endif
    TWBR = (u8)Local_u16Twbr;

    TWCR = (1u << TWCR_TWEN);
}
void TWI_voidSlaveInit(u8 Copy_u8Address)
{
    /*Set node address*/
    TWAR = Copy_u8Address << 1u;

      /*Enable TWI*/
    TWCR = (1u << TWCR_TWEN);

}

TWI_ErrorState_t TWI_EnumSendStartCondition(void)
{
    TWI_ErrorState_t Local_Error = NoError;

    TWCR = TWI_TWCR_START;

    if (TWI_u8WaitInt() == 0u)
    {
        return StartCondErr;
    }

    if((TWSR & STATUS_BITS_MASK) != START_ACK)
    {
        Local_Error = StartCondErr;
    }
    return Local_Error;
}

TWI_ErrorState_t TWI_EnumSendRepeatedStart(void)
{
    TWI_ErrorState_t Local_Error = NoError;

    TWCR = TWI_TWCR_START;

    if (TWI_u8WaitInt() == 0u)
    {
        return RepStartErr;
    }

    if((TWSR & STATUS_BITS_MASK) != REP_START_ACK)
    {
        Local_Error = RepStartErr;
    }
    return Local_Error;
}

TWI_ErrorState_t TWI_EnumSendSlaveAddressWithWrite(u8 Copy_u8SlaveAddress)
{
    TWI_ErrorState_t Local_Error = NoError;

    TWDR = (u8)(Copy_u8SlaveAddress << 1u);
    TWCR = TWI_TWCR_GO;

    if (TWI_u8WaitInt() == 0u)
    {
        return SlaveAddWithWriteErr;
    }

    if((TWSR & STATUS_BITS_MASK) != SLAVE_ADD_AND_WR_ACK)
    {
        Local_Error = SlaveAddWithWriteErr;
    }

    return Local_Error;
}
TWI_ErrorState_t TWI_EnumSendSlaveAddressWithRead(u8 Copy_u8SlaveAddress)
{
    TWI_ErrorState_t Local_Error = NoError;

    /* Bit 0 is the read direction. The old driver cleared it and the EEPROM never answered. */
    TWDR = (u8)((Copy_u8SlaveAddress << 1u) | 1u);
    TWCR = TWI_TWCR_GO;

    if (TWI_u8WaitInt() == 0u)
    {
        return SlaveAddWithReadErr;
    }

    if((TWSR & STATUS_BITS_MASK) != SLAVE_ADD_AND_RD_ACK)
    {
        Local_Error = SlaveAddWithReadErr;
    }

    return Local_Error;
}
TWI_ErrorState_t TWI_MasterWriteDataBytes(u8 Copy_u8DataByte)
{
    TWI_ErrorState_t Local_Error = NoError;

    TWDR = Copy_u8DataByte;
    TWCR = TWI_TWCR_GO;

    if (TWI_u8WaitInt() == 0u)
    {
        return MasterWriteByteWithAckErr;
    }

    if((TWSR & STATUS_BITS_MASK) != MSTR_WR_BYTE_ACK)
    {
        Local_Error = MasterWriteByteWithAckErr;
    }

    return Local_Error;
}
TWI_ErrorState_t TWI_MasterReadDataBytes(u8* Copy_u8DataByte)
{
    TWI_ErrorState_t Local_Error = NoError;

    if(Copy_u8DataByte != NULL)
    {
        /* TWEA stays 0, so this single byte is NACKed and the EEPROM releases the bus. */
        TWCR = TWI_TWCR_GO;

        if (TWI_u8WaitInt() == 0u)
        {
            return MasterReadByteWithAckErr;
        }

        if((TWSR & STATUS_BITS_MASK) != MSTR_RD_BYTE_WITH_NACK)
        {
            Local_Error = MasterReadByteWithAckErr;
        }
        else
        {
            *Copy_u8DataByte = TWDR;
        }
    }
    else
    {
        Local_Error = NullPtrError;
    }

    return Local_Error;
}



void TWI_voidSendStopCondition(void)
{
    TWCR = TWI_TWCR_STOP;
    _delay_us(100);
}
