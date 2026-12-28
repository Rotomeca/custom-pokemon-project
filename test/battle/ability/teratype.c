#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Debut Simple changes Terapagos after Tera Starstorm")
{
    GIVEN {
        PLAYER(SPECIES_TERAPAGOS) { Ability(ABILITY_DEBUT_SIMPLE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TERA_STARSTORM); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TERA_STARSTORM, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_TERAPAGOS_TERASTAL);
        EXPECT_EQ(player->ability, ABILITY_TERA_SHELL);
    }
}

SINGLE_BATTLE_TEST("Teraform Zero clears the weather then becomes Teratype")
{
    u32 move;
    PARAMETRIZE { move = MOVE_RAIN_DANCE; }
    PARAMETRIZE { move = MOVE_CELEBRATE; }

    GIVEN {
        PLAYER(SPECIES_TERAPAGOS) { Ability(ABILITY_TERA_SHIFT); TeraType(TYPE_STELLAR); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, move); }
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_TERA); }
    } SCENE {
        MESSAGE("La table des types est inversée!");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_TERAPAGOS_STELLAR);
        EXPECT_EQ(player->ability, ABILITY_TERATYPE);
        EXPECT_EQ(gBattleWeather, 0);
    }
}

SINGLE_BATTLE_TEST("Teratype inverts the type chart while on the field")
{
    GIVEN {
        PLAYER(SPECIES_TERAPAGOS) { Ability(ABILITY_TERA_SHIFT); TeraType(TYPE_STELLAR); }
        OPPONENT(SPECIES_GENGAR);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_TERA); }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        HP_BAR(opponent);
    }
}
