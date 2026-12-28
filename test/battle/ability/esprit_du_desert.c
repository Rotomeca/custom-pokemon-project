#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Esprit du Desert summons a sandstorm and ignores its damage")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_ESPRIT_DU_DESERT); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_SANDSTORM);
        EXPECT_EQ(player->hp, player->maxHP);
        EXPECT_LT(opponent->hp, opponent->maxHP);
    }
}

SINGLE_BATTLE_TEST("Esprit du Desert makes the user immune to Ground moves")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_ESPRIT_DU_DESERT); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_EARTHQUAKE); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_EARTHQUAKE, opponent);
    } THEN {
        EXPECT_EQ(player->hp, player->maxHP);
    }
}
