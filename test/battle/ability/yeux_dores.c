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

SINGLE_BATTLE_TEST("Yeux Dores ignores the target's positive defensive stat stages", s16 damage)
{
    enum Ability ability;
    enum Move move, setup;
    PARAMETRIZE { ability = ABILITY_YEUX_DORES;   move = MOVE_SCRATCH;   setup = MOVE_CELEBRATE;    }
    PARAMETRIZE { ability = ABILITY_YEUX_DORES;   move = MOVE_SCRATCH;   setup = MOVE_IRON_DEFENSE; }
    PARAMETRIZE { ability = ABILITY_YEUX_DORES;   move = MOVE_SWIFT;     setup = MOVE_CELEBRATE;    }
    PARAMETRIZE { ability = ABILITY_YEUX_DORES;   move = MOVE_SWIFT;     setup = MOVE_AMNESIA;      }
    PARAMETRIZE { ability = ABILITY_HYPER_CUTTER; move = MOVE_SCRATCH;   setup = MOVE_CELEBRATE;    }
    PARAMETRIZE { ability = ABILITY_HYPER_CUTTER; move = MOVE_SCRATCH;   setup = MOVE_IRON_DEFENSE; }

    GIVEN {
        PLAYER(SPECIES_TRAPINCH) { Ability(ability); Speed(1); Attack(100); SpAttack(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); Defense(100); SpDefense(100); }
    } WHEN {
        TURN { MOVE(opponent, setup); MOVE(player, move); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
        EXPECT_EQ(results[2].damage, results[3].damage);
        EXPECT_GT(results[4].damage, results[5].damage);
    }
}

SINGLE_BATTLE_TEST("Yeux Dores does not ignore the target's negative defensive stat stages", s16 damage)
{
    enum Move setup;
    PARAMETRIZE { setup = MOVE_CELEBRATE;  }
    PARAMETRIZE { setup = MOVE_SHELL_SMASH; }

    GIVEN {
        PLAYER(SPECIES_TRAPINCH) { Ability(ABILITY_YEUX_DORES); Speed(1); Attack(100); SpAttack(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); Defense(100); SpDefense(100); }
    } WHEN {
        TURN { MOVE(opponent, setup); MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GT(results[1].damage, results[0].damage);
    }
}

SINGLE_BATTLE_TEST("Yeux Dores bypasses the opponent's Light Screen/Reflect/Aurora Veil", s16 damage)
{
    enum Move screenMove, attackingMove;
    PARAMETRIZE { screenMove = MOVE_CELEBRATE;    attackingMove = MOVE_WATER_GUN; }
    PARAMETRIZE { screenMove = MOVE_LIGHT_SCREEN; attackingMove = MOVE_WATER_GUN; }
    PARAMETRIZE { screenMove = MOVE_CELEBRATE;    attackingMove = MOVE_SCRATCH;   }
    PARAMETRIZE { screenMove = MOVE_REFLECT;      attackingMove = MOVE_SCRATCH;   }
    PARAMETRIZE { screenMove = MOVE_CELEBRATE;    attackingMove = MOVE_WATER_GUN; }
    PARAMETRIZE { screenMove = MOVE_AURORA_VEIL;  attackingMove = MOVE_WATER_GUN; }

    GIVEN {
        ASSUME(GetMoveEffect(MOVE_LIGHT_SCREEN) == EFFECT_LIGHT_SCREEN);
        ASSUME(GetMoveEffect(MOVE_REFLECT) == EFFECT_REFLECT);
        ASSUME(GetMoveEffect(MOVE_AURORA_VEIL) == EFFECT_AURORA_VEIL);
        ASSUME(GetMoveCategory(MOVE_WATER_GUN) == DAMAGE_CATEGORY_SPECIAL);
        ASSUME(GetMoveCategory(MOVE_SCRATCH) == DAMAGE_CATEGORY_PHYSICAL);
        PLAYER(SPECIES_TRAPINCH) { Ability(ABILITY_YEUX_DORES); Speed(1); Attack(100); SpAttack(100); }
        OPPONENT(SPECIES_ABOMASNOW) { Ability(ABILITY_SNOW_WARNING); Speed(100); }
    } WHEN {
        TURN { MOVE(opponent, screenMove); MOVE(player, attackingMove); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
        EXPECT_EQ(results[2].damage, results[3].damage);
        EXPECT_EQ(results[4].damage, results[5].damage);
    }
}
