#include "../LIB/STD_TYPES.h"

#include "../MCAL/1_DIO/DIO_Interface.h"
#include "../MCAL/GIE/GIE_Interface.h"
#include "../MCAL/ADC/ADC_Interface.h"
#include "../MCAL/USART/USART_Interface.h"
#include "../MCAL/TWI/TWI_Interface.h"
#include "../MCAL/TIMER/TIMER_Interface.h"

#include "../HAL/CLCD/CLCD_Interface.h"
#include "../HAL/Keypad/KPD_Interface.h"
#include "../HAL/EEPROM/EEPROM_Interface.h"
#include "../HAL/UART/UART_Interface.h"
#include "../HAL/SERVO/SERVO_Interface.h"
#include "../HAL/SERVO/SERVO_Config.h"
#include "../HAL/LM35/LM35_Interface.h"

#include "HOME_Config.h"
#include "HOME_Interface.h"

typedef enum
{
    HOME_LOGGED_OUT = 0,
    HOME_LOCAL_USER,
    HOME_REMOTE_USER,
    HOME_REMOTE_ADMIN,
    HOME_ALARM
} HOME_State_t;

typedef enum
{
    UI_IDLE = 0,
    UI_LOGIN_NAME,
    UI_LOGIN_PASS,
    UI_ADD_NAME,
    UI_ADD_PASS,
    UI_DIMMER,
    UI_HOLD
} HOME_Ui_t;

typedef enum
{
    UART_USER = 0,
    UART_PASS,
    UART_CMD,
    UART_NEW_NAME,
    UART_NEW_PASS,
    UART_DEL_NAME
} HOME_Uart_t;

static const u8 HOME_u8LampPort[5] =
{
    DIO_PORTC, DIO_PORTC, DIO_PORTD, DIO_PORTC, DIO_PORTC
};

static const u8 HOME_u8LampPin[5] =
{
    DIO_PIN2, DIO_PIN7, DIO_PIN6, DIO_PIN3, DIO_PIN4
};

static HOME_State_t HOME_eState = HOME_LOGGED_OUT;
static HOME_Ui_t HOME_eUi = UI_IDLE;
static HOME_Uart_t HOME_eUart = UART_USER;

static u8 HOME_u8Lamp[5] = {0u, 0u, 0u, 0u, 0u};
static u8 HOME_u8Dimmer = 0u;
static u8 HOME_u8DoorOpen = 0u;
static u8 HOME_u8AcOn = 0u;
static u8 HOME_u8Temp = 0u;
static u8 HOME_u8Fails = 0u;
static u8 HOME_u8EepromOk = 1u;
static u8 HOME_u8AlarmDrawn = 0u;
static u8 HOME_u8StatusValid = 0u;
static u8 HOME_u8ShownLamp[5];
static u8 HOME_u8ShownDim;
static u8 HOME_u8ShownDoor;
static u8 HOME_u8ShownAc;
static u8 HOME_u8ShownTemp;

static u8 HOME_u8EntryIsAdd = 0u;
static char HOME_chName[HOME_NAME_LEN + 1u];
static char HOME_chPass[HOME_PASS_LEN + 1u];
static u8 HOME_u8NameLen = 0u;
static u8 HOME_u8PassLen = 0u;
static u32 HOME_u32LastDigitMs = 0u;
static u32 HOME_u32HoldStart = 0u;

static char HOME_chUartName[HOME_NAME_LEN + 1u];
static u8 HOME_u8UartBad = 0u;

static u8 HOME_u8RawKey = 0u;
static u8 HOME_u8StableKey = 0u;
static u32 HOME_u32RawMs = 0u;
static u32 HOME_u32TempMs = 0u;

static u8 HOME_u8StrLen(const char *Copy_pchText)
{
    u8 Local_u8Len = 0u;

    while (Copy_pchText[Local_u8Len] != 0)
    {
        Local_u8Len++;
    }
    return Local_u8Len;
}

static u8 HOME_u8StrEq(const char *Copy_pchA, const char *Copy_pchB)
{
    while (*Copy_pchA != 0 && *Copy_pchA == *Copy_pchB)
    {
        Copy_pchA++;
        Copy_pchB++;
    }
    return (*Copy_pchA == *Copy_pchB) ? 1u : 0u;
}

static u8 HOME_u8Starts(const char *Copy_pchText, const char *Copy_pchPrefix)
{
    while (*Copy_pchPrefix != 0)
    {
        if (*Copy_pchText != *Copy_pchPrefix)
        {
            return 0u;
        }
        Copy_pchText++;
        Copy_pchPrefix++;
    }
    return 1u;
}

static void HOME_voidTrim(char *Copy_pchText)
{
    u8 Local_u8Read = 0u;
    u8 Local_u8Write = 0u;

    while (Copy_pchText[Local_u8Read] == ' ')
    {
        Local_u8Read++;
    }

    while (Copy_pchText[Local_u8Read] != 0)
    {
        Copy_pchText[Local_u8Write] = Copy_pchText[Local_u8Read];
        Local_u8Write++;
        Local_u8Read++;
    }
    Copy_pchText[Local_u8Write] = 0;

    while (Local_u8Write > 0u && Copy_pchText[Local_u8Write - 1u] == ' ')
    {
        Local_u8Write--;
        Copy_pchText[Local_u8Write] = 0;
    }
}

static u8 HOME_u8ParsePercent(const char *Copy_pchText, u8 *Copy_pu8Value)
{
    u16 Local_u16Value = 0u;

    if (Copy_pchText[0] == 0)
    {
        return 0u;
    }

    while (*Copy_pchText != 0)
    {
        if (*Copy_pchText < '0' || *Copy_pchText > '9')
        {
            return 0u;
        }
        Local_u16Value = (u16)((Local_u16Value * 10u) + (u16)(*Copy_pchText - '0'));
        if (Local_u16Value > 100u)
        {
            return 0u;
        }
        Copy_pchText++;
    }

    *Copy_pu8Value = (u8)Local_u16Value;
    return 1u;
}

