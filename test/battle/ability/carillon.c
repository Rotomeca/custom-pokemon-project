#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Carillon boosts sound moves by 1.3x")
{
    s16 normal, boosted;
    GIVEN {
        ASSUME(IsSoundMove(MOVE_HYPER_VOICE));
        PLAYER(SPECIES_CHIMECHO_MEGA) { Ability(ABILITY_LEVITATE); }
        PLAYER(SPECIES_CHIMECHO_MEGA) { Ability(ABILITY_CARILLON); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_HYPER_VOICE); }
        TURN { SWITCH(player, 1); }
        TURN { MOVE(player, MOVE_HYPER_VOICE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &normal);
        HP_BAR(opponent, captureDamage: &boosted);
    } THEN {
        EXPECT_MUL_EQ(normal, Q_4_12(1.3), boosted);
    }
}

SINGLE_BATTLE_TEST("Carillon grants immunity to Ground moves")
{
    GIVEN {
        PLAYER(SPECIES_CHIMECHO_MEGA) { Ability(ABILITY_CARILLON); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_EARTHQUAKE); }
    } SCENE {
        NONE_OF { HP_BAR(player); }
    } THEN {
        EXPECT_EQ(player->hp, player->maxHP);
    }
}
