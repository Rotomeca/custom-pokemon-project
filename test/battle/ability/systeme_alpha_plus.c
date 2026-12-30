#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Systeme Alpha+ reduces damage from Ultra Beasts by 25 percent")
{
    s16 alpha, alphaPlus;
    GIVEN {
        ASSUME(gSpeciesInfo[SPECIES_PHEROMOSA].isUltraBeast);
        PLAYER(SPECIES_SILVALLY_NORMAL) { Ability(ABILITY_SYSTEME_ALPHA_PLUS); }
        PLAYER(SPECIES_SILVALLY_NORMAL) { Ability(ABILITY_RKS_SYSTEM); }
        OPPONENT(SPECIES_PHEROMOSA);
    } WHEN {
        TURN { MOVE(opponent, MOVE_TACKLE); }
        TURN { SWITCH(player, 1); }
        TURN { MOVE(opponent, MOVE_TACKLE); }
    } SCENE {
        HP_BAR(player, captureDamage: &alphaPlus);
        HP_BAR(player, captureDamage: &alpha);
    } THEN {
        EXPECT_MUL_EQ(alphaPlus, Q_4_12(1.0 / 0.75), alpha);
    }
}

SINGLE_BATTLE_TEST("Systeme Alpha+ does not reduce damage from other Pokemon")
{
    s16 alpha, alphaPlus;
    GIVEN {
        PLAYER(SPECIES_SILVALLY_NORMAL) { Ability(ABILITY_SYSTEME_ALPHA_PLUS); }
        PLAYER(SPECIES_SILVALLY_NORMAL) { Ability(ABILITY_RKS_SYSTEM); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_TACKLE); }
        TURN { SWITCH(player, 1); }
        TURN { MOVE(opponent, MOVE_TACKLE); }
    } SCENE {
        HP_BAR(player, captureDamage: &alphaPlus);
        HP_BAR(player, captureDamage: &alpha);
    } THEN {
        EXPECT_EQ(alphaPlus, alpha);
    }
}

SINGLE_BATTLE_TEST("Systeme Alpha+ is the hidden ability of Silvally, and Type:0 evolves into it with Prototype")
{
    ASSUME(GetSpeciesAbility(SPECIES_SILVALLY_NORMAL, 0) == ABILITY_RKS_SYSTEM);
    ASSUME(GetSpeciesAbility(SPECIES_SILVALLY_NORMAL, 2) == ABILITY_SYSTEME_ALPHA_PLUS);
    ASSUME(GetSpeciesAbility(SPECIES_TYPE_NULL, 2) == ABILITY_PROTOTYPE);
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    }
}
