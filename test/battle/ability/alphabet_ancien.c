#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Alphabet Ancien: Hidden Power has 120 power and always gets STAB")
{
    s16 ancient, normal;
    GIVEN {
        ASSUME(GetMovePower(MOVE_HIDDEN_POWER) == 60);
        PLAYER(SPECIES_UNOWN) { Ability(ABILITY_ALPHABET_ANCIEN); HPIV(31); AttackIV(31); DefenseIV(31); SpAttackIV(31); SpDefenseIV(31); SpeedIV(31); }
        PLAYER(SPECIES_UNOWN) { Ability(ABILITY_LEVITATE); HPIV(31); AttackIV(31); DefenseIV(31); SpAttackIV(31); SpDefenseIV(31); SpeedIV(31); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_HIDDEN_POWER); }
        TURN { SWITCH(player, 1); }
        TURN { MOVE(player, MOVE_HIDDEN_POWER); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &ancient);
        HP_BAR(opponent, captureDamage: &normal);
    } THEN {
        // Puissance x2 et STAB x1,5 (les deux types sont super efficaces sur Psy), à l'arrondi près
        EXPECT_GT(ancient * 100, normal * 290);
        EXPECT_LT(ancient * 100, normal * 310);
    }
}

SINGLE_BATTLE_TEST("Alphabet Ancien: Hidden Power takes the most effective type against the target")
{
    GIVEN {
        PLAYER(SPECIES_UNOWN) { Ability(ABILITY_ALPHABET_ANCIEN); }
        OPPONENT(SPECIES_FERROTHORN);
    } WHEN {
        TURN { MOVE(player, MOVE_HIDDEN_POWER); }
    } THEN {
        gBattlerTarget = B_BATTLER_1;
        EXPECT_EQ(GetDynamicMoveType(GetBattlerMon(B_BATTLER_0), MOVE_HIDDEN_POWER, B_BATTLER_0, MON_IN_BATTLE) & 0x3F, TYPE_FIRE);
    }
}

SINGLE_BATTLE_TEST("Alphabet Ancien: Hidden Power is Psychic when Psychic ties for the most effective type")
{
    GIVEN {
        ASSUME(GetSpeciesType(SPECIES_GENGAR, 0) == TYPE_GHOST);
        ASSUME(GetSpeciesType(SPECIES_GENGAR, 1) == TYPE_POISON);
        PLAYER(SPECIES_UNOWN) { Ability(ABILITY_ALPHABET_ANCIEN); }
        OPPONENT(SPECIES_GENGAR);
    } WHEN {
        TURN { MOVE(player, MOVE_HIDDEN_POWER); }
    } THEN {
        gBattlerTarget = B_BATTLER_1;
        EXPECT_EQ(GetDynamicMoveType(GetBattlerMon(B_BATTLER_0), MOVE_HIDDEN_POWER, B_BATTLER_0, MON_IN_BATTLE) & 0x3F, TYPE_PSYCHIC);
    }
}

SINGLE_BATTLE_TEST("Alphabet Ancien is the hidden ability of Unown")
{
    ASSUME(GetSpeciesAbility(SPECIES_UNOWN, 0) == ABILITY_LEVITATE);
    ASSUME(GetSpeciesAbility(SPECIES_UNOWN, 2) == ABILITY_ALPHABET_ANCIEN);
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    }
}