static void HOME_voidLcdLine(u8 Copy_u8Row, const char *Copy_pchText)
{
    u8 Local_u8Index = 0u;

    CLCD_voidGoToXY(0u, Copy_u8Row);
    while (Copy_pchText[Local_u8Index] != 0 && Local_u8Index < 16u)
    {
        CLCD_voidSendData((u8)Copy_pchText[Local_u8Index]);
        Local_u8Index++;
    }
    while (Local_u8Index < 16u)
    {
        CLCD_voidSendData(' ');
        Local_u8Index++;
    }
}

static u8 HOME_u8SendStr(const char *Copy_pchText)
{
    u8 Local_u8Index = 0u;

    while (Copy_pchText[Local_u8Index] != 0 && Local_u8Index < 16u)
    {
        CLCD_voidSendData((u8)Copy_pchText[Local_u8Index]);
        Local_u8Index++;
    }
    return Local_u8Index;
}

static void HOME_voidPad(u8 Copy_u8Count)
{
    while (Copy_u8Count > 0u)
    {
        CLCD_voidSendData(' ');
        Copy_u8Count--;
    }
}

static u8 HOME_u8Digits(u16 Copy_u16Value)
{
    if (Copy_u16Value >= 100u)
    {
        return 3u;
    }
    if (Copy_u16Value >= 10u)
    {
        return 2u;
    }
    return 1u;
}

static void HOME_voidShowHold(const char *Copy_pchLine0, const char *Copy_pchLine1)
{
    HOME_voidLcdLine(0u, Copy_pchLine0);
    HOME_voidLcdLine(1u, Copy_pchLine1);
    HOME_eUi = UI_HOLD;
    HOME_u32HoldStart = TIMER_u32GetMillis();
}

static void HOME_voidUiIdle(void)
{
    HOME_eUi = UI_IDLE;
    HOME_u8StatusValid = 0u;
}

static void HOME_voidSetDimmer(u8 Copy_u8Percent)
{
    if (Copy_u8Percent > 100u)
    {
        Copy_u8Percent = 100u;
    }
    HOME_u8Dimmer = Copy_u8Percent;
    TIMER_voidSetDimmer(Copy_u8Percent);
}

static void HOME_voidToggleLamp(u8 Copy_u8Index)
{
    HOME_u8Lamp[Copy_u8Index] ^= 1u;
    DIO_EnumSetPinValue(HOME_u8LampPort[Copy_u8Index], HOME_u8LampPin[Copy_u8Index],
                        HOME_u8Lamp[Copy_u8Index] ? DIO_HIGH : DIO_LOW);
}

static void HOME_voidSetAc(u8 Copy_u8On)
{
    HOME_u8AcOn = Copy_u8On;
    if (Copy_u8On != 0u)
    {
        DIO_EnumSetPinValue(DIO_PORTC, DIO_PIN5, DIO_HIGH);
        DIO_EnumSetPinValue(DIO_PORTC, DIO_PIN6, DIO_LOW);
        DIO_EnumSetPinValue(DIO_PORTD, DIO_PIN4, DIO_HIGH);
    }
    else
    {
        DIO_EnumSetPinValue(DIO_PORTD, DIO_PIN4, DIO_LOW);
        DIO_EnumSetPinValue(DIO_PORTC, DIO_PIN5, DIO_LOW);
        DIO_EnumSetPinValue(DIO_PORTC, DIO_PIN6, DIO_LOW);
    }
}

static void HOME_voidSetDoor(u8 Copy_u8Open)
{
    HOME_u8DoorOpen = Copy_u8Open;
    SERVO_voidSetAngle(Copy_u8Open ? SERVO_OPEN : SERVO_CLOSED);
}

static void HOME_voidDrawStatus(void)
{
    u8 Local_u8Col;
    u8 Local_u8Index;
    u8 Local_u8Changed = 0u;

    if (HOME_u8StatusValid != 0u)
    {
        for (Local_u8Index = 0u; Local_u8Index < 5u; Local_u8Index++)
        {
            if (HOME_u8ShownLamp[Local_u8Index] != HOME_u8Lamp[Local_u8Index])
            {
                Local_u8Changed = 1u;
            }
        }
        if (HOME_u8ShownDim != HOME_u8Dimmer || HOME_u8ShownDoor != HOME_u8DoorOpen
            || HOME_u8ShownAc != HOME_u8AcOn || HOME_u8ShownTemp != HOME_u8Temp)
        {
            Local_u8Changed = 1u;
        }
        if (Local_u8Changed == 0u)
        {
            return;
        }
    }

    CLCD_voidGoToXY(0u, 0u);
    CLCD_voidSendData('L');
    Local_u8Col = 1u;
    for (Local_u8Index = 0u; Local_u8Index < 5u; Local_u8Index++)
    {
        CLCD_voidSendData(HOME_u8Lamp[Local_u8Index] ? '1' : '0');
        Local_u8Col++;
    }
    Local_u8Col = (u8)(Local_u8Col + HOME_u8SendStr(" D"));
    CLCD_voidSendNumber((s32)HOME_u8Dimmer);
    Local_u8Col = (u8)(Local_u8Col + HOME_u8Digits(HOME_u8Dimmer));
    CLCD_voidSendData('%');
    Local_u8Col++;
    if (Local_u8Col < 16u)
    {
        HOME_voidPad((u8)(16u - Local_u8Col));
    }

    CLCD_voidGoToXY(0u, 1u);
    Local_u8Col = HOME_u8SendStr(HOME_u8DoorOpen ? "D:OP " : "D:CL ");
    Local_u8Col = (u8)(Local_u8Col + HOME_u8SendStr(HOME_u8AcOn ? "AC:ON " : "AC:OFF"));
    Local_u8Col = (u8)(Local_u8Col + HOME_u8SendStr(" "));
    CLCD_voidSendNumber((s32)HOME_u8Temp);
    Local_u8Col = (u8)(Local_u8Col + HOME_u8Digits(HOME_u8Temp));
    CLCD_voidSendData('C');
    Local_u8Col++;
    if (Local_u8Col < 16u)
    {
        HOME_voidPad((u8)(16u - Local_u8Col));
    }

    for (Local_u8Index = 0u; Local_u8Index < 5u; Local_u8Index++)
    {
        HOME_u8ShownLamp[Local_u8Index] = HOME_u8Lamp[Local_u8Index];
    }
    HOME_u8ShownDim = HOME_u8Dimmer;
    HOME_u8ShownDoor = HOME_u8DoorOpen;
    HOME_u8ShownAc = HOME_u8AcOn;
    HOME_u8ShownTemp = HOME_u8Temp;
    HOME_u8StatusValid = 1u;
}

