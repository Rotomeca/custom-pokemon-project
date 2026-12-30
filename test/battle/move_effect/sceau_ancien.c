#include "global.h"
#include "test/battle.h"

DOUBLE_BATTLE_TEST("Sceau Ancien raises Defense and Sp. Def of the user and its ally")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_SCEAU_ANCIEN) == EFFECT_SCEAU_ANCIEN);
        PLAYER(SPECIES_RELICANTH_GUARDIAN);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_SCEAU_ANCIEN); }
    } THEN {
        EXPECT_EQ(playerLeft->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(playerLeft->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(playerRight->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(playerRight->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + 1);
    }
}

DOUBLE_BATTLE_TEST("Sceau Ancien can only be used once per battle")
{
    GIVEN {
        PLAYER(SPECIES_RELICANTH_GUARDIAN);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_SCEAU_ANCIEN); }
        TURN { MOVE(playerLeft, MOVE_SCEAU_ANCIEN); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCEAU_ANCIEN, playerLeft);
        MESSAGE("Mais cela échoue!");
    } THEN {
        EXPECT_EQ(playerLeft->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(playerRight->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + 1);
    }
}

DOUBLE_BATTLE_TEST("Sceau Ancien cannot be used by another team member once used")
{
    GIVEN {
        PLAYER(SPECIES_RELICANTH_GUARDIAN);
        PLAYER(SPECIES_WAILORD_GUARDIAN);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_SCEAU_ANCIEN); MOVE(playerRight, MOVE_CELEBRATE); }
        TURN { MOVE(playerRight, MOVE_SCEAU_ANCIEN); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCEAU_ANCIEN, playerLeft);
        MESSAGE("Mais cela échoue!");
    } THEN {
        EXPECT_EQ(playerRight->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
    }
}

TEST("Guardian forms learn the Sceau moves")
{
    u32 i;
    bool32 found = FALSE;
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(SPECIES_RELICANTH_GUARDIAN);
    for (i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
        if (learnset[i].move == MOVE_KINGS_SHIELD && learnset[i].level == 60)
            found = TRUE;
    EXPECT(found);

    found = FALSE;
    learnset = GetSpeciesLevelUpLearnset(SPECIES_WAILORD_GUARDIAN);
    for (i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
        if (learnset[i].move == MOVE_ORIGIN_PULSE && learnset[i].level == 60)
            found = TRUE;
    EXPECT(found);
}
