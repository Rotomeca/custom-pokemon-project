#include "global.h"
#include "test/test.h"
#include "pokemon.h"

TEST("Floette Eternal can be male or female, other Floette stay female")
{
    struct Pokemon mon;
    CreateMaleMon(&mon, SPECIES_FLOETTE_ETERNAL, 5);
    EXPECT_EQ(GetMonGender(&mon), MON_MALE);
    EXPECT(gSpeciesInfo[SPECIES_FLOETTE_MEGA].genderRatio != MON_MALE);
    EXPECT(gSpeciesInfo[SPECIES_FLOETTE_MEGA].genderRatio != MON_FEMALE);
    EXPECT(gSpeciesInfo[SPECIES_FLOETTE_RED].genderRatio == MON_FEMALE);
}