static void HOME_voidDrawDimmer(void)
{
    u8 Local_u8Col;

    CLCD_voidGoToXY(0u, 0u);
    Local_u8Col = HOME_u8SendStr("Dim ");
    CLCD_voidSendNumber((s32)HOME_u8Dimmer);
    Local_u8Col = (u8)(Local_u8Col + HOME_u8Digits(HOME_u8Dimmer));
    CLCD_voidSendData('%');
    Local_u8Col++;
    if (Local_u8Col < 16u)
    {
        HOME_voidPad((u8)(16u - Local_u8Col));
    }
    HOME_voidLcdLine(1u, "1+ 2- 3:0 4:F 9");
}

static u16 HOME_u16RemoteAddr(u8 Copy_u8Index)
{
    return (u16)(HOME_ADDR_REMOTE_BASE + ((u16)Copy_u8Index * HOME_SLOT_BYTES));
}

static u16 HOME_u16LocalAddr(u8 Copy_u8Index)
{
    return (u16)(HOME_ADDR_LOCAL_BASE + ((u16)Copy_u8Index * HOME_SLOT_BYTES));
}

static void HOME_voidSlotRead(u16 Copy_u16Addr, u8 *Copy_pu8Buf)
{
    u8 Local_u8Index;

    for (Local_u8Index = 0u; Local_u8Index < HOME_SLOT_BYTES; Local_u8Index++)
    {
        EEPROM_voidu8ReadDataByte((u16)(Copy_u16Addr + Local_u8Index), &Copy_pu8Buf[Local_u8Index]);
    }
}

static u8 HOME_u8SlotWrite(u16 Copy_u16Addr, const char *Copy_pchName, const char *Copy_pchPass, u8 Copy_u8Flags)
{
    u8 Local_u8Image[HOME_SLOT_BYTES];
    u8 Local_u8Index = 0u;
    u8 Local_u8Read;

    for (Local_u8Index = 0u; Local_u8Index < HOME_SLOT_BYTES; Local_u8Index++)
    {
        Local_u8Image[Local_u8Index] = 0u;
    }

    Local_u8Index = 0u;
    while (Copy_pchName[Local_u8Index] != 0 && Local_u8Index < HOME_NAME_LEN)
    {
        Local_u8Image[Local_u8Index] = (u8)Copy_pchName[Local_u8Index];
        Local_u8Index++;
    }

    for (Local_u8Index = 0u; Local_u8Index < HOME_PASS_LEN; Local_u8Index++)
    {
        Local_u8Image[8u + Local_u8Index] = (u8)Copy_pchPass[Local_u8Index];
    }
    Local_u8Image[12] = Copy_u8Flags;

    for (Local_u8Index = 0u; Local_u8Index < HOME_SLOT_BYTES; Local_u8Index++)
    {
        EEPROM_voidSendDataByte((u16)(Copy_u16Addr + Local_u8Index), Local_u8Image[Local_u8Index]);
    }

    for (Local_u8Index = 0u; Local_u8Index < HOME_SLOT_BYTES; Local_u8Index++)
    {
        EEPROM_voidu8ReadDataByte((u16)(Copy_u16Addr + Local_u8Index), &Local_u8Read);
        if (Local_u8Read != Local_u8Image[Local_u8Index])
        {
            return 0u;
        }
    }
    return 1u;
}

static u8 HOME_u8SlotClear(u16 Copy_u16Addr)
{
    u8 Local_u8Index;
    u8 Local_u8Read;

    for (Local_u8Index = 0u; Local_u8Index < HOME_SLOT_BYTES; Local_u8Index++)
    {
        EEPROM_voidSendDataByte((u16)(Copy_u16Addr + Local_u8Index), 0u);
    }

    EEPROM_voidu8ReadDataByte(Copy_u16Addr, &Local_u8Read);
    return (Local_u8Read == 0u) ? 1u : 0u;
}

static u8 HOME_u8SlotMatch(u16 Copy_u16Addr, const char *Copy_pchName, const char *Copy_pchPass)
{
    u8 Local_u8Buf[HOME_SLOT_BYTES];
    u8 Local_u8Index;
    u8 Local_u8Len;

    Local_u8Len = HOME_u8StrLen(Copy_pchName);
    if (Local_u8Len == 0u || Local_u8Len > HOME_NAME_LEN || HOME_u8StrLen(Copy_pchPass) != HOME_PASS_LEN)
    {
        return 0u;
    }

    HOME_voidSlotRead(Copy_u16Addr, Local_u8Buf);
    if (Local_u8Buf[0] == 0u || Local_u8Buf[0] == 0xFFu)
    {
        return 0u;
    }

    for (Local_u8Index = 0u; Local_u8Index < Local_u8Len; Local_u8Index++)
    {
        if (Local_u8Buf[Local_u8Index] != (u8)Copy_pchName[Local_u8Index])
        {
            return 0u;
        }
    }
    if (Local_u8Len < HOME_NAME_LEN && Local_u8Buf[Local_u8Len] != 0u)
    {
        return 0u;
    }

    for (Local_u8Index = 0u; Local_u8Index < HOME_PASS_LEN; Local_u8Index++)
    {
        if (Local_u8Buf[8u + Local_u8Index] != (u8)Copy_pchPass[Local_u8Index])
        {
            return 0u;
        }
    }
    return 1u;
}

