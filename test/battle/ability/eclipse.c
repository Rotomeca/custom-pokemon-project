#include "global.h"
#include "test/battle.h"

// Éclipse : bonus commun d'Astre Solaire et Astre Lunaire (pas un talent).
// Ciel Gris annule la météo (sinon soleil et Pleine Lune fausseraient les dégâts), mais pas Éclipse.

DOUBLE_BATTLE_TEST("Eclipse: Astre Solaire and Astre Lunaire on the same side boost their Rock and Psychic moves by 1.3x, not other types", s16 damage)
{
    enum Move move;
    enum Ability partnerAbility;
    PARAMETRIZE { move = MOVE_ROCK_THROW; partnerAbility = ABILITY_LEVITATE; }
    PARAMETRIZE { move = MOVE_ROCK_THROW; partnerAbility = ABILITY_ASTRE_LUNAIRE; }
    PARAMETRIZE { move = MOVE_CONFUSION;  partnerAbility = ABILITY_LEVITATE; }
    PARAMETRIZE { move = MOVE_CONFUSION;  partnerAbility = ABILITY_ASTRE_LUNAIRE; }
    PARAMETRIZE { move = MOVE_EMBER;      partnerAbility = ABILITY_LEVITATE; }
    PARAMETRIZE { move = MOVE_EMBER;      partnerAbility = ABILITY_ASTRE_LUNAIRE; }
    GIVEN {
        ASSUME(GetMoveType(MOVE_ROCK_THROW) == TYPE_ROCK);
        ASSUME(GetMoveType(MOVE_CONFUSION) == TYPE_PSYCHIC);
        ASSUME(GetMoveType(MOVE_EMBER) == TYPE_FIRE);
        PLAYER(SPECIES_SOLROCK) { Ability(ABILITY_ASTRE_SOLAIRE); }
        PLAYER(SPECIES_LUNATONE) { Ability(partnerAbility); }
        OPPONENT(SPECIES_PSYDUCK) { Ability(ABILITY_CLOUD_NINE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, move, target: opponentRight); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, playerLeft);
        HP_BAR(opponentRight, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.3), results[1].damage);
        EXPECT_MUL_EQ(results[2].damage, Q_4_12(1.3), results[3].damage);
        EXPECT_MUL_EQ(results[4].damage, Q_4_12(1.0), results[5].damage);
    }
}

DOUBLE_BATTLE_TEST("Eclipse ends when the partner faints", s16 damage)
{
    enum Ability partnerAbility;
    PARAMETRIZE { partnerAbility = ABILITY_LEVITATE; }
    PARAMETRIZE { partnerAbility = ABILITY_ASTRE_LUNAIRE; }
    GIVEN {
        PLAYER(SPECIES_SOLROCK) { Ability(ABILITY_ASTRE_SOLAIRE); Speed(10); }
        PLAYER(SPECIES_LUNATONE) { Ability(partnerAbility); HP(1); Speed(10); }
        OPPONENT(SPECIES_PSYDUCK) { Ability(ABILITY_CLOUD_NINE); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); }
    } WHEN {
        TURN {
            MOVE(opponentLeft, MOVE_SCRATCH, target: playerRight);
            MOVE(playerLeft, MOVE_ROCK_THROW, target: opponentRight);
        }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponentLeft);
        MESSAGE("Séléroc est K.O.!\p");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ROCK_THROW, playerLeft);
        HP_BAR(opponentRight, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.0), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Eclipse: in singles, replacing one Astre holder with the other raises its highest attacking stat by 1")
{
    u32 outgoing, incoming;
    PARAMETRIZE { outgoing = SPECIES_SOLROCK;  incoming = SPECIES_LUNATONE; } // Séléroc : Atq. Spé. 115 > Attaque 55
    PARAMETRIZE { outgoing = SPECIES_LUNATONE; incoming = SPECIES_SOLROCK; }  // Solaroc : Attaque 115 > Atq. Spé. 55
    GIVEN {
        ASSUME(GetSpeciesBaseSpAttack(SPECIES_LUNATONE) > GetSpeciesBaseAttack(SPECIES_LUNATONE));
        ASSUME(GetSpeciesBaseAttack(SPECIES_SOLROCK) > GetSpeciesBaseSpAttack(SPECIES_SOLROCK));
        PLAYER(outgoing) { Ability(outgoing == SPECIES_SOLROCK ? ABILITY_ASTRE_SOLAIRE : ABILITY_ASTRE_LUNAIRE); }
        PLAYER(incoming) { Ability(incoming == SPECIES_SOLROCK ? ABILITY_ASTRE_SOLAIRE : ABILITY_ASTRE_LUNAIRE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(player, 1); }
    } SCENE {
        ABILITY_POPUP(player, incoming == SPECIES_SOLROCK ? ABILITY_ASTRE_SOLAIRE : ABILITY_ASTRE_LUNAIRE);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
    } THEN {
        if (incoming == SPECIES_LUNATONE)
        {
            EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
            EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        }
        else
        {
            EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
            EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE);
        }
    }
}

SINGLE_BATTLE_TEST("Eclipse: in singles, a tie between Attack and Sp. Atk raises Attack")
{
    GIVEN {
        PLAYER(SPECIES_SOLROCK) { Ability(ABILITY_ASTRE_SOLAIRE); }
        PLAYER(SPECIES_LUNATONE) { Ability(ABILITY_ASTRE_LUNAIRE); Attack(100); SpAttack(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(player, 1); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Eclipse: in singles, no stat boost when the Astre holder is replaced after fainting")
{
    GIVEN {
        PLAYER(SPECIES_SOLROCK) { Ability(ABILITY_ASTRE_SOLAIRE); HP(1); }
        PLAYER(SPECIES_LUNATONE) { Ability(ABILITY_ASTRE_LUNAIRE); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); SEND_OUT(player, 1); }
    } SCENE {
        MESSAGE("Solaroc est K.O.!\p");
        ABILITY_POPUP(player, ABILITY_ASTRE_LUNAIRE);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE);
    }
}
