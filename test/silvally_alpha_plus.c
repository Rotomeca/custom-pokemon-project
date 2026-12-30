#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "test/overworld_script.h"
#include "test/test.h"

TEST("Systeme Alpha+ lets Silvally change form with a Memory, like Systeme Alpha")
{
    ZeroPlayerPartyMons();
    RUN_OVERWORLD_SCRIPT(
        givemon SPECIES_SILVALLY_NORMAL, 100, item=ITEM_FIRE_MEMORY, abilityNum=2;
        givemon SPECIES_SILVALLY_NORMAL, 100, item=ITEM_WATER_MEMORY, abilityNum=0;
    );

    EXPECT_EQ(GetMonAbility(&gParties[B_TRAINER_PLAYER][0]), ABILITY_SYSTEME_ALPHA_PLUS);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_SILVALLY_FIRE);
    EXPECT_EQ(GetMonAbility(&gParties[B_TRAINER_PLAYER][1]), ABILITY_RKS_SYSTEM);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPECIES), SPECIES_SILVALLY_WATER);
}

TEST("Type:0 Prototype evolves into Silvally with Systeme Alpha+, and Battle Armor into Systeme Alpha")
{
    struct Pokemon mon;
    u32 abilityNum = 0;
    enum Ability expectedBefore = ABILITY_NONE;
    enum Ability expectedAfter = ABILITY_NONE;

    PARAMETRIZE { abilityNum = 0; expectedBefore = ABILITY_BATTLE_ARMOR; expectedAfter = ABILITY_RKS_SYSTEM; }
    PARAMETRIZE { abilityNum = 2; expectedBefore = ABILITY_PROTOTYPE; expectedAfter = ABILITY_SYSTEME_ALPHA_PLUS; }

    CreateMon(&mon, SPECIES_TYPE_NULL, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&mon, MON_DATA_ABILITY_NUM, &abilityNum);
    u32 friendship = MAX_FRIENDSHIP;
    SetMonData(&mon, MON_DATA_FRIENDSHIP, &friendship);
    EXPECT_EQ(GetMonAbility(&mon), expectedBefore);

    enum Species target = GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO);
    EXPECT_EQ(target, SPECIES_SILVALLY_NORMAL);
    SetMonData(&mon, MON_DATA_SPECIES, &target);
    CalculateMonStats(&mon);
    EXPECT_EQ(GetMonAbility(&mon), expectedAfter);
}
