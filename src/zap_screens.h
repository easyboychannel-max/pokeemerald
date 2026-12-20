#include "constants/characters.h"
#include "string_util.h"
static const u16 sZapTitle[] ALIGNED(4) = INCBIN_U16("graphics/zap/title.bin");
static const u16 sZapChoice[] ALIGNED(4) = INCBIN_U16("graphics/zap/choice.bin");
static const u16 sZapStory[] ALIGNED(4) = INCBIN_U16("graphics/zap/prologue.bin");
static EWRAM_DATA u16 sZapTick = 0;
static EWRAM_DATA u8 sZapPage = 0;

static void ZapCanvas(const u16 *image)
{
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    ResetTasks();
    ScanlineEffect_Stop();
    ResetPaletteFade();
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_FORCED_BLANK);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BG2CNT, 0);
    SetGpuReg(REG_OFFSET_BG2PA, 256);
    SetGpuReg(REG_OFFSET_BG2PD, 256);
    SetGpuReg(REG_OFFSET_BG2PB, 0);
    SetGpuReg(REG_OFFSET_BG2PC, 0);
    SetGpuReg(REG_OFFSET_BG2X_L, 0);
    SetGpuReg(REG_OFFSET_BG2X_H, 0);
    SetGpuReg(REG_OFFSET_BG2Y_L, 0);
    SetGpuReg(REG_OFFSET_BG2Y_H, 0);
    if (image)
    {
        DmaCopy32(3, image, (void *)VRAM, 240*160*2);
    }
    else
    {
        DmaFill32(3, 0, (void *)VRAM, 240*160*2);
    }
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_3 | DISPCNT_BG2_ON);
    sZapTick = 0;
}

static void ZapTitleInput(void)
{
    u16 *screen = (u16 *)VRAM;
    int x;
    sZapTick++;
    if (sZapTick % 24 == 0)
    {
        u16 color = (sZapTick % 48) ? RGB(31,25,0) : RGB(5,27,31);
        for (x = 0; x < 8; x++)
        {
            screen[146*240+71+x] = color;
            screen[146*240+161+x] = color;
        }
    }
    if (JOY_NEW(A_BUTTON | START_BUTTON))
    {
        FadeOutBGM(4);
        SetMainCallback2(CB2_InitMainMenu);
    }
}

static void ZapStoryInput(void)
{
    if (sZapTick < 40)
    {
        DmaCopy32(3, sZapStory + (sZapPage * 40 + sZapTick)*240,
                  (u16 *)VRAM + (60+sZapTick)*240, 480);
        sZapTick++;
    }
    else if (JOY_NEW(A_BUTTON | START_BUTTON) || ++sZapTick >= 245)
    {
        DmaFill32(3, 0, (u16 *)VRAM + 60*240, 40*480);
        sZapTick = 0;
        if (++sZapPage == 4)
        {
            SetGpuReg(REG_OFFSET_DISPCNT, 0);
            SetMainCallback2(CB2_NewGame);
        }
    }
}

void CB2_ZapPrologue(void)
{
    ZapCanvas(NULL);
    sZapPage = 0;
    PlayBGM(MUS_LITTLEROOT);
    SetMainCallback2(ZapStoryInput);
}

static void ZapFrame(void)
{
    int i, j;
    u16 *screen = (u16 *)VRAM;
    for (j = 0; j < 2; j++)
    {
        u16 color = j == gSaveBlock2Ptr->playerGender ? RGB(31,27,0) : RGB(4,10,20);
        int x = 13 + 118*j;
        for (i = 0; i <= 96; i++)
        {
            screen[36*240+x+i] = screen[130*240+x+i] = color;
            if (i <= 94) screen[(36+i)*240+x] = screen[(36+i)*240+x+96] = color;
        }
    }
}

static void ZapSelectInput(void)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        gSaveBlock2Ptr->playerGender ^= 1;
        ZapFrame();
        PlaySE(SE_SELECT);
    }
    if (JOY_NEW(B_BUTTON))
        SetMainCallback2(CB2_InitMainMenu);
    else if (JOY_NEW(A_BUTTON))
    {
        gSaveBlock2Ptr->playerName[0] = EOS;
        DoNamingScreen(NAMING_SCREEN_PLAYER, gSaveBlock2Ptr->playerName,
                       gSaveBlock2Ptr->playerGender, 0, 0, CB2_ZapPrologue);
    }
}

void CB2_ZapSelect(void)
{
    ZapCanvas(sZapChoice);
    gSaveBlock2Ptr->playerGender = MALE;
    ZapFrame();
    SetMainCallback2(ZapSelectInput);
}
