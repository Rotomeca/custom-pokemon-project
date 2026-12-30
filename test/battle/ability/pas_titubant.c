#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Pas Titubant dodges an attack 30% of the time")
{
    PASSES_RANDOMLY(30, 100, RNG_PAS_TITUBANT);
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_POUND) == 100);
        PLAYER(SPECIES_SPINDA) { Ability(ABILITY_PAS_TITUBANT); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_POUND); }
    } SCENE {
        NONE_OF { HP_BAR(player); }
    }
}

SINGLE_BATTLE_TEST("Pas Titubant never dodges twice in a row")
{
    PASSES_RANDOMLY(30, 100, RNG_PAS_TITUBANT);
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_POUND) == 100);
        PLAYER(SPECIES_SPINDA) { Ability(ABILITY_PAS_TITUBANT); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_POUND); }
        TURN { MOVE(opponent, MOVE_POUND); }
        TURN { MOVE(opponent, MOVE_POUND); }
    } SCENE {
        MESSAGE("Spinda évite l'attaque!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_POUND, opponent);
        HP_BAR(player);
        MESSAGE("Spinda évite l'attaque!");
    }
}
