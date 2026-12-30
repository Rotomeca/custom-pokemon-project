#include "global.h"
#include "obscurs_dex.h"
#include "bg.h"
#include "battle_main.h"
#include "gpu_regs.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "move.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "region_map.h"
#include "scanline_effect.h"
#include "shadow.h"
#include "sound.h"
#include "string_util.h"
#include "trainer_pokemon_sprites.h"
#include "util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/region_map_sections.h"

#include "data/obscurs_dex.h"

#define LIST_ROWS    7
#define ROW_HEIGHT   16
#define LIST_Y       24
#define INFO_X       102
#define INFO_HEIGHT  14
#define MON_X        48
#define MON_Y        64
#define NO_SPRITE    0xFFFF

// Couleurs de la palette de l'écran (mêmes tons que le Pokédex)
enum
{
    COL_NONE,
    COL_WHITE,
    COL_TEXT,
    COL_SHADOW,
    COL_GREEN,
    COL_DARK_GREEN,
    COL_YELLOW,
    COL_FRAME,
    COL_PINK,
};

static const u8 sText_Title[] = _("OBSCURS DEX");
static const u8 sText_Purified[] = _("PURIFIÉS");
static const u8 sText_OutOf[] = _("/");
static const u8 sText_Number[] = _("Nº");
static const u8 sText_Unknown[] = _("??????????");
static const u8 sText_BigUnknown[] = _("?");
static const u8 sText_UnknownInfo1[] = _("On ne sait encore");
static const u8 sText_UnknownInfo2[] = _("rien de lui.");
static const u8 sText_Types[] = _("Type : ");
static const u8 sText_Place[] = _("Lieu : ");
static const u8 sText_PlaceUnknown[] = _("inconnu");
static const u8 sText_PlaceLab[] = _("Labo secret");
static const u8 sText_Slash[] = _("/");
static const u8 sText_Space[] = _(" ");
static const u8 sText_Level[] = _("Niv. ");
static const u8 sText_SeenOnly[] = _("Pas encore capturé.");
static const u8 sText_Missed1[] = _("Raté : chez le");
static const u8 sText_Missed2[] = _("professeur, à");
static const u8 sText_Missed3[] = _("retenter au labo.");
static const u8 sText_NotPurified[] = _("Non purifié");
static const u8 sText_PurifiedState[] = _("Purifié");
static const u8 sText_SpecialMove[] = _("Attaque spéciale :");
static const u8 sText_SpecialHidden[] = _("??????");
static const u8 sText_HelpList[] = _("{A_BUTTON} FICHE   {B_BUTTON} QUITTER");
static const u8 sText_HelpEntry[] = _("{B_BUTTON} RETOUR À LA LISTE");

static const u16 sPalette[16] =
{
    [COL_NONE]       = RGB(0, 0, 0),
    [COL_WHITE]      = RGB(31, 31, 31),
    [COL_TEXT]       = RGB(8, 8, 9),
    [COL_SHADOW]     = RGB(22, 22, 23),
    [COL_GREEN]      = RGB(13, 25, 11),
    [COL_DARK_GREEN] = RGB(7, 16, 6),
    [COL_YELLOW]     = RGB(30, 30, 12),
    [COL_FRAME]      = RGB(7, 9, 11),
    [COL_PINK]       = RGB(28, 6, 22),
};

static const u8 sTextColors[] = { TEXT_COLOR_TRANSPARENT, COL_TEXT, COL_SHADOW };
static const u8 sTextColorsLight[] = { TEXT_COLOR_TRANSPARENT, COL_WHITE, COL_FRAME };

static const struct BgTemplate sBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .priority = 0,
    },
};

static const struct WindowTemplate sWindowTemplates[] =
{
    {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 30,
        .height = 20,
        .paletteNum = 15,
        .baseBlock = 1,
    },
    DUMMY_WIN_TEMPLATE,
};

static EWRAM_DATA u16 sSelected = 0; // Numéro de l'Obscur sélectionné, 1 à MAX_SHADOW_ID
static EWRAM_DATA u16 sSpriteId = 0;
static EWRAM_DATA bool8 sShowEntry = FALSE; // FALSE : liste, TRUE : fiche

const struct ObscursDexEntry *GetObscursDexEntry(u32 shadowId)
{
    if (shadowId == 0 || shadowId > MAX_SHADOW_ID)
        return NULL;
    return &sObscursDexEntries[shadowId - 1];
}

static void Print(u32 x, u32 y, const u8 *text)
{
    AddTextPrinterParameterized4(0, GetFontIdToFit(text, FONT_NORMAL, 0, 230 - x), x, y, 0, 0, sTextColors, TEXT_SKIP_DRAW, text);
}

static void PrintLight(u32 x, u32 y, const u8 *text)
{
    AddTextPrinterParameterized4(0, FONT_NARROW, x, y, 0, 0, sTextColorsLight, TEXT_SKIP_DRAW, text);
}

static void Fill(u32 color, u32 x, u32 y, u32 width, u32 height)
{
    FillWindowPixelRect(0, PIXEL_FILL(color), x, y, width, height);
}

