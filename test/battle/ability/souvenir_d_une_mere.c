#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Souvenir d'une Mère survives a fatal hit with 1 HP and raises Attack")
{
    GIVEN {
        PLAYER(SPECIES_CUBONE) { Ability(ABILITY_SOUVENIR_D_UNE_MERE); HP(20); MaxHP(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(100); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_EARTHQUAKE); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_SOUVENIR_D_UNE_MERE);
        MESSAGE("Osselait encaisse les coups!");
    } THEN {
        EXPECT_EQ(player->hp, 1);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Souvenir d'une Mère only triggers once per battle")
{
    GIVEN {
        PLAYER(SPECIES_CUBONE) { Ability(ABILITY_SOUVENIR_D_UNE_MERE); HP(20); MaxHP(100); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Level(100); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_EARTHQUAKE); }
        TURN { MOVE(opponent, MOVE_EARTHQUAKE); SEND_OUT(player, 1); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_SOUVENIR_D_UNE_MERE);
        NOT ABILITY_POPUP(player, ABILITY_SOUVENIR_D_UNE_MERE);
        MESSAGE("Osselait est K.O.!");
    }
}

SINGLE_BATTLE_TEST("Souvenir d'une Mère does not protect against indirect damage")
{
    GIVEN {
        PLAYER(SPECIES_CUBONE) { Ability(ABILITY_SOUVENIR_D_UNE_MERE); HP(1); MaxHP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_TOXIC); }
    } SCENE {
        NOT ABILITY_POPUP(player, ABILITY_SOUVENIR_D_UNE_MERE);
    }
}
