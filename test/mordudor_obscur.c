#include "global.h"
#include "test/test.h"
#include "pokemon.h"
#include "script_pokemon_util.h"
#include "shadow.h"
#include "constants/pokeball.h"

TEST("Le Mordudor Obscur du Professeur est niveau 5, Obscur, dans une Obscur Ball")
{
    ZeroPlayerPartyMons();
    EXPECT_EQ(GiveMordudorObscur(), MON_GIVEN_TO_PARTY);

    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), SPECIES_GIMMIGHOUL_CHEST);
    EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), 5);
    EXPECT_EQ(GetMonData(mon, MON_DATA_POKEBALL), BALL_OBSCUR);
    EXPECT(IsMonShadow(mon));
    EXPECT_EQ(GetMonData(mon, MON_DATA_SHADOW_ID), SHADOW_ID_MORDUDOR);
    EXPECT_EQ(GetMonHeartGauge(mon), SHADOW_HEART_GAUGE_MAX);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1), MOVE_PIECES_NOIRES);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE2), MOVE_BLOCAGE_NOIR);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE3), MOVE_ONDE_NOIRE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE4), MOVE_MAKE_IT_RAIN);
}

TEST("Ruée d'Or de Mordudor Obscur se débloque à 40 % de jauge")
{
    ZeroPlayerPartyMons();
    GiveMordudorObscur();
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];

    EXPECT(IsMonMoveSlotLocked(mon, 3));
    ReduceMonHeartGauge(mon, SHADOW_HEART_GAUGE_MAX * 60 / 100);
    EXPECT(!IsMonMoveSlotLocked(mon, 3));
}

TEST("Purifié, Mordudor reçoit Jackpot, Chaîne Malsaine et Cœur Rancœur")
{
    ZeroPlayerPartyMons();
    GiveMordudorObscur();
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];

    ReduceMonHeartGauge(mon, SHADOW_HEART_GAUGE_MAX);
    EXPECT(CanPurifyMon(mon));
    PurifyMon(mon);
    EXPECT(!IsMonShadow(mon));
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1), MOVE_PAY_DAY);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE2), MOVE_MALIGNANT_CHAIN);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE3), MOVE_BITTER_MALICE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE4), MOVE_MAKE_IT_RAIN);
}
