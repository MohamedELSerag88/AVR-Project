#include "../LIB/STD_TYPES.h"

#include "../MCAL/2_PORT/PORT_Interface.h"

#include "HOME_Interface.h"

int main(void)
{
    PORT_voidInit();
    HOME_voidInit();

    while (1)
    {
        HOME_voidUpdate();
    }

    return 0;
}
