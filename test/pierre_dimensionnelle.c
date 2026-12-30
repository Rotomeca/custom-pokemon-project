#include "global.h"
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
