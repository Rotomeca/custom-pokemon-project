#include "global.h"
#include "test/battle.h"

// Astre Solaire : Lévitation + Sécheresse. Bonus Éclipse : test/battle/ability/eclipse.c

SINGLE_BATTLE_TEST("Astre Solaire makes the user immune to Ground moves")
{
    GIVEN {
        ASSUME(GetMoveType(MOVE_MUD_SLAP) == TYPE_GROUND);
        PLAYER(SPECIES_SOLROCK) { Ability(ABILITY_ASTRE_SOLAIRE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_MUD_SLAP); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ASTRE_SOLAIRE);
        MESSAGE("Ça n'affecte pas Solaroc…");
    } THEN {
        EXPECT_EQ(player->hp, player->maxHP);
    }
}

SINGLE_BATTLE_TEST("Astre Solaire loses its Ground immunity under Gravity")
{
    GIVEN {
        ASSUME(GetMoveType(MOVE_MUD_SLAP) == TYPE_GROUND);
        PLAYER(SPECIES_SOLROCK) { Ability(ABILITY_ASTRE_SOLAIRE); }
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

SINGLE_BATTLE_TEST("Astre Solaire sets up sun for 5 turns on switch-in")
{
    GIVEN {
        WITH_CONFIG(B_ABILITY_WEATHER, GEN_6);
        PLAYER(SPECIES_SOLROCK) { Ability(ABILITY_ASTRE_SOLAIRE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ASTRE_SOLAIRE);
        MESSAGE("Les rayons du soleil s'intensifient!");
        MESSAGE("Les rayons du soleil brillent.");
        MESSAGE("Les rayons du soleil brillent.");
        MESSAGE("Les rayons du soleil brillent.");
        MESSAGE("Les rayons du soleil brillent.");
        MESSAGE("Les rayons du soleil s'affaiblissent.");
    }
}

SINGLE_BATTLE_TEST("Astre Solaire sets up sun for 8 turns with Heat Rock")
{
    GIVEN {
        WITH_CONFIG(B_ABILITY_WEATHER, GEN_6);
        ASSUME(gItemsInfo[ITEM_HEAT_ROCK].holdEffect == HOLD_EFFECT_HEAT_ROCK);
        PLAYER(SPECIES_SOLROCK) { Ability(ABILITY_ASTRE_SOLAIRE); Item(ITEM_HEAT_ROCK); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ASTRE_SOLAIRE);
        MESSAGE("Les rayons du soleil brillent.");
        MESSAGE("Les rayons du soleil brillent.");
        MESSAGE("Les rayons du soleil brillent.");
        MESSAGE("Les rayons du soleil brillent.");
        MESSAGE("Les rayons du soleil brillent.");
        MESSAGE("Les rayons du soleil brillent.");
        MESSAGE("Les rayons du soleil brillent.");
        MESSAGE("Les rayons du soleil s'affaiblissent.");
    }
}
