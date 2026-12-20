static const u16 sZapSportPalette11[] = {31775, 24479, 24445, 21308, 17113, 12887, 13843, 12784, 8559, 7466, 8422, 3172, 3138, 1025, 0, 0};
static const u16 sZapSportPalette01[] = {31775, 24479, 15033, 12719, 17768, 11561, 14630, 14597, 11461, 9380, 6276, 5218, 2081, 1024, 0, 0};
static const u16 sZapPal0[] = {0, 4162, 10403, 17670, 20287, 10713, 32767, 6242, 12550, 20974, 15554, 6015, 7313, 12573, 32297, 28170};
static const u8 sZapTiles00[] ALIGNED(4) = INCBIN_U8("graphics/zap/look00.bin");
static const struct SpriteFrameImage sZapFrames00[] = {
    {sZapTiles00 + 0 * 256, 256},
    {sZapTiles00 + 1 * 256, 256},
    {sZapTiles00 + 2 * 256, 256},
    {sZapTiles00 + 3 * 256, 256},
    {sZapTiles00 + 4 * 256, 256},
    {sZapTiles00 + 5 * 256, 256},
    {sZapTiles00 + 6 * 256, 256},
    {sZapTiles00 + 7 * 256, 256},
    {sZapTiles00 + 8 * 256, 256},
    {sZapTiles00 + 9 * 256, 256},
    {sZapTiles00 + 10 * 256, 256},
    {sZapTiles00 + 11 * 256, 256},
    {sZapTiles00 + 12 * 256, 256},
    {sZapTiles00 + 13 * 256, 256},
    {sZapTiles00 + 14 * 256, 256},
    {sZapTiles00 + 15 * 256, 256},
    {sZapTiles00 + 16 * 256, 256},
    {sZapTiles00 + 17 * 256, 256},
};
static const struct ObjectEventGraphicsInfo sZapLook00 = {
    .tileTag = TAG_NONE, .paletteTag = 0x1124,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_BRIDGE_REFLECTION,
    .size = 512, .width = 16, .height = 32, .paletteSlot = PALSLOT_PLAYER,
    .shadowSize = SHADOW_SIZE_M, .tracks = TRACKS_FOOT,
    .oam = &gObjectEventBaseOam_16x32, .subspriteTables = sOamTables_16x32,
    .anims = sAnimTable_BrendanMayNormal, .images = sZapFrames00,
    .affineAnims = gDummySpriteAffineAnimTable,
};
static const u8 sZapTiles01[] ALIGNED(4) = INCBIN_U8("graphics/zap/look01.bin");
static const struct SpriteFrameImage sZapFrames01[] = {
    {sZapTiles01 + 0, 512},
    {sZapTiles01 + 512, 512},
    {sZapTiles01 + 1024, 512},
    {sZapTiles01 + 1536, 512},
    {sZapTiles01 + 2048, 512},
    {sZapTiles01 + 2560, 512},
    {sZapTiles01 + 3072, 512},
    {sZapTiles01 + 3584, 512},
    {sZapTiles01 + 4096, 512},
    {sZapTiles01 + 4608, 512},
    {sZapTiles01 + 5120, 512},
    {sZapTiles01 + 5632, 512},
    {sZapTiles01 + 6144, 512},
    {sZapTiles01 + 6656, 512},
    {sZapTiles01 + 7168, 512},
    {sZapTiles01 + 7680, 512},
    {sZapTiles01 + 8192, 512},
    {sZapTiles01 + 8704, 512},
};
static const struct ObjectEventGraphicsInfo sZapLook01 = {
    .tileTag = TAG_NONE, .paletteTag = 0x112C,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_BRIDGE_REFLECTION,
    .size = 512, .width = 32, .height = 32, .paletteSlot = PALSLOT_PLAYER,
    .shadowSize = SHADOW_SIZE_M, .tracks = TRACKS_FOOT,
    .oam = &gObjectEventBaseOam_32x32, .subspriteTables = sOamTables_32x32,
    .anims = sAnimTable_BrendanMayNormal, .images = sZapFrames01,
    .affineAnims = gDummySpriteAffineAnimTable,
};
static const u16 sZapPal1[] = {0, 4162, 14902, 22364, 20287, 10713, 32767, 6242, 12550, 20974, 15554, 6015, 7313, 12573, 32297, 26559};
static const u8 sZapTiles10[] ALIGNED(4) = INCBIN_U8("graphics/zap/look10.bin");
static const struct SpriteFrameImage sZapFrames10[] = {
    {sZapTiles10 + 0 * 256, 256},
    {sZapTiles10 + 1 * 256, 256},
    {sZapTiles10 + 2 * 256, 256},
    {sZapTiles10 + 3 * 256, 256},
    {sZapTiles10 + 4 * 256, 256},
    {sZapTiles10 + 5 * 256, 256},
    {sZapTiles10 + 6 * 256, 256},
    {sZapTiles10 + 7 * 256, 256},
    {sZapTiles10 + 8 * 256, 256},
    {sZapTiles10 + 9 * 256, 256},
    {sZapTiles10 + 10 * 256, 256},
    {sZapTiles10 + 11 * 256, 256},
    {sZapTiles10 + 12 * 256, 256},
    {sZapTiles10 + 13 * 256, 256},
    {sZapTiles10 + 14 * 256, 256},
    {sZapTiles10 + 15 * 256, 256},
    {sZapTiles10 + 16 * 256, 256},
    {sZapTiles10 + 17 * 256, 256},
};
static const struct ObjectEventGraphicsInfo sZapLook10 = {
    .tileTag = TAG_NONE, .paletteTag = 0x1125,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_BRIDGE_REFLECTION,
    .size = 512, .width = 16, .height = 32, .paletteSlot = PALSLOT_PLAYER,
    .shadowSize = SHADOW_SIZE_M, .tracks = TRACKS_FOOT,
    .oam = &gObjectEventBaseOam_16x32, .subspriteTables = sOamTables_16x32,
    .anims = sAnimTable_BrendanMayNormal, .images = sZapFrames10,
    .affineAnims = gDummySpriteAffineAnimTable,
};
static const u8 sZapTiles11[] ALIGNED(4) = INCBIN_U8("graphics/zap/look11.bin");
static const struct SpriteFrameImage sZapFrames11[] = {
    {sZapTiles11 + 0, 512},
    {sZapTiles11 + 512, 512},
    {sZapTiles11 + 1024, 512},
    {sZapTiles11 + 1536, 512},
    {sZapTiles11 + 2048, 512},
    {sZapTiles11 + 2560, 512},
    {sZapTiles11 + 3072, 512},
    {sZapTiles11 + 3584, 512},
    {sZapTiles11 + 4096, 512},
    {sZapTiles11 + 4608, 512},
    {sZapTiles11 + 5120, 512},
    {sZapTiles11 + 5632, 512},
    {sZapTiles11 + 6144, 512},
    {sZapTiles11 + 6656, 512},
    {sZapTiles11 + 7168, 512},
    {sZapTiles11 + 7680, 512},
    {sZapTiles11 + 8192, 512},
    {sZapTiles11 + 8704, 512},
};
static const struct ObjectEventGraphicsInfo sZapLook11 = {
    .tileTag = TAG_NONE, .paletteTag = 0x112D,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_BRIDGE_REFLECTION,
    .size = 512, .width = 32, .height = 32, .paletteSlot = PALSLOT_PLAYER,
    .shadowSize = SHADOW_SIZE_M, .tracks = TRACKS_FOOT,
    .oam = &gObjectEventBaseOam_32x32, .subspriteTables = sOamTables_32x32,
    .anims = sAnimTable_BrendanMayNormal, .images = sZapFrames11,
    .affineAnims = gDummySpriteAffineAnimTable,
};