static u8 HOME_u8NameInPool(u16 Copy_u16Base, u8 Copy_u8Max, const char *Copy_pchName)
{
    u8 Local_u8Index;
    u16 Local_u16Addr;

    for (Local_u8Index = 0u; Local_u8Index < Copy_u8Max; Local_u8Index++)
    {
        u8 Local_u8Buf[HOME_SLOT_BYTES];
        u8 Local_u8Len;
        u8 Local_u8Char;

        Local_u16Addr = (u16)(Copy_u16Base + ((u16)Local_u8Index * HOME_SLOT_BYTES));
        HOME_voidSlotRead(Local_u16Addr, Local_u8Buf);
        if (Local_u8Buf[0] == 0u || Local_u8Buf[0] == 0xFFu)
        {
            continue;
        }

        Local_u8Len = HOME_u8StrLen(Copy_pchName);
        if (Local_u8Len == 0u || Local_u8Len > HOME_NAME_LEN)
        {
            return 0u;
        }
        for (Local_u8Char = 0u; Local_u8Char < Local_u8Len; Local_u8Char++)
        {
            if (Local_u8Buf[Local_u8Char] != (u8)Copy_pchName[Local_u8Char])
            {
                break;
            }
        }
        if (Local_u8Char == Local_u8Len && (Local_u8Len == HOME_NAME_LEN || Local_u8Buf[Local_u8Len] == 0u))
        {
            return 1u;
        }
    }
    return 0u;
}

static u8 HOME_u8FindMatch(u16 Copy_u16Base, u8 Copy_u8Max, const char *Copy_pchName, const char *Copy_pchPass)
{
    u8 Local_u8Index;

    for (Local_u8Index = 0u; Local_u8Index < Copy_u8Max; Local_u8Index++)
    {
        u16 Local_u16Addr = (u16)(Copy_u16Base + ((u16)Local_u8Index * HOME_SLOT_BYTES));
        if (HOME_u8SlotMatch(Local_u16Addr, Copy_pchName, Copy_pchPass) == 1u)
        {
            return 1u;
        }
    }
    return 0u;
}

static u8 HOME_u8FindFree(u16 Copy_u16Base, u8 Copy_u8Max, u8 *Copy_pu8Index)
{
    u8 Local_u8Index;
    u8 Local_u8Mark;

    for (Local_u8Index = 0u; Local_u8Index < Copy_u8Max; Local_u8Index++)
    {
        EEPROM_voidu8ReadDataByte((u16)(Copy_u16Base + ((u16)Local_u8Index * HOME_SLOT_BYTES)), &Local_u8Mark);
        if (Local_u8Mark == 0u || Local_u8Mark == 0xFFu)
        {
            *Copy_pu8Index = Local_u8Index;
            return 1u;
        }
    }
    return 0u;
}

static u8 HOME_u8CountPool(u16 Copy_u16Base, u8 Copy_u8Max)
{
    u8 Local_u8Index;
    u8 Local_u8Mark;
    u8 Local_u8Count = 0u;

    for (Local_u8Index = 0u; Local_u8Index < Copy_u8Max; Local_u8Index++)
    {
        EEPROM_voidu8ReadDataByte((u16)(Copy_u16Base + ((u16)Local_u8Index * HOME_SLOT_BYTES)), &Local_u8Mark);
        if (Local_u8Mark != 0u && Local_u8Mark != 0xFFu)
        {
            Local_u8Count++;
        }
    }
    return Local_u8Count;
}

static u8 HOME_u8LocalCount(void)
{
    u8 Local_u8Count;

    EEPROM_voidu8ReadDataByte(HOME_ADDR_LOCAL_COUNT, &Local_u8Count);
    if (Local_u8Count == 0xFFu || Local_u8Count > HOME_LOCAL_MAX)
    {
        return 0u;
    }
    return Local_u8Count;
}

static void HOME_voidEnterAlarm(void)
{
    HOME_eState = HOME_ALARM;
    HOME_eUi = UI_IDLE;
    DIO_EnumSetPinValue(DIO_PORTB, DIO_PIN0, DIO_HIGH);
    UART_voidSendString("ALARM\r\n");
}

static void HOME_voidNoteFail(void)
{
    if (HOME_eState == HOME_ALARM)
    {
        return;
    }

    HOME_u8Fails++;
    if (HOME_u8Fails >= HOME_MAX_TRIALS)
    {
        HOME_voidEnterAlarm();
    }
}

static void HOME_voidSeed(void)
{
    u8 Local_u8Marker;
    u8 Local_u8Check;

    EEPROM_voidu8ReadDataByte(HOME_ADDR_REMOTE_COUNT, &Local_u8Marker);
    if (Local_u8Marker != 0xFFu)
    {
        return;
    }

    if (HOME_u8SlotWrite(HOME_ADDR_ADMIN, "admin", "1234", HOME_FLAG_ADMIN) == 0u)
    {
        HOME_u8EepromOk = 0u;
        return;
    }

    EEPROM_voidSendDataByte(HOME_ADDR_REMOTE_COUNT, 0u);
    EEPROM_voidSendDataByte(HOME_ADDR_LOCAL_COUNT, 0u);
    EEPROM_voidu8ReadDataByte(HOME_ADDR_REMOTE_COUNT, &Local_u8Check);
    if (Local_u8Check != 0u)
    {
        HOME_u8EepromOk = 0u;
    }
}

static void HOME_voidPromptCmd(void)
{
    UART_voidSendString("Command:\r\n");
}

static void HOME_voidLoginFailUart(void)
{
    HOME_voidNoteFail();
    HOME_eUart = UART_USER;
    HOME_u8UartBad = 0u;
    if (HOME_eState == HOME_ALARM)
    {
        return;
    }
    UART_voidSendString("Wrong password\r\nEnter username:\r\n");
}

