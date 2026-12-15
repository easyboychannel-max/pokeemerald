static const u8 sZapItemsLabel[] = _("Strumenti");
static const u8 sZapBallsLabel[] = _("Poké Ball");
static const u8 sZapMachinesLabel[] = _("MT e MN");
static const u8 sZapHeldLabel[] = _("Strumenti tenuti");
static const u8 sZapBreedingLabel[] = _("Allevamento");
static const u8 sZapMegaLabel[] = _("Megapietre");
static const u8 sZapTreasureLabel[] = _("Tesori");
static const u8 sZapStarsLabel[] = _("Preferiti");
static const u8 sZapTitleLabel[] = _("ZAINO");
static const u8 sZapSortLabel[] = _("A-Z");
static const u8 sZapArrowLabel[] = _(">");
static const u8 sZapQtyLabel[] = _("Qtà");
static const u8 sZapFullLabel[] = _("Lista piena");
static const u8 sZapRemoveLabel[] = _("R  Rimuovi");
static const u8 sZapFavoriteLabel[] = _("R  Preferito");
static const u8 sZapEmptyLabel[] = _("Vuoto");
static const u8 sZapControlsLabel[] = _("A Apri   B Esci   SELECT Ordina");
static const u8 sZapScrollLabel[] = _("< > Scorri");
// Field bag index. All entries point into the five native pockets.
static const u8 *const sZapTabs[] = {
    sZapItemsLabel, sZapBallsLabel,
    sZapMachinesLabel, sZapHeldLabel,
    sZapBreedingLabel, sZapMegaLabel,
    sZapTreasureLabel, sZapStarsLabel
};
static const u16 sZapStars[] = {VAR_UNUSED_0x4083, VAR_UNUSED_0x408B,
    VAR_UNUSED_0x4091, VAR_UNUSED_0x409B, VAR_UNUSED_0x409D, VAR_UNUSED_0x40A1};
static const struct WindowTemplate sZapWindows[] = {
    {0, 0, 0, 30, 20, 0, 1}, DUMMY_WIN_TEMPLATE
};
static const u16 sZapBagPalette[16] = {
    0, RGB(2,4,9), RGB(31,31,31), RGB(7,12,20), RGB(27,28,31),
    RGB(14,26,31), RGB(31,26,2), RGB(5,13,27), RGB(16,19,24)
};
struct ZapStack { u16 id; u8 pocket, slot; };
static EWRAM_DATA struct ZapStack sZapList[BAG_ITEMS_COUNT + BAG_KEYITEMS_COUNT + BAG_POKEBALLS_COUNT + BAG_TMHM_COUNT + BAG_BERRIES_COUNT] = {0};
static EWRAM_DATA u16 sZapCount = 0;
static EWRAM_DATA u16 sZapRow = 0;
static EWRAM_DATA u8 sZapTab = 0;
static EWRAM_DATA bool8 sZapSort = FALSE;
static EWRAM_DATA bool8 sZapFull = FALSE;

static int ZapFavorite(u16 id)
{
    int i;
    for (i = 0; i < ARRAY_COUNT(sZapStars); i++)
        if (VarGet(sZapStars[i]) == id)
            return i;
    return -1;
}

static int ZapTabFor(u16 item, int pocket)
{
    if (pocket == BALLS_POCKET) return 1;
    if (pocket == TMHM_POCKET) return 2;
    if (pocket != ITEMS_POCKET) return 0;
    if (item == ITEM_EVERSTONE || item == ITEM_SEA_INCENSE || item == ITEM_LAX_INCENSE) return 4;
    if (item == ITEM_TINY_MUSHROOM || item == ITEM_BIG_MUSHROOM
        || (item >= ITEM_PEARL && item <= ITEM_NUGGET)) return 6;
    if (GetItemHoldEffect(item)) return 3;
    return 0;
}

static void ZapCollect(void)
{
    int p, i, j;
    sZapCount = 0;
    for (p = 0; p < POCKETS_COUNT; p++)
    {
        for (i = 0; i < gBagPockets[p].capacity; i++)
        {
            u16 id = gBagPockets[p].itemSlots[i].itemId;
            if (!id || (sZapTab == 7 ? ZapFavorite(id) < 0 : ZapTabFor(id, p) != sZapTab))
                continue;
            j = sZapCount++;
            while (sZapSort && j && StringCompare(GetItemName(id), GetItemName(sZapList[j-1].id)) < 0)
            {
                sZapList[j] = sZapList[j-1];
                j--;
            }
            sZapList[j] = (struct ZapStack){id, p, i};
        }
    }
    if (sZapRow >= sZapCount) sZapRow = 0;
}

static void ZapLabel(int x, int y, u8 fg, u8 bg, const u8 *label)
{
    u8 colors[] = {bg, fg, bg};
    AddTextPrinterParameterized3(0, FONT_SMALL, x, y, colors, TEXT_SKIP_DRAW, label);
}

