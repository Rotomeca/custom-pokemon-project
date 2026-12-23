#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Pupille hits Normal types and only then lowers accuracy")
{
    u32 species;
    PARAMETRIZE { species = SPECIES_SNORLAX; }
    PARAMETRIZE { species = SPECIES_MILOTIC; }

    GIVEN {
        PLAYER(SPECIES_SANSCORPS);
        OPPONENT(species);
    } WHEN {
        TURN { MOVE(player, MOVE_PUPILLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PUPILLE, player);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ACC], species == SPECIES_SNORLAX ? DEFAULT_STAT_STAGE - 1 : DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Pluie rouge starts the rain")
{
    GIVEN {
        PLAYER(SPECIES_SANSCORPS);
        OPPONENT(SPECIES_MILOTIC);
    } WHEN {
        TURN { MOVE(player, MOVE_PLUIE_ROUGE); }
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_RAIN);
    }
}