static void HOME_voidRemoteSuccess(HOME_State_t Copy_eState, const char *Copy_pchWelcome)
{
    HOME_u8Fails = 0u;
    HOME_eState = Copy_eState;
    HOME_eUart = UART_CMD;
    HOME_u8UartBad = 0u;
    HOME_voidUiIdle();
    UART_voidSendString(Copy_pchWelcome);
    HOME_voidPromptCmd();
}

static void HOME_voidHandlePassword(const char *Copy_pchPass)
{
    if (HOME_u8UartBad != 0u || HOME_u8StrLen(Copy_pchPass) != HOME_PASS_LEN)
    {
        HOME_voidLoginFailUart();
        return;
    }

    if (HOME_u8SlotMatch(HOME_ADDR_ADMIN, HOME_chUartName, Copy_pchPass) == 1u)
    {
        HOME_voidRemoteSuccess(HOME_REMOTE_ADMIN, "Welcome admin\r\n");
        return;
    }

    if (HOME_u8FindMatch(HOME_ADDR_REMOTE_BASE, HOME_REMOTE_MAX, HOME_chUartName, Copy_pchPass) == 1u)
    {
        HOME_voidRemoteSuccess(HOME_REMOTE_USER, "Welcome\r\n");
        return;
    }

    HOME_voidLoginFailUart();
}

static void HOME_voidSayLamp(u8 Copy_u8Lamp)
{
    UART_voidSendString("Lamp ");
    UART_voidSendNumber((s32)Copy_u8Lamp);
    UART_voidSendString(HOME_u8Lamp[Copy_u8Lamp - 1u] ? " ON\r\n" : " OFF\r\n");
}

static void HOME_voidHandleCommand(char *Copy_pchLine)
{
    u8 Local_u8Percent;

    if (HOME_u8StrEq(Copy_pchLine, "logout") == 1u)
    {
        HOME_eState = HOME_LOGGED_OUT;
        HOME_eUart = UART_USER;
        HOME_voidUiIdle();
        UART_voidSendString("Logged out\r\nEnter username:\r\n");
        return;
    }

    /* Door and user records are decided from the state before the text is acted on. */
    if (HOME_eState == HOME_REMOTE_ADMIN)
    {
        if (HOME_u8StrEq(Copy_pchLine, "Open the door") == 1u)
        {
            HOME_voidSetDoor(1u);
            UART_voidSendString("Door open\r\n");
            HOME_voidPromptCmd();
            return;
        }
        if (HOME_u8StrEq(Copy_pchLine, "Close the door") == 1u)
        {
            HOME_voidSetDoor(0u);
            UART_voidSendString("Door closed\r\n");
            HOME_voidPromptCmd();
            return;
        }
        if (HOME_u8StrEq(Copy_pchLine, "add user") == 1u)
        {
            HOME_eUart = UART_NEW_NAME;
            UART_voidSendString("Enter username:\r\n");
            return;
        }
        if (HOME_u8StrEq(Copy_pchLine, "remove user") == 1u)
        {
            HOME_eUart = UART_DEL_NAME;
            UART_voidSendString("Enter username:\r\n");
            return;
        }
    }
    else if (HOME_u8StrEq(Copy_pchLine, "Open the door") == 1u
             || HOME_u8StrEq(Copy_pchLine, "Close the door") == 1u)
    {
        UART_voidSendString("Door refused\r\n");
        HOME_voidPromptCmd();
        return;
    }
    else if (HOME_u8StrEq(Copy_pchLine, "add user") == 1u
             || HOME_u8StrEq(Copy_pchLine, "remove user") == 1u)
    {
        UART_voidSendString("Refused\r\n");
        HOME_voidPromptCmd();
        return;
    }

    if (HOME_u8Starts(Copy_pchLine, "lamp ") == 1u
        && Copy_pchLine[5] >= '1' && Copy_pchLine[5] <= '5' && Copy_pchLine[6] == 0)
    {
        HOME_voidToggleLamp((u8)(Copy_pchLine[5] - '1'));
        HOME_voidSayLamp((u8)(Copy_pchLine[5] - '0'));
        HOME_voidPromptCmd();
        return;
    }

    if (HOME_u8Starts(Copy_pchLine, "dimmer ") == 1u)
    {
        if (HOME_u8ParsePercent(Copy_pchLine + 7, &Local_u8Percent) == 0u)
        {
            UART_voidSendString("Invalid\r\n");
        }
        else
        {
            HOME_voidSetDimmer(Local_u8Percent);
            UART_voidSendString("Dimmer ");
            UART_voidSendNumber((s32)HOME_u8Dimmer);
            UART_voidSendString("%\r\n");
        }
        HOME_voidPromptCmd();
        return;
    }

    UART_voidSendString("Unknown\r\n");
    HOME_voidPromptCmd();
}

static void HOME_voidAddRemote(const char *Copy_pchPass)
{
    u8 Local_u8Index;

    if (HOME_u8StrLen(HOME_chUartName) == 0u || HOME_u8StrLen(HOME_chUartName) > HOME_NAME_LEN
        || HOME_u8StrLen(Copy_pchPass) != HOME_PASS_LEN)
    {
        UART_voidSendString("Invalid\r\n");
    }
    else if (HOME_u8StrEq(HOME_chUartName, "admin") == 1u
             || HOME_u8NameInPool(HOME_ADDR_REMOTE_BASE, HOME_REMOTE_MAX, HOME_chUartName) == 1u)
    {
        UART_voidSendString("Exists\r\n");
    }
    else if (HOME_u8FindFree(HOME_ADDR_REMOTE_BASE, HOME_REMOTE_MAX, &Local_u8Index) == 0u)
    {
        UART_voidSendString("Full\r\n");
    }
    else if (HOME_u8SlotWrite(HOME_u16RemoteAddr(Local_u8Index), HOME_chUartName, Copy_pchPass, 0u) == 0u)
    {
        HOME_u8EepromOk = 0u;
        UART_voidSendString("EEPROM error\r\n");
    }
    else
    {
        EEPROM_voidSendDataByte(HOME_ADDR_REMOTE_COUNT, HOME_u8CountPool(HOME_ADDR_REMOTE_BASE, HOME_REMOTE_MAX));
        UART_voidSendString("User added\r\n");
    }

    HOME_eUart = UART_CMD;
    HOME_voidPromptCmd();
}

