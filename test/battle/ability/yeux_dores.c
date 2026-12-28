#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Yeux Dores attacks with the weakest offensive stat, boosted by 1.2", s16 damage)
{
    u32 ability, move, atk, spAtk;
    PARAMETRIZE { move = MOVE_SCRATCH; ability = ABILITY_YEUX_DORES;   atk = 200; spAtk = 50; }
    PARAMETRIZE { move = MOVE_SCRATCH; ability = ABILITY_HYPER_CUTTER; atk = 60;  spAtk = 50; }
    PARAMETRIZE { move = MOVE_SWIFT;   ability = ABILITY_YEUX_DORES;   atk = 50;  spAtk = 200; }
    PARAMETRIZE { move = MOVE_SWIFT;   ability = ABILITY_HYPER_CUTTER; atk = 50;  spAtk = 60; }

    GIVEN {
        PLAYER(SPECIES_TRAPINCH) { Ability(ability); Attack(atk); SpAttack(spAtk); }
        OPPONENT(SPECIES_WOBBUFFET) { Defense(100); SpDefense(100); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
        EXPECT_EQ(results[2].damage, results[3].damage);
    }
}
