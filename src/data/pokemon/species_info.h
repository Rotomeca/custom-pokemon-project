#include "constants/abilities.h"
#include "constants/teaching_types.h"
#include "species_info/shared_dex_text.h"
#include "species_info/shared_front_pic_anims.h"

// Macros for ease of use.

#define EVOLUTION(...) (const struct Evolution[]) { __VA_ARGS__, { EVOLUTIONS_END }, }
#define CONDITIONS(...) ((const struct EvolutionParam[]) { __VA_ARGS__, {CONDITIONS_END} })

#define ANIM_FRAMES(...) (const union AnimCmd *const[]) { sAnim_GeneralFrame0, (const union AnimCmd[]) { __VA_ARGS__ ANIMCMD_END, }, }

#if P_FOOTPRINTS
#define FOOTPRINT(sprite) .footprint = gMonFootprint_## sprite,
#else
#define FOOTPRINT(sprite)
#endif

#if B_ENEMY_MON_SHADOW_STYLE >= GEN_4 && P_GBA_STYLE_SPECIES_GFX == FALSE
#define SHADOW(x, y, size)  .enemyShadowXOffset = x, .enemyShadowYOffset = y, .enemyShadowSize = size,
#define NO_SHADOW           .suppressEnemyShadow = TRUE,
#else
#define SHADOW(x, y, size)  .enemyShadowXOffset = 0, .enemyShadowYOffset = 0, .enemyShadowSize = 0,
#define NO_SHADOW           .suppressEnemyShadow = FALSE,
#endif

#define SIZE_32x32 1
#define SIZE_64x64 0

// Set .compressed = OW_GFX_COMPRESS
#define COMP OW_GFX_COMPRESS

#if OW_POKEMON_OBJECT_EVENTS
#if OW_PKMN_OBJECTS_SHARE_PALETTES == FALSE
#define OVERWORLD_PAL(...)                                  \
    .overworldPalette = DEFAULT(NULL, __VA_ARGS__),         \
    .overworldShinyPalette = DEFAULT_2(NULL, __VA_ARGS__),
#if P_GENDER_DIFFERENCES
#define OVERWORLD_PAL_FEMALE(...)                                 \
    .overworldPaletteFemale = DEFAULT(NULL, __VA_ARGS__),         \
    .overworldShinyPaletteFemale = DEFAULT_2(NULL, __VA_ARGS__),
#else
#define OVERWORLD_PAL_FEMALE(...)
#endif //P_GENDER_DIFFERENCES
#else
#define OVERWORLD_PAL(...)
#define OVERWORLD_PAL_FEMALE(...)
#endif //OW_PKMN_OBJECTS_SHARE_PALETTES == FALSE

#define OVERWORLD_DATA(picTable, _size, shadow, _tracks, _anims)                                                                     \
{                                                                                                                                       \
    .tileTag = TAG_NONE,                                                                                                                \
    .paletteTag = OBJ_EVENT_PAL_TAG_DYNAMIC,                                                                                            \
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,                                                                                     \
    .size = (_size == SIZE_32x32 ? 512 : 2048),                                                                                         \
    .width = (_size == SIZE_32x32 ? 32 : 64),                                                                                           \
    .height = (_size == SIZE_32x32 ? 32 : 64),                                                                                          \
    .paletteSlot = PALSLOT_NPC_1,                                                                                                       \
    .shadowSize = shadow,                                                                                                               \
    .inanimate = FALSE,                                                                                                                 \
    .compressed = COMP,                                                                                                                 \
    .tracks = _tracks,                                                                                                                  \
    .oam = (_size == SIZE_32x32 ? &gObjectEventBaseOam_32x32 : &gObjectEventBaseOam_64x64),                                             \
    .subspriteTables = (_size == SIZE_32x32 ? sOamTables_32x32 : sOamTables_64x64),                                                     \
    .anims = _anims,                                                                                                                    \
    .images = picTable,                                                                                                                 \
}

#define OVERWORLD(objEventPic, _size, shadow, _tracks, _anims, ...)                                 \
    .overworldData = OVERWORLD_DATA(objEventPic, _size, shadow, _tracks, _anims),                   \
    OVERWORLD_PAL(__VA_ARGS__)

#if P_GENDER_DIFFERENCES
#define OVERWORLD_FEMALE(objEventPic, _size, shadow, _tracks, _anims, ...)                          \
    .overworldDataFemale = OVERWORLD_DATA(objEventPic, _size, shadow, _tracks, _anims),             \
    OVERWORLD_PAL_FEMALE(__VA_ARGS__)
#else
#define OVERWORLD_FEMALE(...)
#endif //P_GENDER_DIFFERENCES

#else
#define OVERWORLD(...)
#define OVERWORLD_FEMALE(...)
#define OVERWORLD_PAL(...)
#define OVERWORLD_PAL_FEMALE(...)
#endif //OW_POKEMON_OBJECT_EVENTS

// Maximum value for a female Pokémon is 254 (MON_FEMALE) which is 100% female.
// 255 (MON_GENDERLESS) is reserved for genderless Pokémon.
#define PERCENT_FEMALE(percent) min(254, ((percent * 255) / 100))

#define MON_TYPES(type1, ...) { type1, DEFAULT(type1, __VA_ARGS__) }
#define MON_EGG_GROUPS(group1, ...) { group1, DEFAULT(group1, __VA_ARGS__) }

#define FLIP    0
#define NO_FLIP 1