static void HOME_voidRemoveRemote(const char *Copy_pchName)
{
    u8 Local_u8Index;
    u8 Local_u8Found = 0u;

    if (HOME_u8StrEq(Copy_pchName, "admin") == 1u)
    {
        UART_voidSendString("Refused\r\n");
        HOME_eUart = UART_CMD;
        HOME_voidPromptCmd();
        return;
    }

    for (Local_u8Index = 0u; Local_u8Index < HOME_REMOTE_MAX; Local_u8Index++)
    {
        u8 Local_u8Buf[HOME_SLOT_BYTES];
        u8 Local_u8Len;
        u8 Local_u8Char;

        HOME_voidSlotRead(HOME_u16RemoteAddr(Local_u8Index), Local_u8Buf);
        if (Local_u8Buf[0] == 0u || Local_u8Buf[0] == 0xFFu)
        {
            continue;
        }

        Local_u8Len = HOME_u8StrLen(Copy_pchName);
        for (Local_u8Char = 0u; Local_u8Char < Local_u8Len; Local_u8Char++)
        {
            if (Local_u8Buf[Local_u8Char] != (u8)Copy_pchName[Local_u8Char])
            {
                break;
            }
        }
        if (Local_u8Char == Local_u8Len && Local_u8Len > 0u
            && (Local_u8Len == HOME_NAME_LEN || Local_u8Buf[Local_u8Len] == 0u))
        {
            if (HOME_u8SlotClear(HOME_u16RemoteAddr(Local_u8Index)) == 0u)
            {
                UART_voidSendString("EEPROM error\r\n");
            }
            else
            {
                EEPROM_voidSendDataByte(HOME_ADDR_REMOTE_COUNT,
                                        HOME_u8CountPool(HOME_ADDR_REMOTE_BASE, HOME_REMOTE_MAX));
                UART_voidSendString("User removed\r\n");
            }
            Local_u8Found = 1u;
            break;
        }
    }

    if (Local_u8Found == 0u)
    {
        UART_voidSendString("No such user\r\n");
    }

    HOME_eUart = UART_CMD;
    HOME_voidPromptCmd();
}

static void HOME_voidServiceUart(void)
{
    char Local_chLine[32];

    if (UART_u8PollLine(Local_chLine, 32u) == 0u)
    {
        return;
    }

    HOME_voidTrim(Local_chLine);

    if (HOME_eUart == UART_USER)
    {
        if (Local_chLine[0] == 0)
        {
            UART_voidSendString("Enter username:\r\n");
            return;
        }
        if (HOME_u8StrLen(Local_chLine) > HOME_NAME_LEN)
        {
            HOME_u8UartBad = 1u;
            HOME_chUartName[0] = 0;
        }
        else
        {
            u8 Local_u8Index = 0u;
            HOME_u8UartBad = 0u;
            while (Local_chLine[Local_u8Index] != 0)
            {
                HOME_chUartName[Local_u8Index] = Local_chLine[Local_u8Index];
                Local_u8Index++;
            }
            HOME_chUartName[Local_u8Index] = 0;
        }
        HOME_eUart = UART_PASS;
        UART_voidSendString("Enter password:\r\n");
        return;
    }

    if (HOME_eUart == UART_PASS)
    {
        HOME_voidHandlePassword(Local_chLine);
        return;
    }

    if (HOME_eUart == UART_NEW_NAME)
    {
        u8 Local_u8Index = 0u;
        if (Local_chLine[0] == 0)
        {
            UART_voidSendString("Enter username:\r\n");
            return;
        }
        while (Local_chLine[Local_u8Index] != 0 && Local_u8Index < HOME_NAME_LEN)
        {
            HOME_chUartName[Local_u8Index] = Local_chLine[Local_u8Index];
            Local_u8Index++;
        }
        HOME_chUartName[Local_u8Index] = 0;
        if (HOME_u8StrLen(Local_chLine) > HOME_NAME_LEN)
        {
            HOME_chUartName[0] = 0;
        }
        HOME_eUart = UART_NEW_PASS;
        UART_voidSendString("Enter password:\r\n");
        return;
    }

    if (HOME_eUart == UART_NEW_PASS)
    {
        HOME_voidAddRemote(Local_chLine);
        return;
    }

    if (HOME_eUart == UART_DEL_NAME)
    {
        if (Local_chLine[0] == 0)
        {
            UART_voidSendString("Enter username:\r\n");
            return;
        }
        HOME_voidRemoveRemote(Local_chLine);
        return;
    }

    HOME_voidHandleCommand(Local_chLine);
}

static void HOME_voidKeypadLogin(void)
{
    char Local_chLine[12];

    /* A keypad match against the admin slot is a failed login, not a back door. */
    if (HOME_u8SlotMatch(HOME_ADDR_ADMIN, HOME_chName, HOME_chPass) == 1u)
    {
        HOME_voidNoteFail();
    }
    else if (HOME_u8FindMatch(HOME_ADDR_LOCAL_BASE, HOME_LOCAL_MAX, HOME_chName, HOME_chPass) == 1u)
    {
        HOME_u8Fails = 0u;
        HOME_eState = HOME_LOCAL_USER;
        HOME_voidShowHold("Welcome", "");
        return;
    }
    else
    {
        HOME_voidNoteFail();
    }

    if (HOME_eState == HOME_ALARM)
    {
        return;
    }

    Local_chLine[0] = 'W';
    Local_chLine[1] = 'r';
    Local_chLine[2] = 'o';
    Local_chLine[3] = 'n';
    Local_chLine[4] = 'g';
    Local_chLine[5] = ' ';
    Local_chLine[6] = (char)('0' + HOME_u8Fails);
    Local_chLine[7] = '/';
    Local_chLine[8] = '3';
    Local_chLine[9] = 0;
    HOME_voidShowHold(Local_chLine, "");
}

