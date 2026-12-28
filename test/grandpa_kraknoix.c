#include "global.h"
#include "test/test.h"
#include "pokemon.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "constants/pokeball.h"

TEST("Grandpa's Trapinch is shiny only for Dodo or Dori")
{
    u32 i;
    static const u8 names[][PLAYER_NAME_LENGTH + 1] = {_("Dodo"), _("XDORIX"), _("Red"), _("Dod")};
    static const bool8 shiny[] = {TRUE, TRUE, FALSE, FALSE};

    PARAMETRIZE { i = 0; }
    PARAMETRIZE { i = 1; }
    PARAMETRIZE { i = 2; }
    PARAMETRIZE { i = 3; }

    ZeroPlayerPartyMons();
    StringCopy(gSaveBlock2Ptr->playerName, names[i]);
    GiveGrandpaKraknoix();

    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), SPECIES_TRAPINCH_GOLD);
    EXPECT_EQ(GetMonData(mon, MON_DATA_IS_SHINY), shiny[i]);
    EXPECT_EQ(GetMonData(mon, MON_DATA_OT_ID), GRANDPA_OT_ID);
    EXPECT_EQ(GetMonData(mon, MON_DATA_POKEBALL), BALL_CHERISH);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE4), MOVE_ESPRIT_DRAGON);
}

TEST("Grandpa's Trapinch goes to the PC when the party is full")
{
    ZeroPlayerPartyMons();
    for (u32 i = 0; i < PARTY_SIZE; i++)
        CreateMon(&gParties[B_TRAINER_PLAYER][i], SPECIES_WOBBUFFET, 5, 0, OTID_STRUCT_PLAYER_ID);

    EXPECT_EQ(GiveGrandpaKraknoix(), MON_GIVEN_TO_PC);
}
