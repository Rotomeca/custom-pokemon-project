#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Screameur curses the target without costing HP")
{
    GIVEN {
        PLAYER(SPECIES_SANSCORPS) { Item(ITEM_SANSCORPSIUM_Z); }
        OPPONENT(SPECIES_MILOTIC) { MaxHP(2000); HP(2000); }
    } WHEN {
        TURN { MOVE(player, MOVE_SHADOW_BALL, gimmick: GIMMICK_Z_MOVE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCREAMEUR, player);
        HP_BAR(opponent);
    } THEN {
        EXPECT(opponent->volatiles.cursed);
        EXPECT_EQ(player->hp, player->maxHP);
    }
}
