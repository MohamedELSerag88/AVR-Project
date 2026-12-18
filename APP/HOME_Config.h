#ifndef HOME_CONFIG_H
#define HOME_CONFIG_H

#define HOME_AC_ON_C            28u
#define HOME_AC_OFF_C           21u
#define HOME_MAX_TRIALS         3u
#define HOME_NAME_LEN           8u
#define HOME_PASS_LEN           4u

/* First 256 bytes only. The EEPROM driver agrees on block 0 inside that range. */
#define HOME_ADDR_REMOTE_COUNT  0u
#define HOME_ADDR_ADMIN         1u
#define HOME_SLOT_BYTES         16u
#define HOME_ADDR_REMOTE_BASE   17u
#define HOME_REMOTE_MAX         6u
#define HOME_ADDR_LOCAL_COUNT   127u
#define HOME_ADDR_LOCAL_BASE    128u
#define HOME_LOCAL_MAX          8u
#define HOME_FLAG_ADMIN         0x01u

#define HOME_TEMP_MS            100u
#define HOME_NAME_GAP_MS        1500u
#define HOME_CANCEL_MS          8000u
#define HOME_HOLD_MS            900u
#define HOME_DEBOUNCE_MS        15u

#endif
