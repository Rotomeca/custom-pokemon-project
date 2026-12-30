#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Artiste becomes Tableau Neutre 50 percent of the time and raises Defense or Sp. Def in a single battle")
{
    PASSES_RANDOMLY(50, 100, RNG_ARTISTE);
    GIVEN {
        PLAYER(SPECIES_SMEARGLE_ARTISTE);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ARTISTE);
        MESSAGE("Queulorior peint un joli tableau.");
        ABILITY_POPUP(player, ABILITY_TABLEAU_NEUTRE);
    } THEN {
        EXPECT_EQ(player->ability, ABILITY_TABLEAU_NEUTRE);
        EXPECT_EQ(player->statStages[STAT_DEF] + player->statStages[STAT_SPDEF], 2 * DEFAULT_STAT_STAGE + 1);
    }
}

DOUBLE_BATTLE_TEST("Tableau Neutre raises Defense and Sp. Def in a double battle")
{
    PASSES_RANDOMLY(50, 100, RNG_ARTISTE);
    GIVEN {
        PLAYER(SPECIES_SMEARGLE_ARTISTE);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } THEN {
        EXPECT_EQ(playerLeft->ability, ABILITY_TABLEAU_NEUTRE);
        EXPECT_EQ(playerLeft->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(playerLeft->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Artiste becomes Tableau Rate 30 percent of the time")
{
    PASSES_RANDOMLY(30, 100, RNG_ARTISTE);
    GIVEN {
        PLAYER(SPECIES_SMEARGLE_ARTISTE);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } SCENE {
        MESSAGE("Oups… Queulorior a renversé sa peinture!");
    } THEN {
        EXPECT_EQ(player->ability, ABILITY_TABLEAU_RATE);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Artiste becomes Tableau Parfait 10 percent of the time")
{
    PASSES_RANDOMLY(10, 100, RNG_ARTISTE);
    GIVEN {
        PLAYER(SPECIES_SMEARGLE_ARTISTE);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } SCENE {
        MESSAGE("Un chef-d'œuvre!");
    } THEN {
        EXPECT_EQ(player->ability, ABILITY_TABLEAU_PARFAIT);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Artiste becomes Defeatist 5 percent of the time")
{
    PASSES_RANDOMLY(5, 100, RNG_ARTISTE);
    GIVEN {
        PLAYER(SPECIES_SMEARGLE_ARTISTE);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } SCENE {
        MESSAGE("Queulorior déchire sa toile…");
    } THEN {
        EXPECT_EQ(player->ability, ABILITY_DEFEATIST);
    }
}

SINGLE_BATTLE_TEST("Artiste becomes Trace 5 percent of the time and copies the opponent")
{
    PASSES_RANDOMLY(5, 100, RNG_ARTISTE);
    GIVEN {
        ASSUME(!gAbilitiesInfo[ABILITY_INNER_FOCUS].cantBeTraced);
        PLAYER(SPECIES_SMEARGLE_ARTISTE);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_INNER_FOCUS); }
    } WHEN {
        TURN {}
    } SCENE {
        MESSAGE("Queulorior copie son voisin!");
    } THEN {
        EXPECT_EQ(player->ability, ABILITY_INNER_FOCUS);
    }
}

SINGLE_BATTLE_TEST("Artiste draws a new ability at each entry")
{
    GIVEN {
        PLAYER(SPECIES_SMEARGLE_ARTISTE);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(player, 1); }
        TURN { SWITCH(player, 0); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ARTISTE);
        ABILITY_POPUP(player, ABILITY_ARTISTE);
    }
}

SINGLE_BATTLE_TEST("Artiste can be neither copied nor swapped")
{
    ASSUME(gAbilitiesInfo[ABILITY_ARTISTE].cantBeCopied);
    ASSUME(gAbilitiesInfo[ABILITY_ARTISTE].cantBeSwapped);
    ASSUME(gAbilitiesInfo[ABILITY_ARTISTE].cantBeTraced);
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    }
}
