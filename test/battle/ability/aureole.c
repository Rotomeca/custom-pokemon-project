#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Auréole ignores the first attack, whatever its type")
{
    GIVEN {
        PLAYER(SPECIES_SHEDINJA) { Ability(ABILITY_AUREOLE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_BITE); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_AUREOLE);
        NONE_OF { HP_BAR(player); }
    } THEN {
        EXPECT_EQ(player->hp, player->maxHP);
    }
}

SINGLE_BATTLE_TEST("Auréole only works once per battle")
{
    GIVEN {
        PLAYER(SPECIES_SHEDINJA) { Ability(ABILITY_AUREOLE); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_BITE); }
        TURN { MOVE(opponent, MOVE_BITE); SEND_OUT(player, 1); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_AUREOLE);
        NOT ABILITY_POPUP(player, ABILITY_AUREOLE);
        MESSAGE("Munja est K.O.!");
    }
}

SINGLE_BATTLE_TEST("Auréole: the second hit of a multi-hit move lands")
{
    GIVEN {
        PLAYER(SPECIES_SHEDINJA) { Ability(ABILITY_AUREOLE); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_DUAL_WINGBEAT); SEND_OUT(player, 1); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_AUREOLE);
        MESSAGE("Munja est K.O.!");
    }
}

SINGLE_BATTLE_TEST("Auréole prevents damage from poison")
{
    GIVEN {
        PLAYER(SPECIES_SHEDINJA) { Ability(ABILITY_AUREOLE); Status1(STATUS1_POISON); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } SCENE {
        NONE_OF { HP_BAR(player); }
    }
}
