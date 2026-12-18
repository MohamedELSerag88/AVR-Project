#ifndef TWI_INTERFACE_H
#define TWI_INTERFACE_H


typedef enum{
    NoError,
    NullPtrError,
    StartCondErr,
    RepStartErr,
    SlaveAddWithWriteErr,
    SlaveAddWithReadErr,
    MasterWriteByteWithAckErr,
    MasterReadByteWithAckErr
}TWI_ErrorState_t;

void TWI_voidMasterInit(u8 Copy_u8Address);
void TWI_voidSlaveInit(u8 Copy_u8Address);

TWI_ErrorState_t TWI_EnumSendStartCondition(void);
TWI_ErrorState_t TWI_EnumSendRepeatedStart(void);
TWI_ErrorState_t TWI_EnumSendSlaveAddressWithWrite(u8 Copy_u8SlaveAddress);
TWI_ErrorState_t TWI_EnumSendSlaveAddressWithRead(u8 Copy_u8SlaveAddress);
TWI_ErrorState_t TWI_MasterWriteDataBytes(u8 Copy_u8DataByte);
TWI_ErrorState_t TWI_MasterReadDataBytes(u8* Copy_u8DataByte);

void TWI_voidSendStopCondition(void);


#endif 