static void DrawFrame(u32 color, u32 x, u32 y, u32 width, u32 height)
{
    Fill(COL_FRAME, x, y, width, height);
    Fill(color, x + 2, y + 2, width - 4, height - 4);
}

static void DrawBackground(void)
{
    u8 *ptr;

    FillWindowPixelBuffer(0, PIXEL_FILL(COL_GREEN));
    for (u32 y = 0; y < DISPLAY_HEIGHT; y += 4)
        Fill(COL_DARK_GREEN, 0, y, DISPLAY_WIDTH, 2);

    Fill(COL_WHITE, 8, 3, 80, 15);
    Print(14, 3, sText_Title);

    DrawFrame(COL_WHITE, 8, 24, 80, 80);
    DrawFrame(COL_YELLOW, 96, 19, 140, 122);

    Fill(COL_FRAME, 8, 108, 80, 33);
    PrintLight(24, 109, sText_Purified);
    ptr = ConvertIntToDecimalStringN(gStringVar4, CountObscursDexPurified(), STR_CONV_MODE_LEFT_ALIGN, 3);
    ptr = StringCopy(ptr, sText_OutOf);
    ConvertIntToDecimalStringN(ptr, MAX_SHADOW_ID, STR_CONV_MODE_LEFT_ALIGN, 3);
    PrintLight(32, 124, gStringVar4);

    Fill(COL_FRAME, 0, 144, DISPLAY_WIDTH, 16);
    PrintLight(8, 145, sShowEntry ? sText_HelpEntry : sText_HelpList);
}

// Numéro et nom de l'Obscur, dans gStringVar1
static void BufferName(u32 shadowId)
{
    u8 *ptr = StringCopy(gStringVar1, sText_Number);

    ptr = ConvertIntToDecimalStringN(ptr, shadowId, STR_CONV_MODE_LEADING_ZEROS, 3);
    ptr = StringCopy(ptr, sText_Space);
    if (GetObscursDexState(shadowId) == OBSCURS_DEX_UNKNOWN)
        StringCopy(ptr, sText_Unknown);
    else
        StringCopy(ptr, GetSpeciesName(GetObscursDexEntry(shadowId)->species));
}

static void DrawList(void)
{
    u32 top = sSelected > LIST_ROWS / 2 ? sSelected - LIST_ROWS / 2 : 1;

    top = min(top, MAX_SHADOW_ID - LIST_ROWS + 1);
    for (u32 i = 0; i < LIST_ROWS; i++)
    {
        u32 id = top + i;
        u32 y = LIST_Y + i * ROW_HEIGHT;

        if (id == sSelected)
        {
            Fill(COL_WHITE, 100, y, 126, ROW_HEIGHT);
            Fill(COL_PINK, 100, y, 3, ROW_HEIGHT);
        }
        BufferName(id);
        Print(108, y, gStringVar1);
        if (GetObscursDexState(id) == OBSCURS_DEX_PURIFIED)
            Fill(COL_PINK, 218, y + 5, 6, 6);
    }

    // Barre de défilement
    Fill(COL_SHADOW, 230, 24, 2, 112);
    Fill(COL_FRAME, 228, 24 + (sSelected - 1) * 104 / (MAX_SHADOW_ID - 1), 6, 8);
}

static void PrintInfo(u32 line, const u8 *text)
{
    Print(INFO_X, 23 + line * INFO_HEIGHT, text);
}

static void DrawEntry(void)
{
    const struct ObscursDexEntry *entry = GetObscursDexEntry(sSelected);
    u32 state = GetObscursDexState(sSelected);
    u32 place = GetObscursDexPlace(sSelected);
    u8 *ptr;

    BufferName(sSelected);
    PrintInfo(0, gStringVar1);

    if (state == OBSCURS_DEX_UNKNOWN)
    {
        PrintInfo(1, sText_UnknownInfo1);
        PrintInfo(2, sText_UnknownInfo2);
        return;
    }

    ptr = StringCopy(gStringVar2, sText_Types);
    ptr = StringCopy(ptr, gTypesInfo[gSpeciesInfo[entry->species].types[0]].name);
    if (gSpeciesInfo[entry->species].types[1] != gSpeciesInfo[entry->species].types[0])
    {
        ptr = StringCopy(ptr, sText_Slash);
        StringCopy(ptr, gTypesInfo[gSpeciesInfo[entry->species].types[1]].name);
    }
    PrintInfo(1, gStringVar2);

    ptr = StringCopy(gStringVar3, sText_Place);
    if (place == 0)
        StringCopy(ptr, sText_PlaceUnknown);
    else if (place - 1 == MAPSEC_SECRET_BASE) // Le labo secret partage la section des bases secrètes
        StringCopy(ptr, sText_PlaceLab);
    else
        GetMapName(ptr, place - 1, 0);
    PrintInfo(2, gStringVar3);

    switch (state)
    {
    case OBSCURS_DEX_SEEN:
        PrintInfo(3, sText_SeenOnly);
        break;
    case OBSCURS_DEX_MISSED:
        PrintInfo(3, sText_Missed1);
        PrintInfo(4, sText_Missed2);
        PrintInfo(5, sText_Missed3);
        break;
    default:
        ptr = StringCopy(gStringVar4, sText_Level);
        ConvertIntToDecimalStringN(ptr, entry->level, STR_CONV_MODE_LEFT_ALIGN, 3);
        PrintInfo(3, gStringVar4);
        PrintInfo(4, state == OBSCURS_DEX_PURIFIED ? sText_PurifiedState : sText_NotPurified);
        PrintInfo(5, sText_SpecialMove);
        PrintInfo(6, state == OBSCURS_DEX_PURIFIED ? GetMoveName(entry->specialMove) : sText_SpecialHidden);
        break;
    }
}

