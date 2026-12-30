#include "global.h"
#include "test/battle.h"

// Trou Noir : précision 80 (au lieu de 50)

SINGLE_BATTLE_TEST("Trou Noir has 80 accuracy")
{
    ASSUME(GetMoveAccuracy(MOVE_DARK_VOID) == 80);
    ASSUME(GetMoveEffect(MOVE_DARK_VOID) == EFFECT_DARK_VOID);
    GIVEN {
        PLAYER(SPECIES_DARKRAI);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_DARK_VOID, hit: TRUE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DARK_VOID, player);
        STATUS_ICON(opponent, sleep: TRUE);
    }
}
