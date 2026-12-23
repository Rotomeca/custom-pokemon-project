#include "global.h"
#include "test/test.h"
#include "battle.h"
#include "battle_main.h"
#include "item.h"
#include "malloc.h"
#include "pokemon.h"
#include "constants/items.h"

TEST("Late game trainers get a Z crystal, and on Victory Road a second gimmick")
{
    u32 preferMega;
    PARAMETRIZE { preferMega = TRUE; }
    PARAMETRIZE { preferMega = FALSE; }

    struct Pokemon *party = Alloc(PARTY_SIZE * sizeof(struct Pokemon));
    gBattleStruct = AllocZeroed(sizeof(*gBattleStruct));
    CreateMon(&party[0], SPECIES_GYARADOS, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&party[1], SPECIES_ZIGZAGOON, 50, 0, OTID_STRUCT_PLAYER_ID);
    GiveMonInitialMoveset(&party[0]);
    GiveMonInitialMoveset(&party[1]);

    AddLateGameGimmicks(party, 2, TRUE, preferMega);

    EXPECT_EQ(GetItemHoldEffect(GetMonData(&party[1], MON_DATA_HELD_ITEM)), HOLD_EFFECT_Z_CRYSTAL);
    if (preferMega)
        EXPECT_EQ(GetMonData(&party[0], MON_DATA_HELD_ITEM), ITEM_GYARADOSITE);
    else
        EXPECT(gBattleStruct->opponentMonCanTera == 1);

    Free(gBattleStruct);
    gBattleStruct = NULL;
    Free(party);
}
