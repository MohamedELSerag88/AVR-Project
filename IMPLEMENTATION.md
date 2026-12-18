# Smart home — what to implement

One ATmega32 runs the house. A person at the kit uses the LCD and the 3×3 keypad. A person on a phone or laptop uses the HC-05, which is only a UART. Both paths share lamps, dimmer, temperature, and AC. Only the admin, and only over the UART, opens the door.

Build this after the water heater. You already know the tick, the LM35 formula, and a one-byte EEPROM save. This project adds users, a lockout, and two controls that must not fight.

Kit setup: LCD switch on, seven-segment switch off, keypad in matrix mode, ADC jumper on SENSOR, HC-05 unplugged while you program with the CH340 bootloader. PD0 and PD1 are shared by the bootloader and the Bluetooth module.

## Fix the drivers before any screen

`HAL/CLCD/CLCD_Config.h` still says RW = PB2 and EN = PB3. On the kit, PB1 is RS, PB2 is E, and R/W is not a GPIO. PB3 is the dimmer LED. Point E at PB2 and remove every `DIO` write to `CLCD_RW_PIN`. After init, send `0x0C` (display on, cursor off). Line 0 is DDRAM `0x00`, line 1 is `0x40`, which `CLCD_voidGoToXY` already does.

`KPD_Program.c` loops `for (col = PD2; col <= PD7; col++)`. That also pulses PD4, PD5, and PD6 (motor enable, servo, LED). Scan an array `{PD2, PD3, PD7}` only. The kit keypad returns 1–9. There is no `*` or `#`. Menus use digits.

Why these two fixes first: a wrong Enable pin means every later test looks like a dead LCD. A keypad scan that toggles the servo pin makes the door move while someone types a password.

## Kit pins

| Signal | Pin | Why |
| --- | --- | --- |
| LCD RS, E, DB4–DB7 | PB1, PB2, PA4–PA7 | Hard-wired on the kit |
| Keypad rows / cols | PA1–PA3, PD2, PD3, PD7 | Hard-wired 3×3 |
| LM35 | PA0 | Sensor header |
| HC-05 | PD1 TXD, PD0 RXD | Bluetooth header. Module RX goes to PD1 |
| Lamps 1–5 | PC2, PC7, PD6, PC3, PC4 | Onboard LEDs plus two free motor-input pins used as LEDs |
| Dimmer, 0–100% PWM | PB3 | Timer0 OC0. LED1 shows the duty. This pin is also L293D EN1, so motor 1 stays unused |
| Door servo | PD5 | Servo header, Timer1 OC1A |
| AC motor | PD4 high, PC5 and PC6 direction | L293D channel 2. Channel 1's enable is the dimmer |
| Alarm | PB0 | Buzzer |
| Users | 24C16 addresses 0–255 | PC0 SCL, PC1 SDA, already wired |

PB3 cannot be the dimmer and a motor enable together. The AC motor uses channel 2 so the dimmer can stay on LED1.

## Files you add

| File | Job |
| --- | --- |
| `MCAL/TIMER` | 1 ms tick, Timer0 PWM on PB3, Timer1 servo PWM on PD5 |
| `HAL/UART` string helpers | `UART_voidSendString`, `UART_voidSendNumber`, a line reader with a timeout |
| `APP/HOME_Config.h` | 28 °C, 21 °C, 3 trials, name length 8, password length 4 |
| `APP/HOME_Program.c` | States, EEPROM records, commands |
| `APP/main.c` | Inits, then only `HOME_voidUpdate` |

UART helpers sit on `UART_voidTransmit` / `UART_voidReceive`. `UBRRL = 25` is 9600 baud at 4 MHz. Read the crystal and set `UBRRL` to `(F_CPU / (16 * 9600)) - 1`. The HC-05 baud must be the same number.

## EEPROM map (first 256 bytes)

Stay inside addresses 0–255. The COTS read path and write path agree on block 0. Higher addresses hit a block-bit bug in `EEPROM_Program.c`.

| Bytes | Contents |
| --- | --- |
| 0 | How many remote users exist |
| 1–16 | Admin: 8-byte name, 4-byte password, 1 flag, 3 pad |
| 17 onward | Remote user slots, 16 bytes each |
| A later block, for example address 128 | Local keypad users, same 16-byte slot |

Flag bit0 = admin. The admin slot is remote-only. Local names and remote names are different lists, because the sheet says the keypad usernames are not the Bluetooth usernames.

Write a slot, wait for the driver's 10 ms, read it back, and compare. Do that with one hard-coded user before you accept login.

Why a fixed slot: the 24C16 is a byte device. A fixed size means "user 2" is an address you can compute, `17 + index * 16`, with no file system.

## States

`LOGGED_OUT`, `LOCAL_USER`, `REMOTE_USER`, `REMOTE_ADMIN`, `ALARM`.

- `ALARM` ignores keypad and UART until the reset switch. PB0 stays on.
- A remote session ignores the keypad. Admin may still connect over UART while a local user is logged in.
- A local user never gets the door commands.

Why one state variable: lamps and the LM35 are the same outputs. Two independent `if` blocks will turn a lamp on from the keypad and off from the phone in the same loop.

## Steps

### 1. UART echo

Send `Enter username:\r\n` and wait for a line. Echo the line.

Why: every remote action on the sheet is a printed prompt plus a reply. If echo fails, login will fail and you will debug the wrong layer. The line reader needs a timeout so a silent phone does not freeze the keypad forever. On timeout, return "no line" and let the loop continue.

### 2. One user in EEPROM

Save admin `admin` / `1234` if byte 0 is `0xFF` (erased EEPROM). Read it back on the next boot.

