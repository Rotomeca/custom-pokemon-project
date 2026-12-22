#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Instable explodes when hit by a contact move")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_INSTABLE); }
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); SEND_OUT(opponent, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ABILITY_POPUP(opponent, ABILITY_INSTABLE);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EXPLOSION, opponent);
    }
}

SINGLE_BATTLE_TEST("Instable ignores moves without contact")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_INSTABLE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SWIFT); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SWIFT, player);
        NONE_OF { ABILITY_POPUP(opponent, ABILITY_INSTABLE); }
    }
}
