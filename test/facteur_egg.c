#include "global.h"
#include "constants/pokeball.h"
#include "event_data.h"
#include "pokemon.h"
#include "script_pokemon_util.h"
#include "test/test.h"

TEST("Facteur eggs are Souriverte eggs in a Strange Ball with their moves")
{
    u32 egg;
    PARAMETRIZE { egg = 0; }
    PARAMETRIZE { egg = 1; }

    ZeroPlayerPartyMons();
    gSpecialVar_0x8004 = egg;
    GiveFacteurEgg();

    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    EXPECT(species >= SPECIES_SOURIVERTE && species <= SPECIES_SOURIVERTE_5);
    EXPECT_EQ(GetMonData(mon, MON_DATA_IS_EGG), TRUE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_POKEBALL), BALL_STRANGE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1), egg ? MOVE_FUSION_FLARE : MOVE_UPPER_HAND);
    if (egg)
        EXPECT_EQ(GetMonData(mon, MON_DATA_ABILITY_NUM), 2);
    else
        EXPECT_LT(GetMonData(mon, MON_DATA_ABILITY_NUM), 2);
}