const struct SpeciesInfo gSpeciesInfo[] =
{
    [SPECIES_NONE] =
    {
        .speciesName = _("??????????"),
        .cryId = CRY_PORYGON,
        .natDexNum = NATIONAL_DEX_NONE,
        .categoryName = _("Inconnu"),
        .height = 0,
        .weight = 0,
        .description = gFallbackPokedexText,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_CircledQuestionMark,
        .frontPicSize = MON_COORDS_SIZE(40, 40),
        .frontPicYOffset = 12,
        .frontAnimFrames = sAnims_TwoFramePlaceHolder,
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_CircledQuestionMark,
        .backPicSize = MON_COORDS_SIZE(40, 40),
        .backPicYOffset = 12,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_CircledQuestionMark,
        .shinyPalette = gMonShinyPalette_CircledQuestionMark,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        .pokemonJumpType = PKMN_JUMP_TYPE_NONE,
        FOOTPRINT(QuestionMark)
        SHADOW(-1, 0, SHADOW_SIZE_M)
    #if OW_POKEMON_OBJECT_EVENTS
        .overworldData = {
            .tileTag = TAG_NONE,
            .paletteTag = OBJ_EVENT_PAL_TAG_SUBSTITUTE,
            .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
            .size = 512,
            .width = 32,
            .height = 32,
            .paletteSlot = PALSLOT_NPC_1,
            .shadowSize = SHADOW_SIZE_M,
            .inanimate = FALSE,
            .compressed = COMP,
            .tracks = TRACKS_FOOT,
            .oam = &gObjectEventBaseOam_32x32,
            .subspriteTables = sOamTables_32x32,
            .anims = sAnimTable_Following,
            .images = sPicTable_Substitute,
        },
    #endif
        .levelUpLearnset = sNoneLevelUpLearnset,
        .teachableLearnset = sNoneTeachableLearnset,
        .eggMoveLearnset = sNoneEggMoveLearnset,
    },

    #include "species_info/gen_1_families.h"
    #include "species_info/gen_2_families.h"
    #include "species_info/gen_3_families.h"
    #include "species_info/gen_4_families.h"
    #include "species_info/gen_5_families.h"
    #include "species_info/gen_6_families.h"
    #include "species_info/gen_7_families.h"
    #include "species_info/gen_8_families.h"
    #include "species_info/gen_9_families.h"

    [SPECIES_GENEAU] =
    {
        .baseHP        = 50,
        .baseAttack    = 50,
        .baseDefense   = 55,
        .baseSpeed     = 40,
        .baseSpAttack  = 60,
        .baseSpDefense = 60,
        .types = MON_TYPES(TYPE_WATER),
        .catchRate = 45,
        .expYield = 60,
        .evYield_SpAttack = 1,
        .genderRatio = PERCENT_FEMALE(25),
        .eggCycles = 20,
        .friendship = 90,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_1, EGG_GROUP_MINERAL),
        .abilities = { ABILITY_HYDROTENSION, ABILITY_NONE, ABILITY_CLEAR_BODY },
        .bodyColor = BODY_COLOR_BLUE,
        .speciesName = _("Geneau"),
        .cryId = CRY_PHIONE,
        .natDexNum = NATIONAL_DEX_GENEAU,
        .categoryName = _("Molécule"),
        .height = 4,
        .weight = 1,
        .description = COMPOUND_STRING(
            "Les molécules de ce Pokémon sont très\n"
            "instables. Il peut ainsi prendre la\n"
            "forme qu'il veut."
        ),
        .pokemonScale = 530,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Geneau,
        .frontPicSize = MON_COORDS_SIZE(32, 40),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Geneau,
        .backPicSize = MON_COORDS_SIZE(32, 32),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Geneau,
        .shinyPalette = gMonShinyPalette_Geneau,
        .iconSprite = gMonIcon_Geneau,
        .iconPalIndex = 1,
        FOOTPRINT(Geneau)
        .evolutions = EVOLUTION({EVO_LEVEL, 16, SPECIES_FRONE}),
        .levelUpLearnset = sGeneauLevelUpLearnset,
        .teachableLearnset = sGeneauTeachableLearnset,
    },

    [SPECIES_FRONE] =
    {
        .baseHP        = 65,
        .baseAttack    = 52,
        .baseDefense   = 75,
        .baseSpeed     = 45,
        .baseSpAttack  = 75,
        .baseSpDefense = 80,
        .types = MON_TYPES(TYPE_WATER, TYPE_ICE),
        .catchRate = 45,
        .expYield = 142,
        .evYield_SpAttack = 1,
        .evYield_SpDefense = 1,
        .genderRatio = PERCENT_FEMALE(25),
        .eggCycles = 20,
        .friendship = 90,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_1, EGG_GROUP_MINERAL),
        .abilities = { ABILITY_HYDROTENSION, ABILITY_NONE, ABILITY_REFRIGERATE },
        .bodyColor = BODY_COLOR_BLUE,
        .speciesName = _("Frône"),
        .cryId = CRY_PHIONE,
        .natDexNum = NATIONAL_DEX_FRONE,
        .categoryName = _("Molécule"),
        .height = 2,
        .weight = 6,
        .description = COMPOUND_STRING(
            "En évoluant, ses molécules se sont\n"
            "stabilisées, mais son corps est devenu\n"
            "très froid."
        ),
        .pokemonScale = 530,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Frone,
        .frontPicSize = MON_COORDS_SIZE(24, 40),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Frone,
        .backPicSize = MON_COORDS_SIZE(24, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Frone,
        .shinyPalette = gMonShinyPalette_Frone,
        .iconSprite = gMonIcon_Frone,
        .iconPalIndex = 2,
        FOOTPRINT(Frone)
        .evolutions = EVOLUTION({EVO_LEVEL, 36, SPECIES_GENOCHE}),
        .levelUpLearnset = sFroneLevelUpLearnset,
        .teachableLearnset = sFroneTeachableLearnset,
    },

    [SPECIES_GENOCHE] =
    {
        .baseHP        = 75,
        .baseAttack    = 105,
        .baseDefense   = 110,
        .baseSpeed     = 20,
        .baseSpAttack  = 60,
        .baseSpDefense = 95,
        .types = MON_TYPES(TYPE_WATER, TYPE_ROCK),
        .catchRate = 45,
        .expYield = 233,
        .evYield_Attack = 1,
        .evYield_Defense = 2,
        .genderRatio = PERCENT_FEMALE(25),
        .eggCycles = 20,
        .friendship = 90,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_1, EGG_GROUP_MINERAL),
        .abilities = { ABILITY_HYDROTENSION, ABILITY_NONE, ABILITY_STURDY },
        .bodyColor = BODY_COLOR_BLUE,
        .speciesName = _("Genôche"),
        .cryId = CRY_PHIONE,
        .natDexNum = NATIONAL_DEX_GENOCHE,
        .categoryName = _("Molécule"),
        .height = 24,
        .weight = 898,
        .description = COMPOUND_STRING(
            "Devenu une vraie brute, ses molécules\n"
            "ne se brisent jamais. Sauf à sa mort."
        ),
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 310,
        .trainerOffset = 3,
        .frontPic = gMonFrontPic_Genoche,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Genoche,
        .backPicSize = MON_COORDS_SIZE(64, 48),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Genoche,
        .shinyPalette = gMonShinyPalette_Genoche,
        .iconSprite = gMonIcon_Genoche,
        .iconPalIndex = 3,
        FOOTPRINT(Genoche)
        .levelUpLearnset = sGenocheLevelUpLearnset,
        .teachableLearnset = sGenocheTeachableLearnset,
    },

    [SPECIES_ACETEAU] =
    {
        .baseHP        = 65,
        .baseAttack    = 45,
        .baseDefense   = 45,
        .baseSpeed     = 30,
        .baseSpAttack  = 55,
        .baseSpDefense = 75,
        .types = MON_TYPES(TYPE_GRASS),
        .catchRate = 45,
        .expYield = 60,
        .evYield_SpDefense = 1,
        .genderRatio = PERCENT_FEMALE(25),
        .eggCycles = 20,
        .friendship = 90,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_1, EGG_GROUP_GRASS),
        .abilities = { ABILITY_TRANKIHERB, ABILITY_NONE, ABILITY_WATER_ABSORB },
        .bodyColor = BODY_COLOR_GREEN,
        .speciesName = _("Acéteau"),
        .cryId = CRY_PHIONE,
        .natDexNum = NATIONAL_DEX_ACETEAU,
        .categoryName = _("Cellule"),
        .height = 1,
        .weight = 1,
        .description = COMPOUND_STRING(
            "Malgré son nom, il est de type Plante.\n"
            "Il n'est composé que d'une seule\n"
            "cellule !"
        ),
        .pokemonScale = 530,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Aceteau,
        .frontPicSize = MON_COORDS_SIZE(16, 32),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Aceteau,
        .backPicSize = MON_COORDS_SIZE(24, 40),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Aceteau,
        .shinyPalette = gMonShinyPalette_Aceteau,
        .iconSprite = gMonIcon_Aceteau,
        .iconPalIndex = 0,
        FOOTPRINT(Aceteau)
        .evolutions = EVOLUTION({EVO_LEVEL, 16, SPECIES_HENTACULE}),
        .levelUpLearnset = sAceteauLevelUpLearnset,
        .teachableLearnset = sAceteauTeachableLearnset,
    },

    [SPECIES_HENTACULE] =
    {
        .baseHP        = 65,
        .baseAttack    = 60,
        .baseDefense   = 60,
        .baseSpeed     = 50,
        .baseSpAttack  = 70,
        .baseSpDefense = 65,
        .types = MON_TYPES(TYPE_GRASS, TYPE_DARK),
        .catchRate = 45,
        .expYield = 142,
        .evYield_SpAttack = 1,
        .evYield_SpDefense = 1,
        .genderRatio = PERCENT_FEMALE(25),
        .eggCycles = 20,
        .friendship = 90,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_1, EGG_GROUP_GRASS),
        .abilities = { ABILITY_TRANKIHERB, ABILITY_NONE, ABILITY_DUO },
        .bodyColor = BODY_COLOR_GREEN,
        .speciesName = _("Hentacule"),
        .cryId = CRY_PHIONE,
        .natDexNum = NATIONAL_DEX_HENTACULE,
        .categoryName = _("Colonie"),
        .height = 18,
        .weight = 34,
        .description = COMPOUND_STRING(
            "Malgré son apparence, il s'agit d'un\n"
            "seul Pokémon avec un seul cerveau.\n"
            "Il est apprécié des Japonais."
        ),
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 290,
        .trainerOffset = 2,
        .frontPic = gMonFrontPic_Hentacule,
        .frontPicSize = MON_COORDS_SIZE(56, 64),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Hentacule,
        .backPicSize = MON_COORDS_SIZE(64, 48),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Hentacule,
        .shinyPalette = gMonShinyPalette_Hentacule,
        .iconSprite = gMonIcon_Hentacule,
        .iconPalIndex = 1,
        FOOTPRINT(Hentacule)
        .evolutions = EVOLUTION({EVO_LEVEL, 36, SPECIES_SIPHERBE}),
        .levelUpLearnset = sHentaculeLevelUpLearnset,
        .teachableLearnset = sHentaculeTeachableLearnset,
    },

    [SPECIES_SIPHERBE] =
    {
        .baseHP        = 80,
        .baseAttack    = 75,
        .baseDefense   = 70,
        .baseSpeed     = 75,
        .baseSpAttack  = 110,
        .baseSpDefense = 65,
        .types = MON_TYPES(TYPE_GRASS),
        .catchRate = 45,
        .expYield = 236,
        .evYield_SpAttack = 3,
        .genderRatio = PERCENT_FEMALE(25),
        .eggCycles = 20,
        .friendship = 90,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_1, EGG_GROUP_GRASS),
        .abilities = { ABILITY_TRANKIHERB, ABILITY_NONE, ABILITY_NATURE_TENEBRES },
        .bodyColor = BODY_COLOR_GREEN,
        .speciesName = _("Sipherbe"),
        .cryId = CRY_PHIONE,
        .natDexNum = NATIONAL_DEX_SIPHERBE,
        .categoryName = _("Organisme"),
        .height = 400,
        .weight = 44,
        .description = COMPOUND_STRING(
            "C'est un super-organisme : chaque\n"
            "fragment de sa queue est en fait un\n"
            "être vivant."
        ),
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 310,
        .trainerOffset = 3,
        .frontPic = gMonFrontPic_Sipherbe,
        .frontPicSize = MON_COORDS_SIZE(48, 64),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Sipherbe,
        .backPicSize = MON_COORDS_SIZE(64, 48),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Sipherbe,
        .shinyPalette = gMonShinyPalette_Sipherbe,
        .iconSprite = gMonIcon_Sipherbe,
        .iconPalIndex = 1,
        FOOTPRINT(Sipherbe)
        .levelUpLearnset = sSipherbeLevelUpLearnset,
        .teachableLearnset = sSipherbeTeachableLearnset,
    },

    [SPECIES_FECTRE] =
    {
        .baseHP        = 55,
        .baseAttack    = 5,
        .baseDefense   = 80,
        .baseSpeed     = 40,
        .baseSpAttack  = 70,
        .baseSpDefense = 65,
        .types = MON_TYPES(TYPE_FIRE),
        .catchRate = 45,
        .expYield = 60,
        .evYield_Defense = 1,
        .genderRatio = PERCENT_FEMALE(25),
        .eggCycles = 20,
        .friendship = 90,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_1, EGG_GROUP_AMORPHOUS),
        .abilities = { ABILITY_ROUSSIT, ABILITY_NONE, ABILITY_SPECTRE },
        .bodyColor = BODY_COLOR_RED,
        .speciesName = _("Fectre"),
        .cryId = CRY_PHIONE,
        .natDexNum = NATIONAL_DEX_FECTRE,
        .categoryName = _("Feu follet"),
        .height = 7,
        .weight = 1,
        .description = COMPOUND_STRING(
            "Les enfants qui se disent rebelles le\n"
            "choisissent souvent. Il reste pourtant\n"
            "difficile à dresser."
        ),
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Fectre,
        .frontPicSize = MON_COORDS_SIZE(56, 48),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Fectre,
        .backPicSize = MON_COORDS_SIZE(56, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Fectre,
        .shinyPalette = gMonShinyPalette_Fectre,
        .iconSprite = gMonIcon_Fectre,
        .iconPalIndex = 1,
        FOOTPRINT(Fectre)
        .evolutions = EVOLUTION({EVO_LEVEL, 16, SPECIES_FACHE}),
        .levelUpLearnset = sFectreLevelUpLearnset,
        .teachableLearnset = sFectreTeachableLearnset,
    },

    [SPECIES_FACHE] =
    {
        .baseHP        = 70,
        .baseAttack    = 25,
        .baseDefense   = 45,
        .baseSpeed     = 70,
        .baseSpAttack  = 95,
        .baseSpDefense = 35,
        .types = MON_TYPES(TYPE_FIRE, TYPE_GHOST),
        .catchRate = 45,
        .expYield = 142,
        .evYield_SpAttack = 2,
        .genderRatio = PERCENT_FEMALE(25),
        .eggCycles = 20,
        .friendship = 90,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_1, EGG_GROUP_AMORPHOUS),
        .abilities = { ABILITY_ROUSSIT, ABILITY_NONE, ABILITY_TRIO },
        .bodyColor = BODY_COLOR_PURPLE,
        .speciesName = _("Fache"),
        .cryId = CRY_PHIONE,
        .natDexNum = NATIONAL_DEX_FACHE,
        .categoryName = _("Tâche"),
        .height = 9,
        .weight = 1,
        .description = COMPOUND_STRING(
            "Il se fond dans l'obscurité et provoque\n"
            "des cauchemars aux Dresseurs qui l'ont\n"
            "capturé."
        ),
        .pokemonScale = 340,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Fache,
        .frontPicSize = MON_COORDS_SIZE(56, 48),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Fache,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Fache,
        .shinyPalette = gMonShinyPalette_Fache,
        .iconSprite = gMonIcon_Fache,
        .iconPalIndex = 5,
        FOOTPRINT(Fache)
        .evolutions = EVOLUTION({EVO_LEVEL, 36, SPECIES_FAUDRON}),
        .levelUpLearnset = sFacheLevelUpLearnset,
        .teachableLearnset = sFacheTeachableLearnset,
    },

    [SPECIES_FAUDRON] =
    {
        .baseHP        = 70,
        .baseAttack    = 10,
        .baseDefense   = 45,
        .baseSpeed     = 90,
        .baseSpAttack  = 160,
        .baseSpDefense = 90,
        .types = MON_TYPES(TYPE_FIRE, TYPE_GHOST),
        .catchRate = 45,
        .expYield = 236,
        .evYield_SpAttack = 3,
        .genderRatio = PERCENT_FEMALE(25),
        .eggCycles = 20,
        .friendship = 90,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_1, EGG_GROUP_AMORPHOUS),
        .abilities = { ABILITY_ROUSSIT, ABILITY_NONE, ABILITY_ABSORB_AME },
        .bodyColor = BODY_COLOR_PURPLE,
        .speciesName = _("Faudron"),
        .cryId = CRY_PHIONE,
        .natDexNum = NATIONAL_DEX_FAUDRON,
        .categoryName = _("Vide"),
        .height = 14,
        .weight = 204,
        .description = COMPOUND_STRING(
            "Mieux vaut ne pas tomber à\n"
            "l'intérieur : on n'en ressort jamais..."
        ),
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 290,
        .trainerOffset = 2,
        .frontPic = gMonFrontPic_Faudron,
        .frontPicSize = MON_COORDS_SIZE(40, 64),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Faudron,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Faudron,
        .shinyPalette = gMonShinyPalette_Faudron,
        .iconSprite = gMonIcon_Faudron,
        .iconPalIndex = 1,
        FOOTPRINT(Faudron)
        .levelUpLearnset = sFaudronLevelUpLearnset,
        .teachableLearnset = sFaudronTeachableLearnset,
    },

    [SPECIES_GARMISSILE] =
    {
        .baseHP        = 70,
        .baseAttack    = 90,
        .baseDefense   = 50,
        .baseSpeed     = 90,
        .baseSpAttack  = 80,
        .baseSpDefense = 50,
        .types = MON_TYPES(TYPE_WATER),
        .catchRate = 255,
        .expYield = 150,
        .evYield_Attack = 1,
        .evYield_SpAttack = 1,
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 5,
        .friendship = 35,
        .growthRate = GROWTH_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_1, EGG_GROUP_MINERAL),
        .abilities = { ABILITY_SNIPER, ABILITY_NONE, ABILITY_DRIZZLE },
        .bodyColor = BODY_COLOR_BLUE,
        .speciesName = _("Garmissile"),
        .cryId = CRY_WINGULL,
        .natDexNum = NATIONAL_DEX_GARMISSILE,
        .categoryName = _("Missile"),
        .height = 2,
        .weight = 4,
        .description = COMPOUND_STRING(
            "Très teigneux, il attaque tout ce qu'il\n"
            "voit. Mais si sa cible riposte, il prend\n"
            "aussitôt la fuite."
        ),
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Garmissile,
        .frontPicSize = MON_COORDS_SIZE(56, 64),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .enemyMonElevation = 8,
        .backPic = gMonBackPic_Garmissile,
        .backPicSize = MON_COORDS_SIZE(40, 48),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Garmissile,
        .shinyPalette = gMonShinyPalette_Garmissile,
        .iconSprite = gMonIcon_Garmissile,
        .iconPalIndex = 3,
        FOOTPRINT(Garmissile)
        .levelUpLearnset = sGarmissileLevelUpLearnset,
        .teachableLearnset = sGarmissileTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 30, SPECIES_POIRME}),
        .formSpeciesIdTable = sGarmissileFormSpeciesIdTable,
    },

    [SPECIES_GARMISSILE_ROUGE] =
    {
        .baseHP        = 70,
        .baseAttack    = 90,
        .baseDefense   = 50,
        .baseSpeed     = 90,
        .baseSpAttack  = 80,
        .baseSpDefense = 50,
        .types = MON_TYPES(TYPE_WATER),
        .catchRate = 255,
        .expYield = 150,
        .evYield_Attack = 1,
        .evYield_SpAttack = 1,
        .genderRatio = PERCENT_FEMALE(12.5),
        .eggCycles = 5,
        .friendship = 35,
        .growthRate = GROWTH_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_1, EGG_GROUP_MINERAL),
        .abilities = { ABILITY_INFILTRATOR, ABILITY_NONE, ABILITY_SPEED_BOOST },
        .bodyColor = BODY_COLOR_RED,
        .speciesName = _("Garmissile"),
        .cryId = CRY_WINGULL,
        .natDexNum = NATIONAL_DEX_GARMISSILE,
        .categoryName = _("Missile"),
        .height = 2,
        .weight = 4,
        .description = COMPOUND_STRING(
            "Très teigneux, il attaque tout ce qu'il\n"
            "voit. Mais si sa cible riposte, il prend\n"
            "aussitôt la fuite."
        ),
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_GarmissileRouge,
        .frontPicSize = MON_COORDS_SIZE(56, 64),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .enemyMonElevation = 8,
        .backPic = gMonBackPic_GarmissileRouge,
        .backPicSize = MON_COORDS_SIZE(40, 48),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_GarmissileRouge,
        .shinyPalette = gMonShinyPalette_GarmissileRouge,
        .iconSprite = gMonIcon_GarmissileRouge,
        .iconPalIndex = 1,
        FOOTPRINT(GarmissileRouge)
        .levelUpLearnset = sGarmissileLevelUpLearnset,
        .teachableLearnset = sGarmissileTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 30, SPECIES_POIRME_MINE}),
        .formSpeciesIdTable = sGarmissileFormSpeciesIdTable,
    },

    [SPECIES_POIRME] =
    {
        .baseHP        = 80,
        .baseAttack    = 110,
        .baseDefense   = 80,
        .baseSpeed     = 100,
        .baseSpAttack  = 100,
        .baseSpDefense = 80,
        .types = MON_TYPES(TYPE_WATER, TYPE_FIGHTING),
        .catchRate = 125,
        .expYield = 200,
        .evYield_Attack = 1,
        .evYield_Defense = 1,
        .genderRatio = PERCENT_FEMALE(25),
        .eggCycles = 10,
        .friendship = 0,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_1, EGG_GROUP_WATER_2),
        .abilities = { ABILITY_LONG_REACH, ABILITY_NONE, ABILITY_DRIZZLE },
        .bodyColor = BODY_COLOR_BLUE,
        .speciesName = _("Poirme"),
        .cryId = CRY_PELIPPER,
        .natDexNum = NATIONAL_DEX_POIRME,
        .categoryName = _("Arme"),
        .height = 12,
        .weight = 254,
        .description = COMPOUND_STRING(
            "Il prend une forme offensive ou\n"
            "défensive. Dans les deux cas, il obéit\n"
            "très difficilement à son Dresseur."
        ),
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Poirme,
        .frontPicSize = MON_COORDS_SIZE(48, 48),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Poirme,
        .backPicSize = MON_COORDS_SIZE(56, 56),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Poirme,
        .shinyPalette = gMonShinyPalette_Poirme,
        .iconSprite = gMonIcon_Poirme,
        .iconPalIndex = 2,
        FOOTPRINT(Poirme)
        .levelUpLearnset = sPoirmeLevelUpLearnset,
        .teachableLearnset = sPoirmeTeachableLearnset,
        .formSpeciesIdTable = sPoirmeFormSpeciesIdTable,
    },

    [SPECIES_POIRME_MINE] =
    {
        .baseHP        = 80,
        .baseAttack    = 80,
        .baseDefense   = 110,
        .baseSpeed     = 100,
        .baseSpAttack  = 80,
        .baseSpDefense = 100,
        .types = MON_TYPES(TYPE_WATER, TYPE_STEEL),
        .catchRate = 125,
        .expYield = 200,
        .evYield_Attack = 1,
        .evYield_Defense = 1,
        .genderRatio = PERCENT_FEMALE(25),
        .eggCycles = 10,
        .friendship = 0,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_1, EGG_GROUP_WATER_2),
        .abilities = { ABILITY_INSTABLE, ABILITY_NONE, ABILITY_MAGNET_PULL },
        .bodyColor = BODY_COLOR_BLACK,
        .speciesName = _("Poirme"),
        .cryId = CRY_PELIPPER,
        .natDexNum = NATIONAL_DEX_POIRME,
        .categoryName = _("Arme"),
        .height = 12,
        .weight = 254,
        .description = COMPOUND_STRING(
            "Il prend une forme offensive ou\n"
            "défensive. Dans les deux cas, il obéit\n"
            "très difficilement à son Dresseur."
        ),
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_PoirmeMine,
        .frontPicSize = MON_COORDS_SIZE(32, 24),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_PoirmeMine,
        .backPicSize = MON_COORDS_SIZE(32, 24),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_PoirmeMine,
        .shinyPalette = gMonShinyPalette_PoirmeMine,
        .iconSprite = gMonIcon_PoirmeMine,
        .iconPalIndex = 3,
        FOOTPRINT(PoirmeMine)
        .levelUpLearnset = sPoirmeMineLevelUpLearnset,
        .teachableLearnset = sPoirmeTeachableLearnset,
        .formSpeciesIdTable = sPoirmeFormSpeciesIdTable,
    },

    [SPECIES_SOURIVERTE] =
    {
        .baseHP        = 55,
        .baseAttack    = 81,
        .baseDefense   = 60,
        .baseSpeed     = 97,
        .baseSpAttack  = 50,
        .baseSpDefense = 70,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_GRASS),
        .catchRate = 255,
        .expYield = 57,
        .evYield_Attack = 1,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 5,
        .friendship = 100,
        .growthRate = GROWTH_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_FIELD),
        .abilities = { ABILITY_RUN_AWAY, ABILITY_PICKUP, ABILITY_DROUGHT },
        .bodyColor = BODY_COLOR_GREEN,
        .speciesName = _("Souriverte"),
        .cryId = CRY_RATTATA,
        .natDexNum = NATIONAL_DEX_SOURIVERTE,
        .categoryName = _("Rattatouille"),
        .height = 4,
        .weight = 23,
        .description = COMPOUND_STRING(
            "Il mord tout ce qui passe à sa portée.\n"
            "La couleur de ses yeux change d'un\n"
            "individu à l'autre."
        ),
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Souriverte,
        .frontPicSize = MON_COORDS_SIZE(24, 40),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Souriverte,
        .backPicSize = MON_COORDS_SIZE(16, 24),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Souriverte,
        .shinyPalette = gMonShinyPalette_Souriverte,
        .iconSprite = gMonIcon_Souriverte,
        .iconPalIndex = 4,
        FOOTPRINT(Souriverte)
        .levelUpLearnset = sSouriverteLevelUpLearnset,
        .teachableLearnset = sSouriverteTeachableLearnset,
        .eggMoveLearnset = sSouriverteEggMoveLearnset,
        .evolutions = EVOLUTION({EVO_ITEM, ITEM_FIRE_STONE, SPECIES_ESCARCHAUD},
                                {EVO_LEVEL, 30, SPECIES_SOURIFIER}),
        .formSpeciesIdTable = sSouriverteFormSpeciesIdTable,
    },

    [SPECIES_SOURIVERTE_2] =
    {
        .baseHP        = 55,
        .baseAttack    = 81,
        .baseDefense   = 60,
        .baseSpeed     = 97,
        .baseSpAttack  = 50,
        .baseSpDefense = 70,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_GRASS),
        .catchRate = 255,
        .expYield = 57,
        .evYield_Attack = 1,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 5,
        .friendship = 100,
        .growthRate = GROWTH_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_FIELD),
        .abilities = { ABILITY_RUN_AWAY, ABILITY_PICKUP, ABILITY_DROUGHT },
        .bodyColor = BODY_COLOR_GREEN,
        .speciesName = _("Souriverte"),
        .cryId = CRY_RATTATA,
        .natDexNum = NATIONAL_DEX_SOURIVERTE,
        .categoryName = _("Rattatouille"),
        .height = 4,
        .weight = 23,
        .description = COMPOUND_STRING(
            "Il mord tout ce qui passe à sa portée.\n"
            "La couleur de ses yeux change d'un\n"
            "individu à l'autre."
        ),
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Souriverte2,
        .frontPicSize = MON_COORDS_SIZE(24, 40),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Souriverte2,
        .backPicSize = MON_COORDS_SIZE(16, 24),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Souriverte2,
        .shinyPalette = gMonShinyPalette_Souriverte2,
        .iconSprite = gMonIcon_Souriverte2,
        .iconPalIndex = 4,
        FOOTPRINT(Souriverte2)
        .levelUpLearnset = sSouriverteLevelUpLearnset,
        .teachableLearnset = sSouriverteTeachableLearnset,
        .eggMoveLearnset = sSouriverteEggMoveLearnset,
        .evolutions = EVOLUTION({EVO_ITEM, ITEM_FIRE_STONE, SPECIES_ESCARCHAUD},
                                {EVO_LEVEL, 30, SPECIES_SOURIFIER_2}),
        .formSpeciesIdTable = sSouriverteFormSpeciesIdTable,
    },

    [SPECIES_SOURIVERTE_3] =
    {
        .baseHP        = 55,
        .baseAttack    = 81,
        .baseDefense   = 60,
        .baseSpeed     = 97,
        .baseSpAttack  = 50,
        .baseSpDefense = 70,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_GRASS),
        .catchRate = 255,
        .expYield = 57,
        .evYield_Attack = 1,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 5,
        .friendship = 100,
        .growthRate = GROWTH_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_FIELD),
        .abilities = { ABILITY_RUN_AWAY, ABILITY_PICKUP, ABILITY_DROUGHT },
        .bodyColor = BODY_COLOR_GREEN,
        .speciesName = _("Souriverte"),
        .cryId = CRY_RATTATA,
        .natDexNum = NATIONAL_DEX_SOURIVERTE,
        .categoryName = _("Rattatouille"),
        .height = 4,
        .weight = 23,
        .description = COMPOUND_STRING(
            "Il mord tout ce qui passe à sa portée.\n"
            "La couleur de ses yeux change d'un\n"
            "individu à l'autre."
        ),
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Souriverte3,
        .frontPicSize = MON_COORDS_SIZE(24, 40),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Souriverte3,
        .backPicSize = MON_COORDS_SIZE(16, 24),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Souriverte3,
        .shinyPalette = gMonShinyPalette_Souriverte3,
        .iconSprite = gMonIcon_Souriverte3,
        .iconPalIndex = 4,
        FOOTPRINT(Souriverte3)
        .levelUpLearnset = sSouriverteLevelUpLearnset,
        .teachableLearnset = sSouriverteTeachableLearnset,
        .eggMoveLearnset = sSouriverteEggMoveLearnset,
        .evolutions = EVOLUTION({EVO_ITEM, ITEM_FIRE_STONE, SPECIES_ESCARCHAUD},
                                {EVO_LEVEL, 30, SPECIES_SOURIFIER_3}),
        .formSpeciesIdTable = sSouriverteFormSpeciesIdTable,
    },

    [SPECIES_SOURIVERTE_4] =
    {
        .baseHP        = 55,
        .baseAttack    = 81,
        .baseDefense   = 60,
        .baseSpeed     = 97,
        .baseSpAttack  = 50,
        .baseSpDefense = 70,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_GRASS),
        .catchRate = 255,
        .expYield = 57,
        .evYield_Attack = 1,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 5,
        .friendship = 100,
        .growthRate = GROWTH_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_FIELD),
        .abilities = { ABILITY_RUN_AWAY, ABILITY_PICKUP, ABILITY_DROUGHT },
        .bodyColor = BODY_COLOR_GREEN,
        .speciesName = _("Souriverte"),
        .cryId = CRY_RATTATA,
        .natDexNum = NATIONAL_DEX_SOURIVERTE,
        .categoryName = _("Rattatouille"),
        .height = 4,
        .weight = 23,
        .description = COMPOUND_STRING(
            "Il mord tout ce qui passe à sa portée.\n"
            "La couleur de ses yeux change d'un\n"
            "individu à l'autre."
        ),
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Souriverte4,
        .frontPicSize = MON_COORDS_SIZE(24, 40),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Souriverte4,
        .backPicSize = MON_COORDS_SIZE(16, 24),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Souriverte4,
        .shinyPalette = gMonShinyPalette_Souriverte4,
        .iconSprite = gMonIcon_Souriverte4,
        .iconPalIndex = 4,
        FOOTPRINT(Souriverte4)
        .levelUpLearnset = sSouriverteLevelUpLearnset,
        .teachableLearnset = sSouriverteTeachableLearnset,
        .eggMoveLearnset = sSouriverteEggMoveLearnset,
        .evolutions = EVOLUTION({EVO_ITEM, ITEM_FIRE_STONE, SPECIES_ESCARCHAUD},
                                {EVO_LEVEL, 30, SPECIES_SOURIFIER_4}),
        .formSpeciesIdTable = sSouriverteFormSpeciesIdTable,
    },

    [SPECIES_SOURIVERTE_5] =
    {
        .baseHP        = 55,
        .baseAttack    = 81,
        .baseDefense   = 60,
        .baseSpeed     = 97,
        .baseSpAttack  = 50,
        .baseSpDefense = 70,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_GRASS),
        .catchRate = 255,
        .expYield = 57,
        .evYield_Attack = 1,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 5,
        .friendship = 100,
        .growthRate = GROWTH_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_FIELD),
        .abilities = { ABILITY_RUN_AWAY, ABILITY_PICKUP, ABILITY_DROUGHT },
        .bodyColor = BODY_COLOR_GREEN,
        .speciesName = _("Souriverte"),
        .cryId = CRY_RATTATA,
        .natDexNum = NATIONAL_DEX_SOURIVERTE,
        .categoryName = _("Rattatouille"),
        .height = 4,
        .weight = 23,
        .description = COMPOUND_STRING(
            "Il mord tout ce qui passe à sa portée.\n"
            "La couleur de ses yeux change d'un\n"
            "individu à l'autre."
        ),
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Souriverte5,
        .frontPicSize = MON_COORDS_SIZE(24, 40),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Souriverte5,
        .backPicSize = MON_COORDS_SIZE(16, 24),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Souriverte5,
        .shinyPalette = gMonShinyPalette_Souriverte5,
        .iconSprite = gMonIcon_Souriverte5,
        .iconPalIndex = 4,
        FOOTPRINT(Souriverte5)
        .levelUpLearnset = sSouriverteLevelUpLearnset,
        .teachableLearnset = sSouriverteTeachableLearnset,
        .eggMoveLearnset = sSouriverteEggMoveLearnset,
        .evolutions = EVOLUTION({EVO_ITEM, ITEM_FIRE_STONE, SPECIES_ESCARCHAUD},
                                {EVO_LEVEL, 30, SPECIES_SOURIFIER_5}),
        .formSpeciesIdTable = sSouriverteFormSpeciesIdTable,
    },

    [SPECIES_ESCARCHAUD] =
    {
        .baseHP        = 85,
        .baseAttack    = 80,
        .baseDefense   = 120,
        .baseSpeed     = 20,
        .baseSpAttack  = 80,
        .baseSpDefense = 120,
        .types = MON_TYPES(TYPE_WATER, TYPE_FIRE),
        .catchRate = 127,
        .expYield = 116,
        .evYield_Defense = 2,
        .evYield_SpDefense = 1,
        .genderRatio = PERCENT_FEMALE(25),
        .eggCycles = 80,
        .friendship = 0,
        .growthRate = GROWTH_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_WATER_3, EGG_GROUP_AMORPHOUS),
        .abilities = { ABILITY_LIMBER, ABILITY_RAIN_DISH, ABILITY_DROUGHT },
        .bodyColor = BODY_COLOR_RED,
        .speciesName = _("Escarchaud"),
        .cryId = CRY_MAGCARGO,
        .natDexNum = NATIONAL_DEX_ESCARCHAUD,
        .categoryName = _("Touchaud"),
        .height = 15,
        .weight = 153,
        .description = COMPOUND_STRING(
            "Il fait fondre tout ce qui l'entoure.\n"
            "Il est aussi à l'aise sur la terre\n"
            "ferme que dans l'eau."
        ),
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Escarchaud,
        .frontPicSize = MON_COORDS_SIZE(64, 32),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Escarchaud,
        .backPicSize = MON_COORDS_SIZE(64, 24),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Escarchaud,
        .shinyPalette = gMonShinyPalette_Escarchaud,
        .iconSprite = gMonIcon_Escarchaud,
        .iconPalIndex = 5,
        FOOTPRINT(Escarchaud)
        .levelUpLearnset = sEscarchaudLevelUpLearnset,
        .teachableLearnset = sEscarchaudTeachableLearnset,
    },

    [SPECIES_SOURIFIER] =
    {
        .baseHP        = 50,
        .baseAttack    = 110,
        .baseDefense   = 55,
        .baseSpeed     = 130,
        .baseSpAttack  = 110,
        .baseSpDefense = 50,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_FAIRY),
        .catchRate = 127,
        .expYield = 116,
        .evYield_Attack = 2,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 80,
        .friendship = 140,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_FIELD),
        .abilities = { ABILITY_GRASS_PELT, ABILITY_INFILTRATOR, ABILITY_GRASSY_SURGE },
        .bodyColor = BODY_COLOR_GREEN,
        .speciesName = _("Sourifier"),
        .cryId = CRY_RATICATE,
        .natDexNum = NATIONAL_DEX_SOURIFIER,
        .categoryName = _("Rattatouille"),
        .height = 6,
        .weight = 33,
        .description = COMPOUND_STRING(
            "Une Souriverte génétiquement\n"
            "modifiée. Elle attire les autres\n"
            "Pokémon."
        ),
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Sourifier,
        .frontPicSize = MON_COORDS_SIZE(24, 24),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Sourifier,
        .backPicSize = MON_COORDS_SIZE(16, 16),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Sourifier,
        .shinyPalette = gMonShinyPalette_Sourifier,
        .iconSprite = gMonIcon_Sourifier,
        .iconPalIndex = 4,
        FOOTPRINT(Sourifier)
        .levelUpLearnset = sSourifierLevelUpLearnset,
        .teachableLearnset = sSourifierTeachableLearnset,
        .formSpeciesIdTable = sSourifierFormSpeciesIdTable,
    },

    [SPECIES_SOURIFIER_2] =
    {
        .baseHP        = 50,
        .baseAttack    = 110,
        .baseDefense   = 55,
        .baseSpeed     = 130,
        .baseSpAttack  = 110,
        .baseSpDefense = 50,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_FAIRY),
        .catchRate = 127,
        .expYield = 116,
        .evYield_Attack = 2,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 80,
        .friendship = 140,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_FIELD),
        .abilities = { ABILITY_GRASS_PELT, ABILITY_INFILTRATOR, ABILITY_GRASSY_SURGE },
        .bodyColor = BODY_COLOR_GREEN,
        .speciesName = _("Sourifier"),
        .cryId = CRY_RATICATE,
        .natDexNum = NATIONAL_DEX_SOURIFIER,
        .categoryName = _("Rattatouille"),
        .height = 6,
        .weight = 33,
        .description = COMPOUND_STRING(
            "Une Souriverte génétiquement\n"
            "modifiée. Elle attire les autres\n"
            "Pokémon."
        ),
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Sourifier2,
        .frontPicSize = MON_COORDS_SIZE(24, 24),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Sourifier2,
        .backPicSize = MON_COORDS_SIZE(16, 16),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Sourifier2,
        .shinyPalette = gMonShinyPalette_Sourifier2,
        .iconSprite = gMonIcon_Sourifier2,
        .iconPalIndex = 4,
        FOOTPRINT(Sourifier2)
        .levelUpLearnset = sSourifierLevelUpLearnset,
        .teachableLearnset = sSourifierTeachableLearnset,
        .formSpeciesIdTable = sSourifierFormSpeciesIdTable,
    },

    [SPECIES_SOURIFIER_3] =
    {
        .baseHP        = 50,
        .baseAttack    = 110,
        .baseDefense   = 55,
        .baseSpeed     = 130,
        .baseSpAttack  = 110,
        .baseSpDefense = 50,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_FAIRY),
        .catchRate = 127,
        .expYield = 116,
        .evYield_Attack = 2,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 80,
        .friendship = 140,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_FIELD),
        .abilities = { ABILITY_GRASS_PELT, ABILITY_INFILTRATOR, ABILITY_GRASSY_SURGE },
        .bodyColor = BODY_COLOR_GREEN,
        .speciesName = _("Sourifier"),
        .cryId = CRY_RATICATE,
        .natDexNum = NATIONAL_DEX_SOURIFIER,
        .categoryName = _("Rattatouille"),
        .height = 6,
        .weight = 33,
        .description = COMPOUND_STRING(
            "Une Souriverte génétiquement\n"
            "modifiée. Elle attire les autres\n"
            "Pokémon."
        ),
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Sourifier3,
        .frontPicSize = MON_COORDS_SIZE(24, 24),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Sourifier3,
        .backPicSize = MON_COORDS_SIZE(16, 16),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Sourifier3,
        .shinyPalette = gMonShinyPalette_Sourifier3,
        .iconSprite = gMonIcon_Sourifier3,
        .iconPalIndex = 4,
        FOOTPRINT(Sourifier3)
        .levelUpLearnset = sSourifierLevelUpLearnset,
        .teachableLearnset = sSourifierTeachableLearnset,
        .formSpeciesIdTable = sSourifierFormSpeciesIdTable,
    },

    [SPECIES_SOURIFIER_4] =
    {
        .baseHP        = 50,
        .baseAttack    = 110,
        .baseDefense   = 55,
        .baseSpeed     = 130,
        .baseSpAttack  = 110,
        .baseSpDefense = 50,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_FAIRY),
        .catchRate = 127,
        .expYield = 116,
        .evYield_Attack = 2,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 80,
        .friendship = 140,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_FIELD),
        .abilities = { ABILITY_GRASS_PELT, ABILITY_INFILTRATOR, ABILITY_GRASSY_SURGE },
        .bodyColor = BODY_COLOR_GREEN,
        .speciesName = _("Sourifier"),
        .cryId = CRY_RATICATE,
        .natDexNum = NATIONAL_DEX_SOURIFIER,
        .categoryName = _("Rattatouille"),
        .height = 6,
        .weight = 33,
        .description = COMPOUND_STRING(
            "Une Souriverte génétiquement\n"
            "modifiée. Elle attire les autres\n"
            "Pokémon."
        ),
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Sourifier4,
        .frontPicSize = MON_COORDS_SIZE(24, 24),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Sourifier4,
        .backPicSize = MON_COORDS_SIZE(16, 16),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Sourifier4,
        .shinyPalette = gMonShinyPalette_Sourifier4,
        .iconSprite = gMonIcon_Sourifier4,
        .iconPalIndex = 4,
        FOOTPRINT(Sourifier4)
        .levelUpLearnset = sSourifierLevelUpLearnset,
        .teachableLearnset = sSourifierTeachableLearnset,
        .formSpeciesIdTable = sSourifierFormSpeciesIdTable,
    },

    [SPECIES_SOURIFIER_5] =
    {
        .baseHP        = 50,
        .baseAttack    = 110,
        .baseDefense   = 55,
        .baseSpeed     = 130,
        .baseSpAttack  = 110,
        .baseSpDefense = 50,
        .types = MON_TYPES(TYPE_NORMAL, TYPE_FAIRY),
        .catchRate = 127,
        .expYield = 116,
        .evYield_Attack = 2,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 80,
        .friendship = 140,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_MONSTER, EGG_GROUP_FIELD),
        .abilities = { ABILITY_GRASS_PELT, ABILITY_INFILTRATOR, ABILITY_GRASSY_SURGE },
        .bodyColor = BODY_COLOR_GREEN,
        .speciesName = _("Sourifier"),
        .cryId = CRY_RATICATE,
        .natDexNum = NATIONAL_DEX_SOURIFIER,
        .categoryName = _("Rattatouille"),
        .height = 6,
        .weight = 33,
        .description = COMPOUND_STRING(
            "Une Souriverte génétiquement\n"
            "modifiée. Elle attire les autres\n"
            "Pokémon."
        ),
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_Sourifier5,
        .frontPicSize = MON_COORDS_SIZE(24, 24),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_Sourifier5,
        .backPicSize = MON_COORDS_SIZE(16, 16),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Sourifier5,
        .shinyPalette = gMonShinyPalette_Sourifier5,
        .iconSprite = gMonIcon_Sourifier5,
        .iconPalIndex = 4,
        FOOTPRINT(Sourifier5)
        .levelUpLearnset = sSourifierLevelUpLearnset,
        .teachableLearnset = sSourifierTeachableLearnset,
        .formSpeciesIdTable = sSourifierFormSpeciesIdTable,
    },

    [SPECIES_SANSCORPS] =
    {
        .baseHP        = 75,
        .baseAttack    = 100,
        .baseDefense   = 100,
        .baseSpeed     = 69,
        .baseSpAttack  = 110,
        .baseSpDefense = 120,
        .types = MON_TYPES(TYPE_GHOST, TYPE_NORMAL),
        .catchRate = 25,
        .expYield = 285,
        .evYield_Attack = 1,
        .evYield_SpAttack = 2,
        .genderRatio = PERCENT_FEMALE(75),
        .eggCycles = 80,
        .friendship = 70,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),
        .abilities = { ABILITY_AFTERMATH, ABILITY_DARK_AURA, ABILITY_IL_TE_FIXE },
        .bodyColor = BODY_COLOR_BLACK,
        .speciesName = _("Sanscorps"),
        .cryId = CRY_SPIRITOMB,
        .natDexNum = NATIONAL_DEX_SANSCORPS,
        .categoryName = _("Pikoeil"),
        .height = 27,
        .weight = 17,
        .description = COMPOUND_STRING(
            "Il arrache les yeux de ses victimes\n"
            "et prend leur place. Elles n'en gardent\n"
            "aucun souvenir."
        ),
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 424,
        .trainerOffset = 5,
        .frontPic = gMonFrontPic_Sanscorps,
        .frontPicSize = MON_COORDS_SIZE(64, 48),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .enemyMonElevation = 6,
        .backPic = gMonBackPic_Sanscorps,
        .backPicSize = MON_COORDS_SIZE(64, 48),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_Sanscorps,
        .shinyPalette = gMonShinyPalette_Sanscorps,
        .iconSprite = gMonIcon_Sanscorps,
        .iconPalIndex = 2,
        FOOTPRINT(Sanscorps)
        .isSubLegendary = TRUE,
        .isFrontierBanned = TRUE,
        .perfectIVCount = LEGENDARY_PERFECT_IV_COUNT,
        .levelUpLearnset = sSanscorpsLevelUpLearnset,
        .teachableLearnset = sSanscorpsTeachableLearnset,
        .formSpeciesIdTable = sSanscorpsFormSpeciesIdTable,
        .formChangeTable = sSanscorpsFormChangeTable,
    },

    [SPECIES_SANSCORPS_MEGA] =
    {
        .baseHP        = 75,
        .baseAttack    = 140,
        .baseDefense   = 100,
        .baseSpeed     = 109,
        .baseSpAttack  = 150,
        .baseSpDefense = 100,
        .types = MON_TYPES(TYPE_GHOST, TYPE_DARK),
        .catchRate = 25,
        .expYield = 285,
        .evYield_Attack = 1,
        .evYield_SpAttack = 2,
        .genderRatio = PERCENT_FEMALE(75),
        .eggCycles = 80,
        .friendship = 70,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),
        .abilities = { ABILITY_VIDE, ABILITY_VIDE, ABILITY_VIDE },
        .bodyColor = BODY_COLOR_BLACK,
        .speciesName = _("Sanscorps"),
        .cryId = CRY_SPIRITOMB,
        .natDexNum = NATIONAL_DEX_SANSCORPS,
        .categoryName = _("Pikoeil"),
        .height = 27,
        .weight = 17,
        .description = COMPOUND_STRING(
            "Il arrache les yeux de ses victimes\n"
            "et prend leur place. Elles n'en gardent\n"
            "aucun souvenir."
        ),
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 424,
        .trainerOffset = 5,
        .frontPic = gMonFrontPic_SanscorpsMega,
        .frontPicSize = MON_COORDS_SIZE(56, 64),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .enemyMonElevation = 6,
        .backPic = gMonBackPic_SanscorpsMega,
        .backPicSize = MON_COORDS_SIZE(32, 32),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_SanscorpsMega,
        .shinyPalette = gMonShinyPalette_SanscorpsMega,
        .iconSprite = gMonIcon_SanscorpsMega,
        .iconPalIndex = 4,
        FOOTPRINT(Sanscorps)
        .isSubLegendary = TRUE,
        .isMegaEvolution = TRUE,
        .isFrontierBanned = TRUE,
        .perfectIVCount = LEGENDARY_PERFECT_IV_COUNT,
        .levelUpLearnset = sSanscorpsLevelUpLearnset,
        .teachableLearnset = sSanscorpsTeachableLearnset,
        .formSpeciesIdTable = sSanscorpsFormSpeciesIdTable,
        .formChangeTable = sSanscorpsFormChangeTable,
    },

    [SPECIES_SANSCORPS_GMAX] =
    {
        .baseHP        = 75,
        .baseAttack    = 100,
        .baseDefense   = 100,
        .baseSpeed     = 69,
        .baseSpAttack  = 110,
        .baseSpDefense = 120,
        .types = MON_TYPES(TYPE_GHOST, TYPE_NORMAL),
        .catchRate = 25,
        .expYield = 285,
        .evYield_Attack = 1,
        .evYield_SpAttack = 2,
        .genderRatio = PERCENT_FEMALE(75),
        .eggCycles = 80,
        .friendship = 70,
        .growthRate = GROWTH_MEDIUM_SLOW,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),
        .abilities = { ABILITY_AFTERMATH, ABILITY_DARK_AURA, ABILITY_IL_TE_FIXE },
        .bodyColor = BODY_COLOR_BLACK,
        .speciesName = _("Sanscorps"),
        .cryId = CRY_SPIRITOMB,
        .natDexNum = NATIONAL_DEX_SANSCORPS,
        .categoryName = _("Pikoeil"),
        .height = 240,
        .weight = 17,
        .description = COMPOUND_STRING(
            "Il arrache les yeux de ses victimes\n"
            "et prend leur place. Elles n'en gardent\n"
            "aucun souvenir."
        ),
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 424,
        .trainerOffset = 5,
        .frontPic = gMonFrontPic_SanscorpsGmax,
        .frontPicSize = MON_COORDS_SIZE(64, 48),
        .frontPicYOffset = 0,
        .frontAnimFrames = ANIM_FRAMES(
            ANIMCMD_FRAME(0, 1),
        ),
        .frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .enemyMonElevation = 6,
        .backPic = gMonBackPic_SanscorpsGmax,
        .backPicSize = MON_COORDS_SIZE(64, 48),
        .backPicYOffset = 0,
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_SanscorpsGmax,
        .shinyPalette = gMonShinyPalette_SanscorpsGmax,
        .iconSprite = gMonIcon_SanscorpsGmax,
        .iconPalIndex = 4,
        FOOTPRINT(Sanscorps)
        .isSubLegendary = TRUE,
        .isGigantamax = TRUE,
        .isFrontierBanned = TRUE,
        .perfectIVCount = LEGENDARY_PERFECT_IV_COUNT,
        .levelUpLearnset = sSanscorpsLevelUpLearnset,
        .teachableLearnset = sSanscorpsTeachableLearnset,
        .formSpeciesIdTable = sSanscorpsFormSpeciesIdTable,
        .formChangeTable = sSanscorpsFormChangeTable,
    },

    [SPECIES_EGG] =
    {
        .frontPic = gMonFrontPic_Egg,
        .frontPicSize = MON_COORDS_SIZE(24, 24),
        .frontPicYOffset = 20,
        .backPic = gMonFrontPic_Egg,
        .backPicSize = MON_COORDS_SIZE(24, 24),
        .backPicYOffset = 20,
        .palette = gMonPalette_Egg,
        .shinyPalette = gMonPalette_Egg,
        .iconSprite = gMonIcon_Egg,
        .iconPalIndex = 1,
    },

    /* You may add any custom species below this point based on the following structure: */

    /*
    [SPECIES_NONE] =
    {
        .baseHP        = 1,
        .baseAttack    = 1,
        .baseDefense   = 1,
        .baseSpeed     = 1,
        .baseSpAttack  = 1,
        .baseSpDefense = 1,
        .types = MON_TYPES(TYPE_MYSTERY),
        .catchRate = 255,
        .expYield = 67,
        .evYield_HP = 1,
        .evYield_Defense = 1,
        .evYield_SpDefense = 1,
        .genderRatio = PERCENT_FEMALE(50),
        .eggCycles = 20,
        .friendship = STANDARD_FRIENDSHIP,
        .growthRate = GROWTH_MEDIUM_FAST,
        .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),
        .abilities = { ABILITY_NONE, ABILITY_CURSED_BODY, ABILITY_DAMP },
        .bodyColor = BODY_COLOR_BLACK,
        .speciesName = _("??????????"),
        .cryId = CRY_NONE,
        .natDexNum = NATIONAL_DEX_NONE,
        .categoryName = _("Unknown"),
        .height = 0,
        .weight = 0,
        .description = COMPOUND_STRING(
            "This is a newly discovered Pokémon.\n"
            "It is currently under investigation.\n"
            "No detailed information is available\n"
            "at this time."),
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
        .frontPic = gMonFrontPic_CircledQuestionMark,
        .frontPicSize = MON_COORDS_SIZE(64, 64),
        .frontPicYOffset = 0,
        .frontAnimFrames = sAnims_None,
        //.frontAnimId = ANIM_V_SQUISH_AND_BOUNCE,
        .backPic = gMonBackPic_CircledQuestionMark,
        .backPicSize = MON_COORDS_SIZE(64, 64),
        .backPicYOffset = 7,
#if P_GENDER_DIFFERENCES
        .frontPicFemale = gMonFrontPic_CircledQuestionMark,
        .frontPicSizeFemale = MON_COORDS_SIZE(64, 64),
        .backPicFemale = gMonBackPic_CircledQuestionMarkF,
        .backPicSizeFemale = MON_COORDS_SIZE(64, 64),
        .paletteFemale = gMonPalette_CircledQuestionMarkF,
        .shinyPaletteFemale = gMonShinyPalette_CircledQuestionMarkF,
        .iconSpriteFemale = gMonIcon_QuestionMarkF,
        .iconPalIndexFemale = 1,
#endif //P_GENDER_DIFFERENCES
        .backAnimId = BACK_ANIM_NONE,
        .palette = gMonPalette_CircledQuestionMark,
        .shinyPalette = gMonShinyPalette_CircledQuestionMark,
        .iconSprite = gMonIcon_QuestionMark,
        .iconPalIndex = 0,
        FOOTPRINT(QuestionMark)
        .levelUpLearnset = sNoneLevelUpLearnset,
        .teachableLearnset = sNoneTeachableLearnset,
        .evolutions = EVOLUTION({EVO_LEVEL, 100, SPECIES_NONE},
                                {EVO_ITEM, ITEM_MOOMOO_MILK, SPECIES_NONE}),
        //.formSpeciesIdTable = sNoneFormSpeciesIdTable,
        //.formChangeTable = sNoneFormChangeTable,
        //.perfectIVCount = NUM_STATS,
    },
    */
};

const struct EggData gEggDatas[EGG_ID_COUNT] =
{
#include "egg_data.h"
};
