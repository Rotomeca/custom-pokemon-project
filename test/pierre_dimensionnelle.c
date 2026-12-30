#include "global.h"
#include "item.h"
#include "pokemon.h"
#include "constants/items.h"
#include "test/test.h"

static enum Species StoneTarget(enum Species species, u32 level)
{
    struct Pokemon mon;
    CreateMon(&mon, species, level, 0, OTID_STRUCT_PLAYER_ID);
    return GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_USE, ITEM_PIERRE_DIMENSIONNELLE, NULL, NULL, CHECK_EVO);
}

TEST("Pierre Dimensionnelle: a Pokemon already evolved once needs level 45")
{
    u32 level;
    enum Species species, target;
    PARAMETRIZE { species = SPECIES_KADABRA;  level = 44; target = SPECIES_NONE; }
    PARAMETRIZE { species = SPECIES_KADABRA;  target = SPECIES_ALAKAZAM;  level = 45; }
    PARAMETRIZE { species = SPECIES_GRAVELER; target = SPECIES_GOLEM;     level = 45; }
    PARAMETRIZE { species = SPECIES_GRAVELER_ALOLA; target = SPECIES_GOLEM_ALOLA; level = 45; }
    PARAMETRIZE { species = SPECIES_MACHOKE;  target = SPECIES_MACHAMP;   level = 45; }
    PARAMETRIZE { species = SPECIES_HAUNTER;  target = SPECIES_GENGAR;    level = 45; }
    PARAMETRIZE { species = SPECIES_BOLDORE;  target = SPECIES_GIGALITH;  level = 45; }
    PARAMETRIZE { species = SPECIES_GURDURR;  target = SPECIES_CONKELDURR; level = 45; }
    PARAMETRIZE { species = SPECIES_POLIWHIRL; target = SPECIES_POLITOED; level = 45; }
    PARAMETRIZE { species = SPECIES_RHYDON;   target = SPECIES_RHYPERIOR; level = 45; }
    PARAMETRIZE { species = SPECIES_SEADRA;   target = SPECIES_KINGDRA;   level = 45; }
    PARAMETRIZE { species = SPECIES_ELECTABUZZ; target = SPECIES_ELECTIVIRE; level = 45; }
    PARAMETRIZE { species = SPECIES_MAGMAR;   target = SPECIES_MAGMORTAR; level = 45; }
    PARAMETRIZE { species = SPECIES_PORYGON2; target = SPECIES_PORYGON_Z; level = 45; }
    PARAMETRIZE { species = SPECIES_DUSCLOPS; target = SPECIES_DUSKNOIR;  level = 45; }
    PARAMETRIZE { species = SPECIES_RHYDON;   level = 44; target = SPECIES_NONE; }

    EXPECT_EQ(StoneTarget(species, level), target);
}

TEST("Pierre Dimensionnelle: a base Pokemon needs level 30")
{
    u32 level;
    enum Species species, target;
    PARAMETRIZE { species = SPECIES_PHANTUMP; target = SPECIES_NONE; level = 29; }
    PARAMETRIZE { species = SPECIES_PHANTUMP; target = SPECIES_TREVENANT; level = 30; }
    PARAMETRIZE { species = SPECIES_PUMPKABOO_AVERAGE; target = SPECIES_GOURGEIST_AVERAGE; level = 30; }
    PARAMETRIZE { species = SPECIES_PUMPKABOO_SMALL; target = SPECIES_GOURGEIST_SMALL; level = 30; }
    PARAMETRIZE { species = SPECIES_PUMPKABOO_LARGE; target = SPECIES_GOURGEIST_LARGE; level = 30; }
    PARAMETRIZE { species = SPECIES_PUMPKABOO_SUPER; target = SPECIES_GOURGEIST_SUPER; level = 30; }
    PARAMETRIZE { species = SPECIES_ONIX;     target = SPECIES_STEELIX;   level = 30; }
    PARAMETRIZE { species = SPECIES_ONIX;     target = SPECIES_NONE;      level = 29; }
    PARAMETRIZE { species = SPECIES_SCYTHER;  target = SPECIES_SCIZOR;    level = 30; }
    PARAMETRIZE { species = SPECIES_PORYGON;  target = SPECIES_PORYGON2;  level = 30; }
    PARAMETRIZE { species = SPECIES_SLOWPOKE; target = SPECIES_SLOWKING;  level = 30; }
    PARAMETRIZE { species = SPECIES_SPRITZEE; target = SPECIES_AROMATISSE; level = 30; }
    PARAMETRIZE { species = SPECIES_SWIRLIX;  target = SPECIES_SLURPUFF;  level = 30; }
    PARAMETRIZE { species = SPECIES_KARRABLAST; target = SPECIES_ESCAVALIER; level = 30; }
    PARAMETRIZE { species = SPECIES_SHELMET;  target = SPECIES_ACCELGOR;  level = 30; }

    EXPECT_EQ(StoneTarget(species, level), target);
}

TEST("Pierre Dimensionnelle: the old Linking Cord no longer evolves anything")
{
    struct Pokemon mon;
    CreateMon(&mon, SPECIES_KADABRA, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_USE, ITEM_LINKING_CORD, NULL, NULL, CHECK_EVO), SPECIES_NONE);
}

