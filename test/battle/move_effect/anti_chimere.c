#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Anti-Chimere has 80 power and is a normal Normal move on other Pokemon")
{
    s16 antiChimere, strength;
    GIVEN {
        ASSUME(GetMovePower(MOVE_ANTI_CHIMERE) == 80);
        ASSUME(GetMovePower(MOVE_STRENGTH) == 80);
        ASSUME(GetMoveType(MOVE_STRENGTH) == TYPE_NORMAL);
        PLAYER(SPECIES_SILVALLY_NORMAL);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_ANTI_CHIMERE); }
        TURN { MOVE(player, MOVE_STRENGTH); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &antiChimere);
        HP_BAR(opponent, captureDamage: &strength);
    } THEN {
        EXPECT_EQ(antiChimere, strength);
    }
}

SINGLE_BATTLE_TEST("Anti-Chimere has doubled power against an Ultra Beast")
{
    s16 antiChimere, strength;
    GIVEN {
        ASSUME(gSpeciesInfo[SPECIES_PHEROMOSA].isUltraBeast);
        PLAYER(SPECIES_SILVALLY_NORMAL) { Level(20); }
        OPPONENT(SPECIES_PHEROMOSA);
    } WHEN {
        TURN { MOVE(player, MOVE_ANTI_CHIMERE); }
        TURN { MOVE(player, MOVE_STRENGTH); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &antiChimere);
        HP_BAR(opponent, captureDamage: &strength);
    } THEN {
        EXPECT_MUL_EQ(strength, Q_4_12(2.0), antiChimere);
    }
}

SINGLE_BATTLE_TEST("Anti-Chimere ignores type resistances of an Ultra Beast")
{
    s16 antiChimere, strength;
    GIVEN {
        ASSUME(gSpeciesInfo[SPECIES_CELESTEELA].isUltraBeast);
        ASSUME(GetSpeciesType(SPECIES_CELESTEELA, 0) == TYPE_STEEL);
        PLAYER(SPECIES_SILVALLY_NORMAL) { Level(20); }
        OPPONENT(SPECIES_CELESTEELA);
    } WHEN {
        TURN { MOVE(player, MOVE_ANTI_CHIMERE); }
        TURN { MOVE(player, MOVE_STRENGTH); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &antiChimere);
        HP_BAR(opponent, captureDamage: &strength);
    } THEN {
        // x2 de puissance et x2 car la résistance Acier (x0,5) est ignorée
        EXPECT_MUL_EQ(strength, Q_4_12(4.0), antiChimere);
    }
}

SINGLE_BATTLE_TEST("Anti-Chimere ignores type immunities of an Ultra Beast")
{
    GIVEN {
        ASSUME(gSpeciesInfo[SPECIES_BLACEPHALON].isUltraBeast);
        ASSUME(GetSpeciesType(SPECIES_BLACEPHALON, 1) == TYPE_GHOST);
        PLAYER(SPECIES_SILVALLY_NORMAL);
        OPPONENT(SPECIES_BLACEPHALON);
    } WHEN {
        TURN { MOVE(player, MOVE_ANTI_CHIMERE); }
    } SCENE {
        HP_BAR(opponent);
    }
}

SINGLE_BATTLE_TEST("Anti-Chimere is still stopped by the Ghost type of a normal Pokemon")
{
    GIVEN {
        PLAYER(SPECIES_SILVALLY_NORMAL);
        OPPONENT(SPECIES_GASTLY);
    } WHEN {
        TURN { MOVE(player, MOVE_ANTI_CHIMERE); }
    } SCENE {
        NONE_OF { HP_BAR(opponent); }
    }
}
