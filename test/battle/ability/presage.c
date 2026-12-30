#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Presage reveals the strongest move and takes half damage from it the first time only")
{
    s16 first, second;
    GIVEN {
        ASSUME(GetMovePower(MOVE_STRENGTH) > GetMovePower(MOVE_TACKLE));
        PLAYER(SPECIES_ABSOL) { Ability(ABILITY_PRESAGE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_STRENGTH, MOVE_TACKLE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_STRENGTH); }
        TURN { MOVE(opponent, MOVE_STRENGTH); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_PRESAGE);
        HP_BAR(player, captureDamage: &first);
        HP_BAR(player, captureDamage: &second);
    } THEN {
        EXPECT_MUL_EQ(first, Q_4_12(2.0), second);
    }
}

SINGLE_BATTLE_TEST("Presage does not reduce other moves")
{
    s16 first, second;
    GIVEN {
        PLAYER(SPECIES_ABSOL) { Ability(ABILITY_PRESAGE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_STRENGTH, MOVE_TACKLE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_TACKLE); }
        TURN { MOVE(opponent, MOVE_TACKLE); }
    } SCENE {
        HP_BAR(player, captureDamage: &first);
        HP_BAR(player, captureDamage: &second);
    } THEN {
        EXPECT_EQ(first, second);
    }
}

SINGLE_BATTLE_TEST("Presage reduction is lost when Absol Mega Evolves before being hit")
{
    s16 first, second;
    GIVEN {
        PLAYER(SPECIES_ABSOL) { Ability(ABILITY_PRESAGE); Item(ITEM_ABSOLITE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_STRENGTH, MOVE_TACKLE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_STRENGTH); }
        TURN { MOVE(opponent, MOVE_STRENGTH); }
    } SCENE {
        HP_BAR(player, captureDamage: &first);
        HP_BAR(player, captureDamage: &second);
    } THEN {
        EXPECT_EQ(first, second);
    }
}

SINGLE_BATTLE_TEST("Presage is the second ability of Absol")
{
    ASSUME(GetSpeciesAbility(SPECIES_ABSOL, 1) == ABILITY_PRESAGE);
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    }
}
