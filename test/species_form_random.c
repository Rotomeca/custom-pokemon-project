#include "global.h"
#include "pokemon.h"
#include "test/test.h"

TEST("Souriverte gets a random appearance, other species do not")
{
    u32 i, seen = 0;

    for (i = 0; i < 200; i++)
    {
        enum Species species = GetRandomSpeciesForm(SPECIES_SOURIVERTE);
        EXPECT(species >= SPECIES_SOURIVERTE && species <= SPECIES_SOURIVERTE_5);
        seen |= 1 << (species - SPECIES_SOURIVERTE);
    }
    EXPECT_EQ(seen, 0x1F);
    EXPECT_EQ(GetRandomSpeciesForm(SPECIES_WOBBUFFET), SPECIES_WOBBUFFET);
}