TEST("Pierre Dimensionnelle: Feebas only evolves with Beauty, not with Prism Scale")
{
    struct Pokemon mon;
    CreateMon(&mon, SPECIES_FEEBAS, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_USE, ITEM_PRISM_SCALE, NULL, NULL, CHECK_EVO), SPECIES_NONE);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_USE, ITEM_PIERRE_DIMENSIONNELLE, NULL, NULL, CHECK_EVO), SPECIES_NONE);
}

TEST("Pierre Dimensionnelle: no evolution by trade is left")
{
    enum Species species;
    for (species = SPECIES_NONE + 1; species < NUM_SPECIES; species++)
    {
        if (!IsSpeciesEnabled(species))
            continue;
        const struct Evolution *evolutions = GetSpeciesEvolutions(species);
        if (evolutions == NULL)
            continue;
        for (u32 i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
            EXPECT_NE(evolutions[i].method, EVO_TRADE);
    }
}

static enum Species ClamperlTarget(enum Item held, u32 level, bool32 doEvolution, u32 *heldAfter)
{
    struct Pokemon mon;
    enum Species target;
    CreateMon(&mon, SPECIES_CLAMPERL, level, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&mon, MON_DATA_HELD_ITEM, &held);
    target = GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_USE, ITEM_PIERRE_DIMENSIONNELLE, NULL, NULL, CHECK_EVO);
    if (doEvolution && target != SPECIES_NONE)
        GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_USE, ITEM_PIERRE_DIMENSIONNELLE, NULL, NULL, DO_EVO);
    *heldAfter = GetMonData(&mon, MON_DATA_HELD_ITEM);
    return target;
}

TEST("Pierre Dimensionnelle: Clamperl needs its Deep Sea item and level 30")
{
    u32 heldAfter;
    EXPECT_EQ(ClamperlTarget(ITEM_DEEP_SEA_TOOTH, 30, FALSE, &heldAfter), SPECIES_HUNTAIL);
    EXPECT_EQ(ClamperlTarget(ITEM_DEEP_SEA_SCALE, 30, FALSE, &heldAfter), SPECIES_GOREBYSS);
    EXPECT_EQ(ClamperlTarget(ITEM_DEEP_SEA_TOOTH, 29, FALSE, &heldAfter), SPECIES_NONE);
    EXPECT_EQ(ClamperlTarget(ITEM_NONE, 30, FALSE, &heldAfter), SPECIES_NONE);
    EXPECT_EQ(ClamperlTarget(ITEM_MOON_STONE, 30, FALSE, &heldAfter), SPECIES_NONE);
}

TEST("Pierre Dimensionnelle: Clamperl's item is consumed only when it evolves")
{
    u32 heldAfter;
    EXPECT_EQ(ClamperlTarget(ITEM_DEEP_SEA_TOOTH, 30, TRUE, &heldAfter), SPECIES_HUNTAIL);
    EXPECT_EQ(heldAfter, ITEM_NONE);
    EXPECT_EQ(ClamperlTarget(ITEM_DEEP_SEA_TOOTH, 29, TRUE, &heldAfter), SPECIES_NONE);
    EXPECT_EQ(heldAfter, ITEM_DEEP_SEA_TOOTH);
}

TEST("Pierre Dimensionnelle: Meltan and Gimmighoul do not use it")
{
    EXPECT_EQ(StoneTarget(SPECIES_MELTAN, 100), SPECIES_NONE);
    EXPECT_EQ(StoneTarget(SPECIES_GIMMIGHOUL_CHEST, 100), SPECIES_NONE);
    EXPECT_EQ(StoneTarget(SPECIES_GIMMIGHOUL_ROAMING, 100), SPECIES_NONE);
}

TEST("Pierre Dimensionnelle: Gimmighoul still evolves with 999 coins, and only with 999")
{
    struct Pokemon mon;
    CreateMon(&mon, SPECIES_GIMMIGHOUL_CHEST, 7, 0, OTID_STRUCT_PLAYER_ID);

    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_NONE);
    EXPECT(AddBagItem(ITEM_GIMMIGHOUL_COIN, 998));
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_NONE);
    EXPECT(AddBagItem(ITEM_GIMMIGHOUL_COIN, 1));
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_GHOLDENGO);
}

TEST("Pierre Dimensionnelle (test 6.8): Sepiatop, Kadabra and Clamperl evolve at the right level, and not before")
{
    struct Pokemon mon;

    // Sepiatop : par niveau (30), sans la pierre.
    CreateMon(&mon, SPECIES_INKAY, 29, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_NONE);
    CreateMon(&mon, SPECIES_INKAY, 30, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_MALAMAR);

    // Kadabra : pierre au niveau 45.
    EXPECT_EQ(StoneTarget(SPECIES_KADABRA, 44), SPECIES_NONE);
    EXPECT_EQ(StoneTarget(SPECIES_KADABRA, 45), SPECIES_ALAKAZAM);

    // Coquiperl : pierre au niveau 30 avec l'objet d'origine.
    u32 heldAfter;
    EXPECT_EQ(ClamperlTarget(ITEM_DEEP_SEA_SCALE, 29, FALSE, &heldAfter), SPECIES_NONE);
    EXPECT_EQ(ClamperlTarget(ITEM_DEEP_SEA_SCALE, 30, FALSE, &heldAfter), SPECIES_GOREBYSS);
}
