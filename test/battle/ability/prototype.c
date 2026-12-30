#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Prototype removes the Normal type: Fighting moves are no longer super effective")
{
    s16 typeless, normal;
    GIVEN {
        ASSUME(GetMoveType(MOVE_KARATE_CHOP) == TYPE_FIGHTING);
        PLAYER(SPECIES_TYPE_NULL) { Ability(ABILITY_PROTOTYPE); }
        PLAYER(SPECIES_TYPE_NULL) { Ability(ABILITY_BATTLE_ARMOR); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_KARATE_CHOP); }
        TURN { SWITCH(player, 1); }
        TURN { MOVE(opponent, MOVE_KARATE_CHOP); }
    } SCENE {
        HP_BAR(player, captureDamage: &typeless);
        HP_BAR(player, captureDamage: &normal);
    } THEN {
        EXPECT_MUL_EQ(typeless, Q_4_12(2.0), normal);
    }
}

SINGLE_BATTLE_TEST("Prototype removes the Normal immunity to Ghost moves")
{
    GIVEN {
        ASSUME(GetMoveType(MOVE_SHADOW_BALL) == TYPE_GHOST);
        PLAYER(SPECIES_TYPE_NULL) { Ability(ABILITY_PROTOTYPE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SHADOW_BALL); }
    } SCENE {
        HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Prototype removes the Normal STAB")
{
    s16 typeless, normal;
    GIVEN {
        ASSUME(GetMoveType(MOVE_TACKLE) == TYPE_NORMAL);
        PLAYER(SPECIES_TYPE_NULL) { Ability(ABILITY_PROTOTYPE); }
        PLAYER(SPECIES_TYPE_NULL) { Ability(ABILITY_BATTLE_ARMOR); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
        TURN { SWITCH(player, 1); }
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &typeless);
        HP_BAR(opponent, captureDamage: &normal);
    } THEN {
        EXPECT_MUL_EQ(typeless, Q_4_12(1.5), normal);
    }
}

SINGLE_BATTLE_TEST("Prototype: Soak gives a typeless Pokemon the Water type")
{
    GIVEN {
        PLAYER(SPECIES_TYPE_NULL) { Ability(ABILITY_PROTOTYPE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SOAK); }
    } THEN {
        EXPECT(IS_BATTLER_OF_TYPE(B_BATTLER_0, TYPE_WATER));
        EXPECT(!IS_BATTLER_OF_TYPE(B_BATTLER_0, TYPE_NORMAL));
    }
}

SINGLE_BATTLE_TEST("Prototype is the hidden ability of Type:0")
{
    ASSUME(GetSpeciesAbility(SPECIES_TYPE_NULL, 0) == ABILITY_BATTLE_ARMOR);
    ASSUME(GetSpeciesAbility(SPECIES_TYPE_NULL, 2) == ABILITY_PROTOTYPE);
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    }
}
