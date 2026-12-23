#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Il te fixe goes through Protect and Substitute")
{
    u32 move;
    PARAMETRIZE { move = MOVE_PROTECT; }
    PARAMETRIZE { move = MOVE_BANEFUL_BUNKER; }
    PARAMETRIZE { move = MOVE_SUBSTITUTE; }

    GIVEN {
        PLAYER(SPECIES_SANSCORPS) { Ability(ABILITY_IL_TE_FIXE); Speed(100); }
        OPPONENT(SPECIES_MILOTIC) { Speed(200); }
    } WHEN {
        TURN { MOVE(opponent, move); MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        HP_BAR(opponent);
    }
}

SINGLE_BATTLE_TEST("Il te fixe ignores Reflect", s16 damage)
{
    u32 move;
    PARAMETRIZE { move = MOVE_REFLECT; }
    PARAMETRIZE { move = MOVE_CELEBRATE; }

    GIVEN {
        PLAYER(SPECIES_SANSCORPS) { Ability(ABILITY_IL_TE_FIXE); Speed(100); }
        OPPONENT(SPECIES_MILOTIC) { Speed(200); }
    } WHEN {
        TURN { MOVE(opponent, move); MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}
