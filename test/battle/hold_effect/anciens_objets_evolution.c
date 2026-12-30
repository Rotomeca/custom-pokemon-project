#include "global.h"
#include "test/battle.h"

// Anciens objets d'évolution : x1,2 sur leur type pour tout le monde, x1,3 pour le Pokémon qu'ils faisaient évoluer.
static const struct
{
    enum Item item;
    enum Species species;
    enum Move move;
} sOldEvolutionItems[] =
{
    { ITEM_METAL_COAT,    SPECIES_STEELIX,    MOVE_METAL_CLAW },
    { ITEM_METAL_COAT,    SPECIES_SCIZOR,     MOVE_METAL_CLAW },
    { ITEM_DRAGON_SCALE,  SPECIES_KINGDRA,    MOVE_DRAGON_BREATH },
    { ITEM_ELECTIRIZER,   SPECIES_ELECTIVIRE, MOVE_THUNDER_SHOCK },
    { ITEM_MAGMARIZER,    SPECIES_MAGMORTAR,  MOVE_EMBER },
    { ITEM_REAPER_CLOTH,  SPECIES_DUSKNOIR,   MOVE_SHADOW_PUNCH },
    { ITEM_PROTECTOR,     SPECIES_RHYPERIOR,  MOVE_ROCK_THROW },
    { ITEM_UPGRADE,       SPECIES_PORYGON2,   MOVE_SCRATCH },
    { ITEM_DUBIOUS_DISC,  SPECIES_PORYGON_Z,  MOVE_SCRATCH },
    { ITEM_SACHET,        SPECIES_AROMATISSE, MOVE_DISARMING_VOICE },
    { ITEM_WHIPPED_DREAM, SPECIES_SLURPUFF,   MOVE_DISARMING_VOICE },
    { ITEM_PRISM_SCALE,   SPECIES_MILOTIC,    MOVE_WATER_GUN },
    { ITEM_DEEP_SEA_TOOTH, SPECIES_HUNTAIL,   MOVE_WATER_GUN },
    { ITEM_DEEP_SEA_SCALE, SPECIES_GOREBYSS,  MOVE_WATER_GUN },
};

SINGLE_BATTLE_TEST("Old evolution items give x1.3 to the Pokemon they used to evolve", s16 damage)
{
    enum Item item = ITEM_NONE;
    enum Species species = SPECIES_NONE;
    enum Move move = MOVE_NONE;

    for (u32 j = 0; j < ARRAY_COUNT(sOldEvolutionItems); j++)
    {
        PARAMETRIZE { item = ITEM_NONE;                  species = sOldEvolutionItems[j].species; move = sOldEvolutionItems[j].move; }
        PARAMETRIZE { item = sOldEvolutionItems[j].item; species = sOldEvolutionItems[j].species; move = sOldEvolutionItems[j].move; }
    }

    GIVEN {
        PLAYER(species) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move, WITH_RNG(RNG_DAMAGE_MODIFIER, 0)); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        for (u32 j = 0; j < ARRAY_COUNT(sOldEvolutionItems); j++)
            EXPECT_MUL_EQ(results[j*2].damage, Q_4_12(1.3), results[(j*2)+1].damage);
    }
}

SINGLE_BATTLE_TEST("Old evolution items give x1.2 to any other Pokemon, on their type only", s16 damage)
{
    enum Item item = ITEM_NONE;
    enum Move move = MOVE_NONE;

    for (u32 j = 0; j < ARRAY_COUNT(sOldEvolutionItems); j++)
    {
        PARAMETRIZE { item = ITEM_NONE;                  move = sOldEvolutionItems[j].move; }
        PARAMETRIZE { item = sOldEvolutionItems[j].item; move = sOldEvolutionItems[j].move; }
    }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move, WITH_RNG(RNG_DAMAGE_MODIFIER, 0)); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        for (u32 j = 0; j < ARRAY_COUNT(sOldEvolutionItems); j++)
        {
            // Dent et Écaille Océan ne boostent que Serpang et Rosabyss, pas les autres.
            if (sOldEvolutionItems[j].item == ITEM_DEEP_SEA_TOOTH || sOldEvolutionItems[j].item == ITEM_DEEP_SEA_SCALE)
                EXPECT_EQ(results[j*2].damage, results[(j*2)+1].damage);
            else
                EXPECT_MUL_EQ(results[j*2].damage, Q_4_12(1.2), results[(j*2)+1].damage);
        }
    }
}

SINGLE_BATTLE_TEST("Old evolution items do not boost other types", s16 damage)
{
    enum Item item = ITEM_NONE;

    PARAMETRIZE { item = ITEM_NONE; }
    PARAMETRIZE { item = ITEM_METAL_COAT; }
    PARAMETRIZE { item = ITEM_PROTECTOR; }

    GIVEN {
        PLAYER(SPECIES_STEELIX) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
        EXPECT_EQ(results[0].damage, results[2].damage);
    }
}
