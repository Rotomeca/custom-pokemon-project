#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Gardiens du Sceau raises Defense and Sp. Def by 1 with a Regi in the party")
{
    GIVEN {
        PLAYER(SPECIES_RELICANTH_GUARDIAN);
        PLAYER(SPECIES_REGIROCK);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_GARDIENS_DU_SCEAU);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Gardiens du Sceau does nothing without a Regi in the party")
{
    GIVEN {
        PLAYER(SPECIES_WAILORD_GUARDIAN);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } THEN {
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Guardian forms only have Gardiens du Sceau")
{
    ASSUME(GetSpeciesAbility(SPECIES_RELICANTH_GUARDIAN, 0) == ABILITY_GARDIENS_DU_SCEAU);
    ASSUME(GetSpeciesAbility(SPECIES_RELICANTH_GUARDIAN, 1) == ABILITY_GARDIENS_DU_SCEAU);
    ASSUME(GetSpeciesAbility(SPECIES_RELICANTH_GUARDIAN, 2) == ABILITY_GARDIENS_DU_SCEAU);
    ASSUME(GetSpeciesAbility(SPECIES_WAILORD_GUARDIAN, 0) == ABILITY_GARDIENS_DU_SCEAU);
    ASSUME(GetSpeciesAbility(SPECIES_WAILORD_GUARDIAN, 1) == ABILITY_GARDIENS_DU_SCEAU);
    ASSUME(GetSpeciesAbility(SPECIES_WAILORD_GUARDIAN, 2) == ABILITY_GARDIENS_DU_SCEAU);
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    }
}
