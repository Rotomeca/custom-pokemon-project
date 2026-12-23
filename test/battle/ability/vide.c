#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Vide blocks damage only from moves used before its holder acts")
{
    u32 speed;
    PARAMETRIZE { speed = 200; }
    PARAMETRIZE { speed = 1; }

    GIVEN {
        PLAYER(SPECIES_SANSCORPS) { Item(ITEM_SANSCORPSITE); Speed(100); }
        OPPONENT(SPECIES_MILOTIC) { Speed(speed); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_WATER_GUN); MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } SCENE {
        if (speed == 200) {
            ABILITY_POPUP(player, ABILITY_VIDE);
            NOT HP_BAR(player);
        } else {
            HP_BAR(player);
        }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_SANSCORPS_MEGA);
    }
}

SINGLE_BATTLE_TEST("Vide does not block status moves")
{
    GIVEN {
        PLAYER(SPECIES_SANSCORPS) { Item(ITEM_SANSCORPSITE); Speed(100); }
        OPPONENT(SPECIES_MILOTIC) { Speed(200); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_GROWL); MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE - 1);
    }
}
