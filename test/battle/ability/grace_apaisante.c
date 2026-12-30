#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Grâce Apaisante resets stat stages of all battlers on switch-in")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_MILOTIC) { Ability(ABILITY_GRACE_APAISANTE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SWORDS_DANCE); MOVE(opponent, MOVE_SWORDS_DANCE); }
        TURN { SWITCH(player, 1); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_GRACE_APAISANTE);
        MESSAGE("Les changements de stats ont tous été annulés!");
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Grâce Apaisante does nothing when no stat is changed")
{
    GIVEN {
        PLAYER(SPECIES_MILOTIC) { Ability(ABILITY_GRACE_APAISANTE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } SCENE {
        NOT ABILITY_POPUP(player, ABILITY_GRACE_APAISANTE);
    }
}
