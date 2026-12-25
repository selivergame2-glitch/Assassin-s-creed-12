
#include <genesis.h>

int main(bool hardReset)
{
    VDP_setScreenWidth320();

    VDP_drawText("ASSASSIN'S CREED", 10, 8);
    VDP_drawText("MEGA DRIVE EDITION", 9, 10);
    VDP_drawText("--------------------", 8, 12);
    VDP_drawText("MEMORY BLOCK 01", 10, 15);
    VDP_drawText("PRESS START", 12, 20);

    while (1)
    {
        SYS_doVBlankProcess();
    }

    return 0;
}