static void HOME_voidSaveLocal(void)
{
    u8 Local_u8Index;

    if (HOME_u8StrEq(HOME_chName, "admin") == 1u && HOME_u8StrEq(HOME_chPass, "1234") == 1u)
    {
        HOME_voidShowHold("Not on keypad", "");
        return;
    }

    if (HOME_u8NameInPool(HOME_ADDR_LOCAL_BASE, HOME_LOCAL_MAX, HOME_chName) == 1u)
    {
        HOME_voidShowHold("Name exists", "");
        return;
    }

    if (HOME_u8FindFree(HOME_ADDR_LOCAL_BASE, HOME_LOCAL_MAX, &Local_u8Index) == 0u)
    {
        HOME_voidShowHold("User full", "");
        return;
    }

    if (HOME_u8SlotWrite(HOME_u16LocalAddr(Local_u8Index), HOME_chName, HOME_chPass, 0u) == 0u)
    {
        HOME_u8EepromOk = 0u;
        HOME_voidShowHold("EEPROM error", "");
        return;
    }

    EEPROM_voidSendDataByte(HOME_ADDR_LOCAL_COUNT, HOME_u8CountPool(HOME_ADDR_LOCAL_BASE, HOME_LOCAL_MAX));
    HOME_voidShowHold("User saved", "");
}

static void HOME_voidBeginName(u8 Copy_u8IsAdd)
{
    HOME_u8EntryIsAdd = Copy_u8IsAdd;
    HOME_eUi = (Copy_u8IsAdd != 0u) ? UI_ADD_NAME : UI_LOGIN_NAME;
    HOME_u8NameLen = 0u;
    HOME_chName[0] = 0;
    HOME_u32LastDigitMs = TIMER_u32GetMillis();
    HOME_voidLcdLine(0u, (Copy_u8IsAdd != 0u) ? "New name:" : "Name:");
    HOME_voidLcdLine(1u, "");
}

static void HOME_voidBeginPass(void)
{
    HOME_eUi = (HOME_u8EntryIsAdd != 0u) ? UI_ADD_PASS : UI_LOGIN_PASS;
    HOME_u8PassLen = 0u;
    HOME_chPass[0] = 0;
    HOME_u32LastDigitMs = TIMER_u32GetMillis();
    HOME_voidLcdLine(0u, "Password:");
    HOME_voidLcdLine(1u, "");
}

static void HOME_voidBeginDimmer(void)
{
    HOME_eUi = UI_DIMMER;
    HOME_u32LastDigitMs = TIMER_u32GetMillis();
    HOME_voidDrawDimmer();
}

static void HOME_voidNameKeys(u8 Copy_u8Key, u32 Copy_u32Now)
{
    if (Copy_u8Key != 0u)
    {
        if (HOME_u8NameLen < HOME_NAME_LEN)
        {
            HOME_chName[HOME_u8NameLen] = (char)('0' + Copy_u8Key);
            HOME_u8NameLen++;
            HOME_chName[HOME_u8NameLen] = 0;
            HOME_u32LastDigitMs = Copy_u32Now;
            HOME_voidLcdLine(1u, HOME_chName);
        }
        if (HOME_u8NameLen >= HOME_NAME_LEN)
        {
            HOME_voidBeginPass();
        }
        return;
    }

    if (HOME_u8NameLen > 0u && (Copy_u32Now - HOME_u32LastDigitMs) >= (u32)HOME_NAME_GAP_MS)
    {
        HOME_voidBeginPass();
    }
    else if (HOME_u8NameLen == 0u && (Copy_u32Now - HOME_u32LastDigitMs) >= (u32)HOME_CANCEL_MS)
    {
        HOME_voidUiIdle();
    }
}

static void HOME_voidPassKeys(u8 Copy_u8Key, u32 Copy_u32Now)
{
    if (Copy_u8Key != 0u)
    {
        if (HOME_u8PassLen < HOME_PASS_LEN)
        {
            HOME_chPass[HOME_u8PassLen] = (char)('0' + Copy_u8Key);
            HOME_u8PassLen++;
            HOME_chPass[HOME_u8PassLen] = 0;
            HOME_u32LastDigitMs = Copy_u32Now;
            HOME_voidLcdLine(1u, HOME_chPass);
        }
        if (HOME_u8PassLen >= HOME_PASS_LEN)
        {
            if (HOME_u8EntryIsAdd != 0u)
            {
                HOME_voidSaveLocal();
            }
            else
            {
                HOME_voidKeypadLogin();
            }
        }
        return;
    }

    if ((Copy_u32Now - HOME_u32LastDigitMs) >= (u32)HOME_CANCEL_MS)
    {
        HOME_voidUiIdle();
    }
}

static void HOME_voidDimmerKeys(u8 Copy_u8Key, u32 Copy_u32Now)
{
    if (Copy_u8Key == 0u)
    {
        if ((Copy_u32Now - HOME_u32LastDigitMs) >= (u32)HOME_CANCEL_MS)
        {
            HOME_voidUiIdle();
        }
        return;
    }

    HOME_u32LastDigitMs = Copy_u32Now;

    if (Copy_u8Key == 1u)
    {
        HOME_voidSetDimmer((HOME_u8Dimmer >= 90u) ? 100u : (u8)(HOME_u8Dimmer + 10u));
    }
    else if (Copy_u8Key == 2u)
    {
        HOME_voidSetDimmer((HOME_u8Dimmer <= 10u) ? 0u : (u8)(HOME_u8Dimmer - 10u));
    }
    else if (Copy_u8Key == 3u)
    {
        HOME_voidSetDimmer(0u);
    }
    else if (Copy_u8Key == 4u)
    {
        HOME_voidSetDimmer(100u);
    }
    else if (Copy_u8Key == 9u)
    {
        HOME_voidUiIdle();
        return;
    }
    else
    {
        return;
    }

    HOME_voidDrawDimmer();
}

