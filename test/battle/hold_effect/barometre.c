#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Barometre: the weather set by Castform lasts 8 turns")
{
    GIVEN {
        PLAYER(SPECIES_CASTFORM_NORMAL) { Item(ITEM_BAROMETRE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_RAIN_DANCE); }
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        MESSAGE("La pluie continue de tomber.");
        MESSAGE("La pluie continue de tomber.");
        MESSAGE("La pluie continue de tomber.");
        MESSAGE("La pluie continue de tomber.");
        MESSAGE("La pluie continue de tomber.");
        MESSAGE("La pluie continue de tomber.");
        MESSAGE("La pluie continue de tomber.");
        MESSAGE("La pluie s'est arrêtée.");
    }
}

SINGLE_BATTLE_TEST("Barometre: Sp. Atk x1.5 only once Castform is transformed", s16 damage)
{
    enum Item item = ITEM_NONE;
    bool32 transformed = FALSE;
    PARAMETRIZE { transformed = FALSE; item = ITEM_NONE; }
    PARAMETRIZE { transformed = FALSE; item = ITEM_BAROMETRE; }
    PARAMETRIZE { transformed = TRUE;  item = ITEM_NONE; }
    PARAMETRIZE { transformed = TRUE;  item = ITEM_BAROMETRE; }

    GIVEN {
        PLAYER(SPECIES_CASTFORM_NORMAL) { Ability(ABILITY_FORECAST); Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        if (transformed)
            TURN { MOVE(opponent, MOVE_RAIN_DANCE); }
        TURN { MOVE(player, MOVE_WATER_GUN, WITH_RNG(RNG_DAMAGE_MODIFIER, 0)); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
        EXPECT_MUL_EQ(results[2].damage, Q_4_12(1.5), results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Barometre: Speed x1.5 only once Castform is transformed", s32 speed)
{
    enum Item item = ITEM_NONE;
    bool32 transformed = FALSE;
    PARAMETRIZE { transformed = FALSE; item = ITEM_NONE; }
    PARAMETRIZE { transformed = FALSE; item = ITEM_BAROMETRE; }
    PARAMETRIZE { transformed = TRUE;  item = ITEM_NONE; }
    PARAMETRIZE { transformed = TRUE;  item = ITEM_BAROMETRE; }

    GIVEN {
        PLAYER(SPECIES_CASTFORM_NORMAL) { Ability(ABILITY_FORECAST); Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        if (transformed)
            TURN { MOVE(opponent, MOVE_RAIN_DANCE); }
        else
            TURN { MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        enum BattlerId battler = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        results[i].speed = GetBattlerTotalSpeedStat(battler, GetBattlerAbility(battler), GetBattlerHoldEffect(battler));
    } FINALLY {
        EXPECT_EQ(results[0].speed, results[1].speed);
        EXPECT_MUL_EQ(results[2].speed, Q_4_12(1.5), results[3].speed);
    }
}

SINGLE_BATTLE_TEST("Barometre cannot be knocked off Castform")
{
    GIVEN {
        PLAYER(SPECIES_CASTFORM_NORMAL) { Item(ITEM_BAROMETRE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_KNOCK_OFF); }
    } THEN {
        EXPECT_EQ(player->item, ITEM_BAROMETRE);
    }
}
