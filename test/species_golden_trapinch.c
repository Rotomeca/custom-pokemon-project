#include "global.h"
#include "pokemon.h"
#include "test/test.h"

TEST("Golden Trapinch line evolves into golden forms")
{
    EXPECT_EQ(GetSpeciesEvolutions(SPECIES_TRAPINCH_GOLD)[0].targetSpecies, SPECIES_VIBRAVA_GOLD);
    EXPECT_EQ(GetSpeciesEvolutions(SPECIES_VIBRAVA_GOLD)[0].targetSpecies, SPECIES_FLYGON_GOLD);
    EXPECT_EQ(GET_BASE_SPECIES_ID(SPECIES_TRAPINCH_GOLD), SPECIES_TRAPINCH);
    EXPECT_EQ(GET_BASE_SPECIES_ID(SPECIES_VIBRAVA_GOLD), SPECIES_VIBRAVA);
    EXPECT_EQ(GET_BASE_SPECIES_ID(SPECIES_FLYGON_GOLD), SPECIES_FLYGON);
}
