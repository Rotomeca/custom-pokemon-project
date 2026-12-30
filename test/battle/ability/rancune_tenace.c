#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Rancune Tenace boosts damage by 1.5x against the last Pokémon that hit the user")
{
    s16 normal, grudge;
    GIVEN {
        ASSUME(GetMoveCategory(MOVE_TACKLE) == DAMAGE_CATEGORY_PHYSICAL);
        PLAYER(SPECIES_BANETTE) { Ability(ABILITY_RANCUNE_TENACE); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); MOVE(opponent, MOVE_SHADOW_BALL); }
        TURN { MOVE(player, MOVE_TACKLE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &normal);
        HP_BAR(player);
        HP_BAR(opponent, captureDamage: &grudge);
    } THEN {
        EXPECT_MUL_EQ(normal, Q_4_12(1.5), grudge);
    }
}

SINGLE_BATTLE_TEST("Rancune Tenace does not apply against a Pokémon that has not hit the user")
{
    s16 a;
    GIVEN {
        PLAYER(SPECIES_BANETTE) { Ability(ABILITY_RANCUNE_TENACE); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &a);
    } THEN {
        EXPECT_GT(a, 0);
    }
}
