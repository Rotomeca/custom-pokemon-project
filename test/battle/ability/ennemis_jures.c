#include "global.h"
#include "test/battle.h"

// ---------------------------------------------------------------------------
// Dégâts ×1,5 contre le rival
// ---------------------------------------------------------------------------

SINGLE_BATTLE_TEST("Ennemis Jurés multiplie les dégâts par 1,5 contre le rival", s16 damage)
{
    enum Species attacker, defender;
    enum Ability ability;
    PARAMETRIZE { attacker = SPECIES_ZANGOOSE; defender = SPECIES_SEVIPER;  ability = ABILITY_IMMUNITY; }
    PARAMETRIZE { attacker = SPECIES_ZANGOOSE; defender = SPECIES_SEVIPER;  ability = ABILITY_ENNEMIS_JUREES_MANGRIFF; }
    PARAMETRIZE { attacker = SPECIES_SEVIPER;  defender = SPECIES_ZANGOOSE; ability = ABILITY_SHED_SKIN; }
    PARAMETRIZE { attacker = SPECIES_SEVIPER;  defender = SPECIES_ZANGOOSE; ability = ABILITY_ENNEMIS_JUREES_SEVIPER; }
    GIVEN {
        PLAYER(attacker) { Ability(ability); }
        OPPONENT(defender);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(1.5), results[1].damage); // Mangriff -> Séviper
        EXPECT_MUL_EQ(results[2].damage, UQ_4_12(1.5), results[3].damage); // Séviper -> Mangriff
    }
}

SINGLE_BATTLE_TEST("Ennemis Jurés ne change pas les dégâts contre un autre Pokémon", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_IMMUNITY; }
    PARAMETRIZE { ability = ABILITY_ENNEMIS_JUREES_MANGRIFF; }
    GIVEN {
        PLAYER(SPECIES_ZANGOOSE) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Ennemis Jurés ne booste pas les dégâts si le talent est neutralisé par Suc Digestif", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_IMMUNITY; }
    PARAMETRIZE { ability = ABILITY_ENNEMIS_JUREES_MANGRIFF; }
    GIVEN {
        PLAYER(SPECIES_ZANGOOSE) { Ability(ability); }
        OPPONENT(SPECIES_SEVIPER);
    } WHEN {
        TURN { MOVE(opponent, MOVE_GASTRO_ACID); }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

// ---------------------------------------------------------------------------
// Boost après K.O.
// ---------------------------------------------------------------------------

SINGLE_BATTLE_TEST("Ennemis Jurés augmente l'Attaque d'un cran après le K.O. d'un Pokémon quelconque")
{
    GIVEN {
        PLAYER(SPECIES_ZANGOOSE) { Ability(ABILITY_ENNEMIS_JUREES_MANGRIFF); } // Atq 125 > Atq Spé 40
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); SEND_OUT(opponent, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ABILITY_POPUP(player, ABILITY_ENNEMIS_JUREES_MANGRIFF);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Ennemis Jurés augmente l'Attaque de deux crans après le K.O. du rival")
{
    GIVEN {
        PLAYER(SPECIES_ZANGOOSE) { Ability(ABILITY_ENNEMIS_JUREES_MANGRIFF); }
        OPPONENT(SPECIES_SEVIPER) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); SEND_OUT(opponent, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ABILITY_POPUP(player, ABILITY_ENNEMIS_JUREES_MANGRIFF);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 2);
    }
}

SINGLE_BATTLE_TEST("Ennemis Jurés augmente l'Attaque Spéciale si c'est la meilleure stat offensive")
{
    GIVEN {
        // Séviper : Atq 110 = Atq Spé 110, la nature Modeste fait passer l'Atq Spé devant
        PLAYER(SPECIES_SEVIPER) { Ability(ABILITY_ENNEMIS_JUREES_SEVIPER); Nature(NATURE_MODEST); }
        OPPONENT(SPECIES_ZANGOOSE) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); SEND_OUT(opponent, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ABILITY_POPUP(player, ABILITY_ENNEMIS_JUREES_SEVIPER);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

DOUBLE_BATTLE_TEST("Ennemis Jurés cumule les boosts en cas de K.O. multiples (rival +2, autre +1)")
{
    GIVEN {
        ASSUME(GetMoveTarget(MOVE_EARTHQUAKE) == TARGET_FOES_AND_ALLY);
        PLAYER(SPECIES_ZANGOOSE) { Ability(ABILITY_ENNEMIS_JUREES_MANGRIFF); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_SEVIPER) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerRight, MOVE_PROTECT); MOVE(playerLeft, MOVE_EARTHQUAKE); SEND_OUT(opponentLeft, 2); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EARTHQUAKE, playerLeft);
        ABILITY_POPUP(playerLeft, ABILITY_ENNEMIS_JUREES_MANGRIFF);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, playerLeft);
    } THEN {
        EXPECT_EQ(playerLeft->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 3);
    }
}

SINGLE_BATTLE_TEST("Ennemis Jurés ne se déclenche pas si le rival tombe à cause de dégâts indirects")
{
    GIVEN {
        PLAYER(SPECIES_ZANGOOSE) { Ability(ABILITY_ENNEMIS_JUREES_MANGRIFF); }
        OPPONENT(SPECIES_SEVIPER) { HP(1); Status1(STATUS1_BURN); Ability(ABILITY_INFILTRATOR); } // pas Mue (soin aléatoire)
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); SEND_OUT(opponent, 1); }
    } SCENE {
        NONE_OF {
            ABILITY_POPUP(player, ABILITY_ENNEMIS_JUREES_MANGRIFF);
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
        }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}
