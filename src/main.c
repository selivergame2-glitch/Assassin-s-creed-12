
#include <genesis.h>

int main(bool hardReset)
{
    u16 joy = JOY_1;
    u16 state = 0;

    VDP_setScreenWidth320();
    VDP_clearPlane(BG_A, TRUE);
    VDP_clearPlane(BG_B, TRUE);

    VDP_drawText("ASSASSIN'S CREED", 10, 7);
    VDP_drawText("MEGA DRIVE EDITION", 9, 9);
    VDP_drawText("--------------------", 8, 11);
    VDP_drawText("PRESS START", 12, 17);

    while (1)
    {
        u16 buttons = JOY_readJoypad(joy);

        if (state == 0 && (buttons & BUTTON_START))
        {
            state = 1;

            VDP_clearPlane(BG_A, TRUE);
            VDP_clearPlane(BG_B, TRUE);

            VDP_drawText("MEMORY BLOCK 01", 10, 5);
            VDP_drawText("WELCOME, ASSASSIN", 9, 10);
            VDP_drawText("YOUR JOURNEY BEGINS", 8, 13);
            VDP_drawText("PRESS START TO RETURN", 6, 20);
        }
        else if (state == 1 && (buttons & BUTTON_START))
        {
            state = 0;

            VDP_clearPlane(BG_A, TRUE);
            VDP_clearPlane(BG_B, TRUE);

            VDP_drawText("ASSASSIN'S CREED", 10, 7);
            VDP_drawText("MEGA DRIVE EDITION", 9, 9);
            VDP_drawText("PRESS START", 12, 17);
        }

        SYS_doVBlankProcess();
    }

    return 0;
}