// Sprite de l'Obscur sélectionné, teinté en violet tant qu'il n'est pas purifié
static void UpdateMonSprite(void)
{
    u32 state = GetObscursDexState(sSelected);

    if (sSpriteId != NO_SPRITE)
    {
        FreeAndDestroyMonPicSprite(sSpriteId);
        sSpriteId = NO_SPRITE;
    }
    if (state == OBSCURS_DEX_UNKNOWN)
    {
        Print(45, 56, sText_BigUnknown);
        return;
    }

    sSpriteId = CreateMonPicSprite(GetObscursDexEntry(sSelected)->species, FALSE, 0, TRUE, MON_X, MON_Y, 0, TAG_NONE);
    if (sSpriteId != NO_SPRITE && state != OBSCURS_DEX_PURIFIED)
    {
        BlendPalette(OBJ_PLTT_ID(0), 16, SHADOW_TINT_COEFF, SHADOW_TINT_COLOR);
        CpuCopy16(&gPlttBufferFaded[OBJ_PLTT_ID(0)], &gPlttBufferUnfaded[OBJ_PLTT_ID(0)], PLTT_SIZE_4BPP);
    }
}

static void DrawScreen(void)
{
    DrawBackground();
    if (sShowEntry)
        DrawEntry();
    else
        DrawList();
    UpdateMonSprite();
    CopyWindowToVram(0, COPYWIN_FULL);
}

static void VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void MainCB2(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void Task_FadeOut(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (sSpriteId != NO_SPRITE)
            FreeAndDestroyMonPicSprite(sSpriteId);
        FreeAllWindowBuffers();
        DestroyTask(taskId);
        SetMainCallback2(CB2_ReturnToFieldWithOpenMenu);
    }
}

static void Task_Main(u8 taskId)
{
    u32 previous = sSelected;

    if (gPaletteFade.active)
        return;

    if (JOY_NEW(B_BUTTON))
    {
        if (sShowEntry)
        {
            PlaySE(SE_SELECT);
            sShowEntry = FALSE;
            DrawScreen();
            return;
        }
        PlaySE(SE_PC_OFF);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_FadeOut;
        return;
    }
    if (JOY_NEW(A_BUTTON) && !sShowEntry)
    {
        PlaySE(SE_SELECT);
        sShowEntry = TRUE;
        DrawScreen();
        return;
    }
    if (JOY_REPEAT(DPAD_DOWN))
        sSelected = sSelected == MAX_SHADOW_ID ? 1 : sSelected + 1;
    else if (JOY_REPEAT(DPAD_UP))
        sSelected = sSelected == 1 ? MAX_SHADOW_ID : sSelected - 1;
    else if (JOY_REPEAT(DPAD_RIGHT))
        sSelected = min(sSelected + LIST_ROWS, MAX_SHADOW_ID);
    else if (JOY_REPEAT(DPAD_LEFT))
        sSelected = sSelected > LIST_ROWS ? sSelected - LIST_ROWS : 1;

    if (sSelected != previous)
    {
        PlaySE(SE_SELECT);
        DrawScreen();
    }
}

static void CB2_Init(void)
{
    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0);
    SetGpuReg(REG_OFFSET_BG0HOFS, 0);
    SetGpuReg(REG_OFFSET_BG0VOFS, 0);
    DmaFill16(3, 0, VRAM, VRAM_SIZE);
    DmaFill32(3, 0, OAM, OAM_SIZE);
    DmaFill16(3, 0, PLTT, PLTT_SIZE);
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    FreeAllSpritePalettes();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
    ResetAllPicSprites();
    LoadPalette(sPalette, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    PutWindowTilemap(0);
    sSpriteId = NO_SPRITE;
    sShowEntry = FALSE;
    DrawScreen();
    ShowBg(0);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON);
    BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    EnableInterrupts(1);
    SetVBlankCallback(VBlankCB);
    SetMainCallback2(MainCB2);
    CreateTask(Task_Main, 0);
}

void Task_OpenObscursDexFromStartMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        CleanupOverworldWindowsAndTilemaps();
        sSelected = 1;
        SetMainCallback2(CB2_Init);
        DestroyTask(taskId);
    }
}
