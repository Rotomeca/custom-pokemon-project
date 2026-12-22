#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Solherbe sets the sun only on Grassy Terrain")
{
    u32 terrain;

    PARAMETRIZE { terrain = MOVE_GRASSY_TERRAIN; }
    PARAMETRIZE { terrain = MOVE_CELEBRATE; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, terrain); }
        TURN { MOVE(player, MOVE_SOLHERBE); }
    } THEN {
        if (terrain == MOVE_GRASSY_TERRAIN)
            EXPECT(gBattleWeather & B_WEATHER_SUN);
        else
            EXPECT(!(gBattleWeather & B_WEATHER_SUN));
    }
}
