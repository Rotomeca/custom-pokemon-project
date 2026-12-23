#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Terror G-Max hits Ghost types super effectively")
{
    GIVEN {
        PLAYER(SPECIES_SANSCORPS) { GigantamaxFactor(TRUE); }
        OPPONENT(SPECIES_DUSCLOPS) { MaxHP(2000); HP(2000); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, gimmick: GIMMICK_DYNAMAX); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_G_MAX_TERROR_SANS, player);
        HP_BAR(opponent);
        MESSAGE("C'est super efficace!");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_SANSCORPS_GMAX);
    }
}
