#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Jambes Cassees lowers Speed by 2 on switch-in in singles")
{
    GIVEN {
        PLAYER(SPECIES_MELOETTA_GLOIRE_PASSE) { Ability(ABILITY_JAMBES_CASSEES); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_JAMBES_CASSEES);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 2);
    }
}

DOUBLE_BATTLE_TEST("Jambes Cassees lowers Speed by 1 and raises ally Defense by 1 in doubles")
{
    GIVEN {
        PLAYER(SPECIES_MELOETTA_GLOIRE_PASSE) { Ability(ABILITY_JAMBES_CASSEES); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } THEN {
        EXPECT_EQ(playerLeft->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(playerRight->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(playerRight->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Voix Cassee turns sound moves into Fighting type")
{
    GIVEN {
        ASSUME(IsSoundMove(MOVE_HYPER_VOICE));
        PLAYER(SPECIES_MELOETTA_GLOIRE_PASSE) { Ability(ABILITY_VOIX_CASSEE); }
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, MOVE_HYPER_VOICE); }
    } SCENE {
        MESSAGE("C'est super efficace!");
    }
}
