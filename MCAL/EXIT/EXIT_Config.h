#ifndef EXIT_CONFIG_H
#define EXIT_CONFIG_H

/*
    Choose INT0 OR INT1 Sense Control(Interrupt trigger)
    Options:
            1- LOW_LEVEL
            2- ON_CHANGE
            3- FALLING_EDGE
            4- RISING_EDGE
*/

#define EXIT_INT0_SENSE     FALLING_EDGE
#define EXIT_INT1_SENSE     FALLING_EDGE    


/*
    Choose INT2 Sense Control (Interrupt trigger)
    Options:
            1- FALLING_EGDE
            2- RISING_EDGE
*/

#define EXIT_INT2_SENSE     FALLING_EDGE


/*Choose INT0 OR INT1 OR INT2 Peripheral state
    Options:
            1- ENABLED
            2- DISABLE
*/

#define EXIT_INT0_INITAL_STATE      ENABLED
#define EXIT_INT1_INITAL_STATE      ENABLED
#define EXIT_INT2_INITAL_STATE      ENABLED

#endif 