static void ZapDrawBag(void)
{
    int i;
    u8 num[8];
    FillWindowPixelBuffer(0, PIXEL_FILL(1));
    for (i = 2; i < 137; i += 5)
        FillWindowPixelRect(0, 3, 0, i, 94, 1);
    FillWindowPixelRect(0, 1, 0, 0, 94, 19);
    ZapLabel(7, 2, 2, 1, sZapTitleLabel);
    if (sZapSort) ZapLabel(62, 2, 6, 1, sZapSortLabel);
    // Handle, shoulder straps, shell, pocket and clasp.
    FillWindowPixelRect(0, 8, 36, 24, 21, 10);
    FillWindowPixelRect(0, 1, 39, 27, 15, 6);
    FillWindowPixelRect(0, 1, 18, 44, 58, 31);
    FillWindowPixelRect(0, 7, 20, 47, 54, 23);
    for (i = 0; i < 47; i++)
    {
        int pad = i < 10 ? 10-i : i > 40 ? i-40 : 0;
        FillWindowPixelRect(0, 1, 23+pad, 31+i, 48-2*pad, 1);
        FillWindowPixelRect(0, i < 6 ? 2 : 4, 25+pad, 31+i, 44-2*pad, 1);
    }
    FillWindowPixelRect(0, 3, 30, 48, 34, 26);
    FillWindowPixelRect(0, 7, 32, 50, 30, 21);
    FillWindowPixelRect(0, 5, 33, 51, 28, 2);
    FillWindowPixelRect(0, 2, 43, 58, 8, 8);
    FillWindowPixelRect(0, 7, 46, 60, 2, 4);
    FillWindowPixelRect(0, 1, 3, 83, 89, 54);
    for (i = 0; i < 8; i++)
    {
        int y = 2 + i*17;
        int color = i == sZapTab ? 5 : 4;
        FillWindowPixelRect(0, color, 95, y, 143, 16);
        FillWindowPixelRect(0, i == sZapTab ? 6 : 8, 95, y, 4, 16);
        ZapLabel(104, y, 1, color, sZapTabs[i]);
        if (i == sZapTab) ZapLabel(225, y, 7, color, sZapArrowLabel);
    }
    if (sZapCount)
    {
        struct ZapStack stack = sZapList[sZapRow];
        const u8 *name = GetItemName(stack.id);
        static const u8 potion[] = _("Pozione");
        static const u8 nugget[] = _("Pepita");
        static const u8 ball[] = _("Poké Ball");
        if (stack.id == ITEM_POTION) name = potion;
        if (stack.id == ITEM_NUGGET) name = nugget;
        if (stack.id == ITEM_POKE_BALL) name = ball;
        ZapLabel(6, 84, 2, 1, name);
        ConvertIntToDecimalStringN(num, BagGetQuantityByPocketPosition(stack.pocket+1, stack.slot), STR_CONV_MODE_LEFT_ALIGN, 3);
        ZapLabel(6, 101, 5, 1, sZapQtyLabel);
        ZapLabel(33, 101, 2, 1, num);
        ZapLabel(6, 118, 6, 1, sZapFull ? sZapFullLabel :
            ZapFavorite(stack.id) >= 0 ? sZapRemoveLabel : sZapFavoriteLabel);
    }
    else ZapLabel(10, 96, 4, 1, sZapEmptyLabel);
    FillWindowPixelRect(0, 5, 0, 139, 240, 1);
    ZapLabel(5, 141, 2, 1, sZapControlsLabel);
    ZapLabel(184, 141, 6, 1, sZapScrollLabel);
    PutWindowTilemap(0);
    CopyWindowToVram(0, COPYWIN_FULL);
}

static void ZapBagInput(void)
{
    u16 keys = JOY_NEW(A_BUTTON | B_BUTTON | R_BUTTON | SELECT_BUTTON | DPAD_ANY);
    if (!keys) return;
    sZapFull = FALSE;
    if (keys & B_BUTTON || (keys & A_BUTTON && sZapCount))
    {
        FreeAllWindowBuffers();
        if (keys & B_BUTTON)
            SetMainCallback2(CB2_ReturnToFieldWithOpenMenu);
        else
        {
            struct ZapStack stack = sZapList[sZapRow];
            gBagPosition.scrollPosition[stack.pocket] = stack.slot > 5 ? stack.slot - 5 : 0;
            gBagPosition.cursorPosition[stack.pocket] = stack.slot - gBagPosition.scrollPosition[stack.pocket];
            GoToBagMenu(ITEMMENULOCATION_FIELD, stack.pocket, CB2_ReturnToFieldWithOpenMenu);
        }
        return;
    }
    if (keys & (DPAD_UP | DPAD_DOWN))
    {
        sZapTab = (sZapTab + (keys & DPAD_UP ? 7 : 1)) % 8;
        sZapRow = 0;
    }
    else if (keys & SELECT_BUTTON)
    {
        sZapSort = !sZapSort;
        sZapRow = 0;
    }
    else if (sZapCount && keys & R_BUTTON)
    {
        u16 id = sZapList[sZapRow].id;
        int i = ZapFavorite(id);
        if (i >= 0) VarSet(sZapStars[i], 0);
        else if ((i = ZapFavorite(0)) >= 0) VarSet(sZapStars[i], id);
        else sZapFull = TRUE;
    }
    else if (sZapCount && keys & (DPAD_LEFT | DPAD_RIGHT))
        sZapRow = (sZapRow + (keys & DPAD_LEFT ? sZapCount-1 : 1)) % sZapCount;
    ZapCollect();
    ZapDrawBag();
}

static void ZapOpenBag(void)
{
    SetVBlankCallback(NULL);
    ResetVramOamAndBgCntRegs();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates_ItemMenu, 1);
    ResetAllBgsCoordinates();
    if (!InitWindows(sZapWindows))
    {
        SetMainCallback2(CB2_ReturnToFieldWithOpenMenu);
        return;
    }
    DeactivateAllTextPrinters();
    ResetPaletteFade();
    LoadPalette(sZapBagPalette, 0, sizeof(sZapBagPalette));
    TransferPlttBuffer();
    sZapRow = sZapTab = 0;
    sZapFull = FALSE;
    ZapCollect();
    ZapDrawBag();
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    ShowBg(0);
    SetMainCallback2(ZapBagInput);
}