static u8 HOME_u8KeyEdge(void)
{
    u8 Local_u8Key = KPD_u8GetKeyPressed();
    u32 Local_u32Now = TIMER_u32GetMillis();

    if (Local_u8Key != HOME_u8RawKey)
    {
        HOME_u8RawKey = Local_u8Key;
        HOME_u32RawMs = Local_u32Now;
    }

    if ((Local_u32Now - HOME_u32RawMs) < (u32)HOME_DEBOUNCE_MS)
    {
        return 0u;
    }

    if (Local_u8Key != 0u && HOME_u8StableKey == 0u)
    {
        HOME_u8StableKey = Local_u8Key;
        return Local_u8Key;
    }

    if (Local_u8Key == 0u)
    {
        HOME_u8StableKey = 0u;
    }
    return 0u;
}

static void HOME_voidServiceKeypad(void)
{
    u32 Local_u32Now = TIMER_u32GetMillis();
    u8 Local_u8Key;

    if (HOME_eUi == UI_HOLD)
    {
        (void)HOME_u8KeyEdge();
        if ((Local_u32Now - HOME_u32HoldStart) >= (u32)HOME_HOLD_MS)
        {
            HOME_voidUiIdle();
        }
        return;
    }

    Local_u8Key = HOME_u8KeyEdge();

    if (HOME_eUi == UI_LOGIN_NAME || HOME_eUi == UI_ADD_NAME)
    {
        HOME_voidNameKeys(Local_u8Key, Local_u32Now);
        return;
    }
    if (HOME_eUi == UI_LOGIN_PASS || HOME_eUi == UI_ADD_PASS)
    {
        HOME_voidPassKeys(Local_u8Key, Local_u32Now);
        return;
    }
    if (HOME_eUi == UI_DIMMER)
    {
        HOME_voidDimmerKeys(Local_u8Key, Local_u32Now);
        return;
    }

    if (Local_u8Key == 0u)
    {
        return;
    }

    if (HOME_eState == HOME_LOGGED_OUT)
    {
        if (Local_u8Key == 1u)
        {
            HOME_voidBeginName(0u);
        }
        else if (Local_u8Key == 2u && HOME_u8LocalCount() == 0u)
        {
            HOME_voidBeginName(1u);
        }
        return;
    }

    if (HOME_eState == HOME_LOCAL_USER)
    {
        if (Local_u8Key >= 1u && Local_u8Key <= 5u)
        {
            HOME_voidToggleLamp((u8)(Local_u8Key - 1u));
        }
        else if (Local_u8Key == 6u)
        {
            HOME_voidBeginDimmer();
        }
        else if (Local_u8Key == 7u)
        {
            HOME_voidBeginName(1u);
        }
        else if (Local_u8Key == 8u)
        {
            HOME_eState = HOME_LOGGED_OUT;
            HOME_voidUiIdle();
        }
    }
}

static void HOME_voidServiceTemp(void)
{
    u32 Local_u32Now = TIMER_u32GetMillis();

    if ((Local_u32Now - HOME_u32TempMs) < (u32)HOME_TEMP_MS)
    {
        return;
    }

    HOME_u32TempMs = Local_u32Now;
    HOME_u8Temp = LM35_u8GetTemp();

    if (HOME_u8Temp > HOME_AC_ON_C)
    {
        HOME_voidSetAc(1u);
    }
    else if (HOME_u8Temp < HOME_AC_OFF_C)
    {
        HOME_voidSetAc(0u);
    }
}

static void HOME_voidDrawAlarm(void)
{
    DIO_EnumSetPinValue(DIO_PORTB, DIO_PIN0, DIO_HIGH);
    if (HOME_u8AlarmDrawn == 0u)
    {
        HOME_voidLcdLine(0u, "ALARM");
        HOME_voidLcdLine(1u, "Press reset");
        HOME_u8AlarmDrawn = 1u;
    }
}

void HOME_voidInit(void)
{
    u8 Local_u8Index;

    ADC_INIT();
    CLCD_voidInit();
    UART_voidInit();
    TWI_voidMasterInit(0u);
    TIMER_voidInitTick();
    TIMER_voidInitDimmer();
    SERVO_voidInit();

    for (Local_u8Index = 0u; Local_u8Index < 5u; Local_u8Index++)
    {
        HOME_u8Lamp[Local_u8Index] = 0u;
        DIO_EnumSetPinValue(HOME_u8LampPort[Local_u8Index], HOME_u8LampPin[Local_u8Index], DIO_LOW);
    }
    HOME_voidSetAc(0u);
    HOME_voidSetDimmer(0u);
    DIO_EnumSetPinValue(DIO_PORTB, DIO_PIN0, DIO_LOW);

    if (EEPROM_u8Ping() == 0u)
    {
        HOME_u8EepromOk = 0u;
    }
    else
    {
        HOME_voidSeed();
    }

    GIE_voidEnableGlobal();

    if (HOME_u8EepromOk == 0u)
    {
        UART_voidSendString("EEPROM error\r\n");
    }
    UART_voidSendString("Enter username:\r\n");
}

void HOME_voidUpdate(void)
{
    HOME_voidServiceTemp();

    if (HOME_eState == HOME_ALARM)
    {
        HOME_voidDrawAlarm();
        return;
    }

    HOME_voidServiceUart();
    if (HOME_eState == HOME_ALARM)
    {
        HOME_voidDrawAlarm();
        return;
    }

    /* A remote session ignores the keypad. Admin can still log in over UART during a local session. */
    if (HOME_eState != HOME_REMOTE_USER && HOME_eState != HOME_REMOTE_ADMIN)
    {
        HOME_voidServiceKeypad();
    }

    if (HOME_eState == HOME_ALARM)
    {
        HOME_voidDrawAlarm();
        return;
    }

    if (HOME_eUi == UI_IDLE)
    {
        HOME_voidDrawStatus();
    }
}
