#include <genesis.h>
#include <resources.h>

int main(bool hardReset)
{
    s16 playerX = 32;
    const s16 playerY = 104;
    bool wasMoving = FALSE;
    Sprite *player;

    VDP_setScreenWidth320();
    VDP_clearPlane(BG_A, TRUE);
    VDP_clearPlane(BG_B, TRUE);

    VDP_drawText("ASSASSIN'S CREED - MEGA DRIVE", 3, 2);
    VDP_drawText("LEFT / RIGHT: MOVE", 8, 4);
    VDP_drawText("START: RESET POSITION", 6, 5);
    VDP_drawText("================================================", 0, 22);

    SPR_init();

    player = SPR_addSprite(
        &assassin,
        playerX,
        playerY,
        TILE_ATTR(PAL0, TRUE, FALSE, FALSE)
    );

    if (player == NULL)
    {
        VDP_drawText("SPRITE ERROR", 12, 12);
        while (1)
            SYS_doVBlankProcess();
    }

    SPR_setAnim(player, 0);
    SPR_setAutoAnimation(player, FALSE);
    SPR_setFrame(player, 0);

    while (1)
    {
        u16 joy = JOY_readJoypad(JOY_1);
        bool moving = FALSE;

        if (joy & BUTTON_LEFT)
        {
            playerX -= 2;
            moving = TRUE;
            SPR_setHFlip(player, TRUE);
        }

        if (joy & BUTTON_RIGHT)
        {
            playerX += 2;
            moving = TRUE;
            SPR_setHFlip(player, FALSE);
        }

        if (playerX < 0)
            playerX = 0;

        if (playerX > 272)
            playerX = 272;

        if (joy & BUTTON_START)
            playerX = 32;

        if (moving != wasMoving)
        {
            if (moving)
            {
                SPR_setAnim(player, 0);
                SPR_setAutoAnimation(player, TRUE);
            }
            else
            {
                SPR_setAutoAnimation(player, FALSE);
                SPR_setFrame(player, 0);
            }

            wasMoving = moving;
        }

        SPR_setPosition(player, playerX, playerY);
        SPR_update();
        SYS_doVBlankProcess();
    }

    return 0;
}
