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
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/region_map_sections.h"

#include "data/obscurs_dex.h"

#define LINE_HEIGHT 16
#define PAGE_SKIP   10

static const u8 sText_Title[] = _("OBSCURS DEX");
static const u8 sText_Purified[] = _("Purifiés : ");
static const u8 sText_OutOf[] = _("/");
static const u8 sText_Number[] = _("Nº");
static const u8 sText_Unknown[] = _("??????????");
static const u8 sText_UnknownInfo[] = _("On ne sait encore rien de lui.");
static const u8 sText_Types[] = _("Type : ");
static const u8 sText_Place[] = _("Lieu : ");
static const u8 sText_PlaceUnknown[] = _("inconnu");
static const u8 sText_Slash[] = _(" / ");
static const u8 sText_Space[] = _(" ");
static const u8 sText_TwoSpaces[] = _("  ");
static const u8 sText_Level[] = _("Niv. ");
static const u8 sText_SeenOnly[] = _("Pas encore capturé.");
static const u8 sText_Missed[] = _("Raté : chez le professeur,\nà retenter au labo.");
static const u8 sText_NotPurified[] = _("Non purifié");
static const u8 sText_PurifiedState[] = _("Purifié");
static const u8 sText_SpecialMove[] = _("Attaque spéciale : ");
static const u8 sText_SpecialHidden[] = _("Attaque spéciale : ??????");
static const u8 sText_Help[] = _("HAUT/BAS : changer   GAUCHE/DROITE : 10 par 10   B : quitter");

static const u8 sTextColors[] = { TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY };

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
        .tilemapLeft = 1,
        .tilemapTop = 1,
        .width = 28,
        .height = 18,
        .paletteNum = 15,
        .baseBlock = 1,
    },
    DUMMY_WIN_TEMPLATE,
};

static EWRAM_DATA u16 sSelected = 0; // Numéro de l'Obscur affiché, 1 à MAX_SHADOW_ID

const struct ObscursDexEntry *GetObscursDexEntry(u32 shadowId)
{
    if (shadowId == 0 || shadowId > MAX_SHADOW_ID)
        return NULL;
    return &sObscursDexEntries[shadowId - 1];
}

static void Print(u32 y, const u8 *text)
{
    AddTextPrinterParameterized4(0, FONT_NORMAL, 4, y, 0, 0, sTextColors, TEXT_SKIP_DRAW, text);
}

static u8 *AppendTypes(u8 *dest, enum Species species)
{
    u32 type1 = gSpeciesInfo[species].types[0];
    u32 type2 = gSpeciesInfo[species].types[1];

    dest = StringCopy(dest, gTypesInfo[type1].name);
    if (type2 != type1)
    {
        dest = StringCopy(dest, sText_Slash);
        dest = StringCopy(dest, gTypesInfo[type2].name);
    }
    return dest;
}

static void DrawEntry(void)
{
    const struct ObscursDexEntry *entry = GetObscursDexEntry(sSelected);
    u32 state = GetObscursDexState(sSelected);
    u32 place = GetObscursDexPlace(sSelected);
    u8 *ptr;

    FillWindowPixelBuffer(0, PIXEL_FILL(1));

    // En-tête : titre et compteur de Pokémon purifiés
    Print(0, sText_Title);
    ptr = StringCopy(gStringVar4, sText_Purified);
    ptr = ConvertIntToDecimalStringN(ptr, CountObscursDexPurified(), STR_CONV_MODE_LEFT_ALIGN, 3);
    ptr = StringCopy(ptr, sText_OutOf);
    ConvertIntToDecimalStringN(ptr, MAX_SHADOW_ID, STR_CONV_MODE_LEFT_ALIGN, 3);
    AddTextPrinterParameterized4(0, FONT_NORMAL, 130, 0, 0, 0, sTextColors, TEXT_SKIP_DRAW, gStringVar4);

    // Numéro et nom
    ptr = StringCopy(gStringVar1, sText_Number);
    ptr = ConvertIntToDecimalStringN(ptr, sSelected, STR_CONV_MODE_LEADING_ZEROS, 3);
    ptr = StringAppend(gStringVar1, sText_Space);
    if (state == OBSCURS_DEX_UNKNOWN)
        StringAppend(gStringVar1, sText_Unknown);
    else
        StringAppend(gStringVar1, GetSpeciesName(entry->species));
    Print(2 * LINE_HEIGHT, gStringVar1);

    if (state == OBSCURS_DEX_UNKNOWN)
    {
        Print(3 * LINE_HEIGHT, sText_UnknownInfo);
    }
    else
    {
        ptr = StringCopy(gStringVar2, sText_Types);
        AppendTypes(ptr, entry->species);
        Print(3 * LINE_HEIGHT, gStringVar2);

        ptr = StringCopy(gStringVar3, sText_Place);
        if (place == 0)
            StringCopy(ptr, sText_PlaceUnknown);
        else
            GetMapName(ptr, place - 1, 0);
        Print(4 * LINE_HEIGHT, gStringVar3);

        switch (state)
        {
        case OBSCURS_DEX_SEEN:
            Print(5 * LINE_HEIGHT, sText_SeenOnly);
            break;
        case OBSCURS_DEX_MISSED:
            Print(5 * LINE_HEIGHT, sText_Missed);
            break;
        default:
            ptr = StringCopy(gStringVar4, sText_Level);
            ptr = ConvertIntToDecimalStringN(ptr, entry->level, STR_CONV_MODE_LEFT_ALIGN, 3);
            ptr = StringAppend(gStringVar4, sText_TwoSpaces);
            StringAppend(gStringVar4, state == OBSCURS_DEX_PURIFIED ? sText_PurifiedState : sText_NotPurified);
            Print(5 * LINE_HEIGHT, gStringVar4);
            if (state == OBSCURS_DEX_PURIFIED)
            {
                ptr = StringCopy(gStringVar4, sText_SpecialMove);
                StringCopy(ptr, GetMoveName(entry->specialMove));
                Print(6 * LINE_HEIGHT, gStringVar4);
            }
            else
            {
                Print(6 * LINE_HEIGHT, sText_SpecialHidden);
            }
            break;
        }
    }

    Print(8 * LINE_HEIGHT + 8, sText_Help);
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
        PlaySE(SE_PC_OFF);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_FadeOut;
        return;
    }
    if (JOY_REPEAT(DPAD_DOWN))
        sSelected = sSelected == MAX_SHADOW_ID ? 1 : sSelected + 1;
    else if (JOY_REPEAT(DPAD_UP))
        sSelected = sSelected == 1 ? MAX_SHADOW_ID : sSelected - 1;
    else if (JOY_REPEAT(DPAD_RIGHT))
        sSelected = min(sSelected + PAGE_SKIP, MAX_SHADOW_ID);
    else if (JOY_REPEAT(DPAD_LEFT))
        sSelected = sSelected > PAGE_SKIP ? sSelected - PAGE_SKIP : 1;

    if (sSelected != previous)
    {
        PlaySE(SE_SELECT);
        DrawEntry();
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
    LoadPalette(GetTextWindowPalette(0), BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    PutWindowTilemap(0);
    DrawEntry();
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
