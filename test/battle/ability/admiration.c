#include "global.h"
#include "test/battle.h"

// Admiration : Régé-Force (1/3 des PV max en quittant le terrain) + Lovdisc prend les stats de base
// de Mamanbo quand elles sont plus hautes (Attaque 75 et Défense 80 ; le reste et les PV ne bougent pas).

ASSUMPTIONS
{
    ASSUME(GetSpeciesBaseStat(SPECIES_ALOMOMOLA, STAT_ATK) > GetSpeciesBaseStat(SPECIES_LUVDISC, STAT_ATK));
    ASSUME(GetSpeciesBaseStat(SPECIES_ALOMOMOLA, STAT_DEF) > GetSpeciesBaseStat(SPECIES_LUVDISC, STAT_DEF));
    ASSUME(GetSpeciesBaseStat(SPECIES_ALOMOMOLA, STAT_SPATK) <= GetSpeciesBaseStat(SPECIES_LUVDISC, STAT_SPATK));
    ASSUME(GetSpeciesBaseStat(SPECIES_ALOMOMOLA, STAT_SPDEF) <= GetSpeciesBaseStat(SPECIES_LUVDISC, STAT_SPDEF));
    ASSUME(GetSpeciesBaseStat(SPECIES_ALOMOMOLA, STAT_SPEED) <= GetSpeciesBaseStat(SPECIES_LUVDISC, STAT_SPEED));
    ASSUME(GetSpeciesAbility(SPECIES_LUVDISC, 1) == ABILITY_ADMIRATION);
}

SINGLE_BATTLE_TEST("Admiration raises Luvdisc's Attack and Defense to Alomomola's base stats")
{
    GIVEN {
        PLAYER(SPECIES_LUVDISC) { Ability(ABILITY_ADMIRATION); }
        PLAYER(SPECIES_LUVDISC) { Ability(ABILITY_SWIFT_SWIM); }
        OPPONENT(SPECIES_ALOMOMOLA); // Même niveau, IV, EV et nature : sert de référence
    } WHEN {
        TURN {}
    } THEN {
        EXPECT_GT(GetBattlerStatValue(B_BATTLER_0, STAT_ATK, player->ability), player->attack);
        EXPECT_GT(GetBattlerStatValue(B_BATTLER_0, STAT_DEF, player->ability), player->defense);
        EXPECT_EQ(GetBattlerStatValue(B_BATTLER_0, STAT_ATK, player->ability), opponent->attack);
        EXPECT_EQ(GetBattlerStatValue(B_BATTLER_0, STAT_DEF, player->ability), opponent->defense);
    }
}

SINGLE_BATTLE_TEST("Admiration leaves Luvdisc's other stats and HP unchanged")
{
    GIVEN {
        PLAYER(SPECIES_LUVDISC) { Ability(ABILITY_ADMIRATION); }
        PLAYER(SPECIES_LUVDISC) { Ability(ABILITY_SWIFT_SWIM); }
        OPPONENT(SPECIES_ALOMOMOLA);
    } WHEN {
        TURN {}
    } THEN {
        struct Pokemon *natural = &gParties[B_TRAINER_PLAYER][1];
        EXPECT_EQ(GetBattlerStatValue(B_BATTLER_0, STAT_SPATK, player->ability), GetMonData(natural, MON_DATA_SPATK));
        EXPECT_EQ(GetBattlerStatValue(B_BATTLER_0, STAT_SPDEF, player->ability), GetMonData(natural, MON_DATA_SPDEF));
        EXPECT_EQ(GetBattlerStatValue(B_BATTLER_0, STAT_SPEED, player->ability), player->speed);
        EXPECT_EQ(player->maxHP, GetMonData(natural, MON_DATA_MAX_HP));
        EXPECT_EQ(player->hp, player->maxHP);
    }
}

SINGLE_BATTLE_TEST("Admiration makes Luvdisc hit harder with physical moves", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SWIFT_SWIM; }
    PARAMETRIZE { ability = ABILITY_ADMIRATION; }
    GIVEN {
        PLAYER(SPECIES_LUVDISC) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GT(results[1].damage, results[0].damage);
    }
}

SINGLE_BATTLE_TEST("Admiration makes Luvdisc take less damage from physical moves", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SWIFT_SWIM; }
    PARAMETRIZE { ability = ABILITY_ADMIRATION; }
    GIVEN {
        PLAYER(SPECIES_LUVDISC) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_TACKLE); }
    } SCENE {
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_LT(results[1].damage, results[0].damage);
    }
}

SINGLE_BATTLE_TEST("Admiration heals 1/3 of max HP upon switching out")
{
    GIVEN {
        PLAYER(SPECIES_LUVDISC) { Ability(ABILITY_ADMIRATION); HP(1); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(player, 1); }
        TURN { SWITCH(player, 0); }
    } THEN {
        EXPECT_EQ(player->hp, 1 + player->maxHP / 3);
    }
}

SINGLE_BATTLE_TEST("Admiration loses both effects when the ability is suppressed")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_GASTRO_ACID) == EFFECT_GASTRO_ACID);
        PLAYER(SPECIES_LUVDISC) { Ability(ABILITY_ADMIRATION); HP(1); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_GASTRO_ACID); }
        TURN { SWITCH(player, 1); }
    } THEN {
        // Les stats redeviennent celles de Lovdisc
        EXPECT_EQ(GetBattlerStatValue(B_BATTLER_0, STAT_ATK, GetBattlerAbility(B_BATTLER_0)), player->attack);
        EXPECT_EQ(GetBattlerStatValue(B_BATTLER_0, STAT_DEF, GetBattlerAbility(B_BATTLER_0)), player->defense);
        // Et il n'y a plus de soin en sortant
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP), 1);
    }
}

SINGLE_BATTLE_TEST("Admiration on another species only heals")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_ADMIRATION); HP(1); }
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(player, 1); }
        TURN { SWITCH(player, 0); }
    } THEN {
        EXPECT_EQ(GetBattlerStatValue(B_BATTLER_0, STAT_ATK, ABILITY_ADMIRATION), player->attack);
        EXPECT_EQ(GetBattlerStatValue(B_BATTLER_0, STAT_DEF, ABILITY_ADMIRATION), player->defense);
        EXPECT_EQ(player->hp, 1 + player->maxHP / 3);
    }
}
