#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Toupie: on entry, one of the five stats is excluded")
{
    GIVEN {
        PLAYER(SPECIES_SPINDA) { Item(ITEM_TOUPIE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_HELD_ITEM_EFFECT, player);
    } THEN {
        EXPECT(player->volatiles.toupieExcludedStat != 0);
    }
}

static u32 sExcluded[8];

SINGLE_BATTLE_TEST("Toupie: Attack x1.5 unless it is the excluded stat", s16 damage)
{
    enum Item item = ITEM_NONE;
    // Plusieurs tirages : la stat exclue est aléatoire, on la relit à la fin.
    PARAMETRIZE { item = ITEM_NONE; }
    for (u32 j = 0; j < 7; j++)
        PARAMETRIZE { item = ITEM_TOUPIE; }

    GIVEN {
        PLAYER(SPECIES_SPINDA) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE, WITH_RNG(RNG_DAMAGE_MODIFIER, 0)); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } THEN {
        sExcluded[i] = player->volatiles.toupieExcludedStat;
    } FINALLY {
        for (u32 j = 1; j < 8; j++)
        {
            if (sExcluded[j] == 1) // Attaque exclue
                EXPECT_EQ(results[0].damage, results[j].damage);
            else
                EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.5), results[j].damage);
        }
    }
}

SINGLE_BATTLE_TEST("Toupie has no effect on another Pokemon", s16 damage)
{
    enum Item item = ITEM_NONE;
    PARAMETRIZE { item = ITEM_NONE; }
    PARAMETRIZE { item = ITEM_TOUPIE; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE, WITH_RNG(RNG_DAMAGE_MODIFIER, 0)); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}
