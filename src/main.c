#include <genesis.h>

#define SCREEN_W 320
#define SCREEN_H 224

static s16 playerX = 48;
static s16 playerY = 160;
static s16 velocityY = 0;
static bool onGround = TRUE;
static const s16 floorY = 184;

static void drawScene(void)
{
    VDP_clearPlane(BG_A, TRUE);
    VDP_clearPlane(BG_B, TRUE);

    // Simple placeholder skyline and rooftops using text tiles.
    VDP_drawText("ASSASSIN'S CREED - MEGA DRIVE", 2, 1);
    VDP_drawText("PROTOTYPE 01", 2, 3);
    VDP_drawText("D-PAD: MOVE   A: JUMP   B: ATTACK", 2, 26);

    // Ground strip.
    for (u16 x = 0; x < 40; x++)
        VDP_setTileMapXY(BG_A, TILE_ATTR_FULL(PAL0, FALSE, FALSE, FALSE, TILE_USER_INDEX), x, 24);
}

int main(bool hardReset)
{
    (void) hardReset;

    VDP_setScreenWidth320();
    VDP_setScreenHeight224();
    VDP_setTextPlane(BG_A);

    // Use text-mode placeholders only; no external art assets required yet.
    VDP_clearPlane(BG_A, TRUE);
    VDP_clearPlane(BG_B, TRUE);
    VDP_drawText("ASSASSIN'S CREED", 2, 2);
    VDP_drawText("MEGA DRIVE EDITION", 2, 4);
    VDP_drawText("PROTOTYPE - ALTAIR TEST ROOM", 2, 8);
    VDP_drawText("D-PAD: MOVE    A: JUMP", 2, 14);
    VDP_drawText("B: ATTACK (COMING SOON)", 2, 16);
    VDP_drawText("PRESS START TO BEGIN", 2, 20);

    while (TRUE)
    {
        u16 joy = JOY_readJoypad(JOY_1);

        if (joy & BUTTON_START)
            break;

        SYS_doVBlankProcess();
    }

    VDP_clearPlane(BG_A, TRUE);
    VDP_drawText("ALTAIR - TRAINING YARD", 2, 1);
    VDP_drawText("A: JUMP  B: ATTACK", 2, 3);

    // A very small placeholder player marker and floor.
    while (TRUE)
    {
        u16 joy = JOY_readJoypad(JOY_1);

        if (joy & BUTTON_LEFT)  playerX -= 2;
        if (joy & BUTTON_RIGHT) playerX += 2;

        if ((joy & BUTTON_A) && onGround)
        {
            velocityY = -9;
            onGround = FALSE;
        }

        velocityY += 1;
        if (velocityY > 7) velocityY = 7;
        playerY += velocityY;

        if (playerY >= floorY)
        {
            playerY = floorY;
            velocityY = 0;
            onGround = TRUE;
        }

        if (playerX < 8) playerX = 8;
        if (playerX > 304) playerX = 304;

        // Redraw the minimal text HUD each frame. Player is represented by
        // a text marker until sprite art and tile resources are added.
        VDP_drawText("                                        ", 0, 10);
        VDP_drawText("                                        ", 0, 11);
        VDP_drawText("                                        ", 0, 12);
        VDP_drawText("                                        ", 0, 13);

        VDP_drawText("========================================", 0, 24);
        VDP_drawText("@", playerX / 8, playerY / 8);
        VDP_drawText((joy & BUTTON_B) ? "ATTACK!" : " ", 2, 5);

        SYS_doVBlankProcess();
    }

    return 0;
}
