#include "global.h"
#include "test/battle.h"

// Cœur Tendre : quand le porteur quitte le terrain vivant, son remplaçant direct récupère 25 % de ses PV max,
// à l'entrée et avant les dégâts des pièges. Si le remplaçant a tous ses PV, l'effet est perdu.

SINGLE_BATTLE_TEST("Coeur Tendre heals 25% of the replacement's max HP after a switch")
{
    GIVEN {
        PLAYER(SPECIES_LUVDISC) { Ability(ABILITY_COEUR_TENDRE); }
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(player, 1); }
    } SCENE {
        SWITCH_OUT_MESSAGE("Lovdisc");
        SEND_IN_MESSAGE("Qulbutoké");
        MESSAGE("Cœur Tendre réconforte Qulbutoké!");
    } THEN {
        EXPECT_EQ(player->hp, 1 + player->maxHP / 4);
    }
}

SINGLE_BATTLE_TEST("Coeur Tendre heals the replacement after a hit escape move")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_U_TURN) == EFFECT_HIT_ESCAPE);
        PLAYER(SPECIES_LUVDISC) { Ability(ABILITY_COEUR_TENDRE); }
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_U_TURN); SEND_OUT(player, 1); }
    } SCENE {
        MESSAGE("Cœur Tendre réconforte Qulbutoké!");
    } THEN {
        EXPECT_EQ(player->hp, 1 + player->maxHP / 4);
    }
}

SINGLE_BATTLE_TEST("Coeur Tendre heals the replacement after a forced switch")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_ROAR) == EFFECT_ROAR);
        PLAYER(SPECIES_LUVDISC) { Ability(ABILITY_COEUR_TENDRE); }
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_ROAR); }
    } SCENE {
        MESSAGE("Cœur Tendre réconforte Qulbutoké!");
    } THEN {
        EXPECT_EQ(player->hp, 1 + player->maxHP / 4);
    }
}

SINGLE_BATTLE_TEST("Coeur Tendre does not heal the replacement after the bearer fainted")
{
    GIVEN {
        PLAYER(SPECIES_LUVDISC) { Ability(ABILITY_COEUR_TENDRE); HP(1); }
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_POUND); SEND_OUT(player, 1); }
    } SCENE {
        NOT MESSAGE("Cœur Tendre réconforte Qulbutoké!");
    } THEN {
        EXPECT_EQ(player->hp, 1);
    }
}

SINGLE_BATTLE_TEST("Coeur Tendre is lost if the replacement already has full HP")
{
    GIVEN {
        PLAYER(SPECIES_LUVDISC) { Ability(ABILITY_COEUR_TENDRE); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(player, 1); }
    } SCENE {
        NOT MESSAGE("Cœur Tendre réconforte Qulbutoké!");
    } THEN {
        EXPECT(!gBattleStruct->coeurTendrePending[B_BATTLER_0]);
    }
}

SINGLE_BATTLE_TEST("Coeur Tendre heals the replacement before entry hazards")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_STEALTH_ROCK) == EFFECT_STEALTH_ROCK);
        PLAYER(SPECIES_LUVDISC) { Ability(ABILITY_COEUR_TENDRE); }
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_STEALTH_ROCK); }
        TURN { SWITCH(player, 1); }
    } SCENE {
        MESSAGE("Cœur Tendre réconforte Qulbutoké!");
        MESSAGE("Des pierres pointues transpercent Qulbutoké!");
    } THEN {
        EXPECT_GT(player->hp, 1);
    }
}

DOUBLE_BATTLE_TEST("Coeur Tendre only heals the direct replacement in a double battle")
{
    GIVEN {
        PLAYER(SPECIES_LUVDISC) { Ability(ABILITY_COEUR_TENDRE); }
        PLAYER(SPECIES_WYNAUT) { HP(1); }
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(playerLeft, 2); }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_HP), 1 + GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_MAX_HP) / 4);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HP), 1);
    }
}