Why: the account list has to survive power-off, same reason as the heater set-point. Seeding only when the memory is erased means you do not wipe real users every reset.

### 3. Login and the alarm

Ask for a name, then a password. Compare with the slots of the path in use (keypad list or remote list).

Three wrong passwords in a row, from either path, enter `ALARM`, turn PB0 on, and stop reading keys and UART.

A correct password clears the counter. Admin login from the keypad is rejected.

Why: the sheet locks the whole house after three failures, not three failures per user, and it stays locked until a human presses reset. Counting a shared variable, and doing nothing in `ALARM`, is that rule. Admin is remote-only, so a keypad match against the admin slot is a failed login, not a back door.

### 4. Admin user records

From `REMOTE_ADMIN` only: `add user`, `remove user`. Adding writes the next free remote slot and increments byte 0. Removing clears that slot.

A local keypad menu can add a local user into the local pool. That name must not satisfy a Bluetooth login.

Why: the sheet splits registration (admin, remote) from the keypad names. Two pools make the rule true even if someone picks the same string twice.

### 5. Lamps and dimmer

After any successful login except the door rule below:

- Keys or text `lamp 1` … `lamp 5` toggle PC2, PC7, PD6, PC3, PC4.
- Dimmer commands set a percent. Timer0 PWM on PB3. 0% is off, 100% is full on. LED1 is the lamp.

Why: five loads are on/off, so GPIO is enough and a relay can replace the LED later without changing `APP`. The sixth load is a dimmer that needs a voltage between 0 and 5 V. PWM averages to that voltage. PB3 is the kit pin already wired to a transistor-side enable and to LED1, so you can see the duty without extra hardware.

### 6. Temperature and AC

Every 100 ms read PA0 with the LM35 formula from the water heater (`adc * 500UL / 1024`).

- Above 28 °C: AC motor on (PD4 high, one direction on PC5/PC6).
- Below 21 °C: AC motor off.
- From 21 to 28: leave the motor as it is.

Why: a single threshold at 28 °C would start and stop the motor every time the room jitters around 28. The sheet gives two thresholds. Holding the last state between them is what makes that pair stable. The user does not command the AC. The sensor does.

### 7. Door

Timer1 on PD5, 50 Hz. Pulse width about 1.0 ms at one end and 2.0 ms at the other. Wrap it as `SERVO_voidSetAngle`.

Only `REMOTE_ADMIN`, and only the lines `Open the door` and `Close the door`, may call it. A remote user and a local user get a refusal string and the servo does not move.

Why: the sheet names the admin command and forbids the door to everyone else. Checking the state before the string match means a normal user's identical text does nothing.

### 8. LCD when the keypad is idle

If no one is inside a keypad menu, line 0 shows which lamps are on and the dimmer percent. Line 1 shows door, AC, and temperature. Use `CLCD_voidGoToXY` and `CLCD_voidSendNumber`.

Why: the sheet says the running devices stay on the LCD whenever the keypad session is not using the screen. Clearing that screen only for a menu makes the two uses of one display obvious.

Build in this order and stop at each one: echo, one EEPROM user, login and alarm, lamps, LM35 and AC, servo, keypad menus. A later slice that fails is that slice, not the whole house.

## Done when

- A wrong password three times turns the buzzer on and both the keypad and the UART go dead until reset.
- Admin can add and remove a remote user. After power is removed, that user is still there.
- The same name on the keypad does not log in over Bluetooth, and the admin password typed on the keypad does not log in.
- A remote user can switch every lamp and the dimmer, and cannot move the servo.
- Admin can open and close the door. The servo stays still for everyone else.
- Above 28 °C the AC runs. Below 21 °C it stops. Between them it does not chatter.
- With the keypad idle, both LCD lines match the real outputs.

## Test this in the browser (Wokwi)

Wokwi (https://wokwi.com) simulates an Arduino Mega, not the ATmega32. Do not load this folder's hex there. The serial monitor stands in for the phone, because an HC-05 is a UART and the monitor is a UART. The sketch in the browser is a behavior check. `APP/HOME_Program.c` on the ATmega32 is the project.

1. Create an Arduino Mega project on https://wokwi.com.
2. Add an LCD1602 (RS 8, E 9, D4–D7 on 10–13, RW to GND), a 4×4 keypad, one potentiometer on A0, five LEDs, one more LED for the dimmer, a servo, and a buzzer.
3. The Wokwi keypad has 16 keys. Use 1–9 only, matching the kit. The extra keys can sit unused.
4. Open the serial monitor at 9600. Mega is 16 MHz, so this monitor is not the kit's `UBRRL`. It only has to match the sketch's `Serial.begin(9600)`.
5. Map the knob with `map(analogRead(A0), 0, 1023, 15, 40)` so you can park the room under 21 °C, between 21 and 28, and over 28.
6. `analogWrite` on a PWM pin is the dimmer. `Servo.write` is the door. `EEPROM` keeps the user slots across the red reset button.

Pass when:

- The monitor prints `Enter username:` and waits. Three bad passwords turn the buzzer on, and further keys and serial lines do nothing until the red reset.
- After a good admin login, `add user` still works after the red reset.
- A normal user toggles the five LEDs and the dimmer LED, and `Open the door` leaves the servo where it is. Admin's `Open the door` moves it.
- The knob above 28 °C runs the AC LED (use a sixth LED for the motor). Dropping the knob below 21 °C turns it off. Parking between 21 and 28 leaves it alone.
- With no keypad menu open, the LCD lists the LEDs, the dimmer percent, the door, the AC, and the temperature.
