#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Esprit Dragon gives Mystique to Ground types and removes their Ground type")
{
    u32 species;
    PARAMETRIZE { species = SPECIES_TRAPINCH; }
    PARAMETRIZE { species = SPECIES_FLYGON; }

    GIVEN {
        PLAYER(species);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_ESPRIT_DRAGON); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ESPRIT_DRAGON, player);
    } THEN {
        EXPECT_EQ(player->ability, ABILITY_MYSTIQUE);
        EXPECT(player->types[0] != TYPE_GROUND && player->types[1] != TYPE_GROUND);
        EXPECT(player->types[0] == TYPE_DRAGON || player->types[1] == TYPE_DRAGON);
    }
}

SINGLE_BATTLE_TEST("Esprit Dragon raises Sp. Atk and Speed of non-Ground types")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_ESPRIT_DRAGON); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Mystique makes physical moves special with 1.2x power", s16 damage)
{
    u32 ability;
    u32 move;
    PARAMETRIZE { ability = ABILITY_MYSTIQUE; move = MOVE_SCRATCH; }
    PARAMETRIZE { ability = ABILITY_HYPER_CUTTER; move = MOVE_SCRATCH; }

    GIVEN {
        PLAYER(SPECIES_TRAPINCH) { Ability(ability); Attack(100); SpAttack(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Defense(100); SpDefense(100); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[1].damage, Q_4_12(1.2), results[0].damage);
    }
}

SINGLE_BATTLE_TEST("Mystique physical moves can be reflected by Mirror Coat")
{
    GIVEN {
        PLAYER(SPECIES_TRAPINCH) { Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_ESPRIT_DRAGON); }
        TURN { MOVE(player, MOVE_SCRATCH); MOVE(opponent, MOVE_MIRROR_COAT); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_MIRROR_COAT, opponent);
        HP_BAR(player);
    }
}
