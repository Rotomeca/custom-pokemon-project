#include "global.h"
#include "test/battle.h"

// Astre Lunaire : Lévitation + Pleine Lune à l'entrée (durée : test/battle/weather/full_moon.c).
// Bonus Éclipse : test/battle/ability/eclipse.c

SINGLE_BATTLE_TEST("Astre Lunaire makes the user immune to Ground moves")
{
    GIVEN {
        ASSUME(GetMoveType(MOVE_MUD_SLAP) == TYPE_GROUND);
        PLAYER(SPECIES_LUNATONE) { Ability(ABILITY_ASTRE_LUNAIRE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_MUD_SLAP); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ASTRE_LUNAIRE);
        MESSAGE("Ça n'affecte pas Séléroc…");
    } THEN {
        EXPECT_EQ(player->hp, player->maxHP);
    }
}

SINGLE_BATTLE_TEST("Astre Lunaire loses its Ground immunity under Gravity")
{
    GIVEN {
        ASSUME(GetMoveType(MOVE_MUD_SLAP) == TYPE_GROUND);
        PLAYER(SPECIES_LUNATONE) { Ability(ABILITY_ASTRE_LUNAIRE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_GRAVITY); }
        TURN { MOVE(opponent, MOVE_MUD_SLAP); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_GRAVITY, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_MUD_SLAP, opponent);
        HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Astre Lunaire sets up a Full Moon on switch-in")
{
    GIVEN {
        PLAYER(SPECIES_LUNATONE) { Ability(ABILITY_ASTRE_LUNAIRE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ASTRE_LUNAIRE);
        MESSAGE("La pleine lune se lève!");
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_FULL_MOON);
    }
}
