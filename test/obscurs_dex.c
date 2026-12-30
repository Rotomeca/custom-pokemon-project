#include "global.h"
#include "test/test.h"
#include "pokemon.h"
#include "script_pokemon_util.h"
#include "shadow.h"
#include "event_data.h"
#include "pokemon_storage_system.h"
#include "constants/party_menu.h"

TEST("Obscurs Dex : Mordudor est Obscur dès qu'il est donné, puis Purifié")
{
    ZeroPlayerPartyMons();
    EXPECT_EQ(GetObscursDexState(SHADOW_ID_MORDUDOR), OBSCURS_DEX_UNKNOWN);
    GiveMordudorObscur();
    EXPECT_EQ(GetObscursDexState(SHADOW_ID_MORDUDOR), OBSCURS_DEX_SHADOW);

    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    ReduceMonHeartGauge(mon, SHADOW_HEART_GAUGE_MAX);
    PurifyMon(mon);
    EXPECT_EQ(GetObscursDexState(SHADOW_ID_MORDUDOR), OBSCURS_DEX_PURIFIED);
    EXPECT_EQ(CountObscursDexPurified(), 1);
}

TEST("Purification : le Pokémon reçoit le Ruban National, comme dans Pokémon XD")
{
    ZeroPlayerPartyMons();
    GiveMordudorObscur();
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];

    EXPECT(!GetMonData(mon, MON_DATA_NATIONAL_RIBBON));
    ReduceMonHeartGauge(mon, SHADOW_HEART_GAUGE_MAX);
    PurifyMon(mon);
    EXPECT(GetMonData(mon, MON_DATA_NATIONAL_RIBBON));
}

TEST("Célébi : refuse tant que la jauge n'est pas vide, puis purifie un Pokémon de l'équipe")
{
    ZeroPlayerPartyMons();
    GiveMordudorObscur();
    gSpecialVar_0x8004 = 0;

    EXPECT_EQ(GetPurifyBlockReason(), PURIFY_GAUGE_NOT_EMPTY);
    ReduceMonHeartGauge(&gParties[B_TRAINER_PLAYER][0], SHADOW_HEART_GAUGE_MAX);
    EXPECT_EQ(GetPurifyBlockReason(), PURIFY_OK);
    PurifyChosenMon();
    EXPECT(!IsMonShadow(&gParties[B_TRAINER_PLAYER][0]));
    EXPECT_EQ(GetPurifyBlockReason(), PURIFY_NOT_SHADOW);
}

TEST("Célébi : purifie un Pokémon Obscur rangé dans le PC")
{
    struct Pokemon mon;
    struct BoxPokemon *boxMon;

    ZeroPlayerPartyMons();
    GiveMordudorObscur();
    mon = gParties[B_TRAINER_PLAYER][0];
    ReduceMonHeartGauge(&mon, SHADOW_HEART_GAUGE_MAX);
    boxMon = GetBoxedMonPtr(0, 0);
    *boxMon = mon.box;
    gSpecialVar_0x8004 = PC_MON_CHOSEN;
    gSpecialVar_MonBoxId = 0;
    gSpecialVar_MonBoxPos = 0;

    EXPECT_EQ(GetPurifyBlockReason(), PURIFY_OK);
    PurifyChosenMon();
    EXPECT(!IsBoxMonShadow(boxMon));
    EXPECT(GetBoxMonData(boxMon, MON_DATA_NATIONAL_RIBBON));
}

TEST("Célébi : Rayquaza et Sylveroy demandent un Kraknoix aux yeux dorés")
{
    ZeroPlayerPartyMons();
    GiveMordudorObscur();
    gSpecialVar_0x8004 = 0;
    ReduceMonHeartGauge(&gParties[B_TRAINER_PLAYER][0], SHADOW_HEART_GAUGE_MAX);
    u32 id = SHADOW_ID_SYLVEROY;
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SHADOW_ID, &id);

    EXPECT_EQ(GetPurifyBlockReason(), PURIFY_NEEDS_GOLDEN_EYES);
    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_TRAPINCH_GOLD, 10, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetPurifyBlockReason(), PURIFY_OK);
}

TEST("Appel du Prof. If : le premier Obscur autre que Mordudor le déclenche")
{
    FlagClear(FLAG_CELEBI_CALL_PENDING);
    FlagClear(FLAG_CELEBI_CALL_DONE);
    ZeroPlayerPartyMons();
    GiveMordudorObscur();
    EXPECT(!FlagGet(FLAG_CELEBI_CALL_PENDING));

    NoteMonInObscursDex(&gParties[B_TRAINER_PLAYER][0], OBSCURS_DEX_SHADOW);
    EXPECT(!FlagGet(FLAG_CELEBI_CALL_PENDING));

    u32 id = 5;
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SHADOW_ID, &id);
    NoteMonInObscursDex(&gParties[B_TRAINER_PLAYER][0], OBSCURS_DEX_SHADOW);
    EXPECT(FlagGet(FLAG_CELEBI_CALL_PENDING));
}

TEST("Purification : le Pokémon reçoit l'attaque spéciale du tableau")
{
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_CUBONE, 22, 0, OTID_STRUCT_PLAYER_ID);
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];

    MakeMonShadow(mon, 5); // Osselait : Vœu
    SetMonMoveSlot(mon, MOVE_ASSAUT_NOIR, 0);
    SetMonMoveSlot(mon, MOVE_SOUFFLE_NOIR, 1);
    ReduceMonHeartGauge(mon, SHADOW_HEART_GAUGE_MAX);
    PurifyMon(mon);

    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1), MOVE_WISH);
    EXPECT(!IsShadowMove(GetMonData(mon, MON_DATA_MOVE2)));
}
