#include "global.h"
#include "test/test.h"
#include "pokemon.h"
#include "script_pokemon_util.h"
#include "shadow.h"

TEST("Obscurs Dex : Mordudor est Obscur dès qu'il est donné, puis Purifié")
{
    ZeroPlayerPartyMons();
    EXPECT_EQ(GetObscursDexState(SHADOW_ID_MORDUDOR), OBSCURS_DEX_UNKNOWN);
    GiveMordudorObscur();
    EXPECT_EQ(GetObscursDexState(SHADOW_ID_MORDUDOR), OBSCURS_DEX_SHADOW);

    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    ReduceMonHeartGauge(mon, SHADOW_HEART_GAUGE_MAX);
    PurifyMon(mon);
    EXPECT_EQ(GetObscursDexState(SHADOW_ID_MORDUDOR), OBSCURS_DEX_PURIFIED);
    EXPECT_EQ(CountObscursDexPurified(), 1);
}
