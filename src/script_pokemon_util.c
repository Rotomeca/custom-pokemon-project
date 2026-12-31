#include "global.h"
#include "battle.h"
#include "battle_gfx_sfx_util.h"
#include "berry.h"
#include "caps.h"
#include "data.h"
#include "daycare.h"
#include "decompress.h"
#include "event_data.h"
#include "international_string_util.h"
#include "item.h"
#include "link.h"
#include "link_rfu.h"
#include "main.h"
#include "menu.h"
#include "overworld.h"
#include "ow_abilities.h"
#include "palette.h"
#include "party_menu.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "random_mon_generation.h"
#include "script.h"
#include "sprite.h"
#include "script_pokemon_util.h"
#include "shadow.h"
#include "string_util.h"
#include "tv.h"
#include "wild_encounter.h"
#include "constants/abilities.h"
#include "constants/items.h"
#include "constants/battle_frontier.h"

static void CB2_ReturnFromChooseHalfParty(void);
static void CB2_ReturnFromChooseBattleFrontierParty(void);
static void HealPlayerBoxes(void);

void HealPlayerParty(void)
{
    u32 i;
    for (i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
        HealPokemon(&gParties[B_TRAINER_PLAYER][i]);
    if (OW_PC_HEAL >= GEN_8)
        HealPlayerBoxes();

    // Recharge Tera Orb, if possible.
    if (B_FLAG_TERA_ORB_CHARGED != 0 && CheckBagHasItem(ITEM_TERA_ORB, 1))
        FlagSet(B_FLAG_TERA_ORB_CHARGED);
}

static void HealPlayerBoxes(void)
{
    int boxId, boxPosition;
    struct BoxPokemon *boxMon;

    for (boxId = 0; boxId < TOTAL_BOXES_COUNT; boxId++)
    {
        for (boxPosition = 0; boxPosition < IN_BOX_COUNT; boxPosition++)
        {
            boxMon = &gPokemonStoragePtr->boxes[boxId][boxPosition];
            if (GetBoxMonData(boxMon, MON_DATA_SANITY_HAS_SPECIES))
                HealBoxPokemon(boxMon);
        }
    }
}

u8 ScriptGiveEgg(enum Species species)
{
    struct Pokemon mon;
    u8 isEgg;

    CreateEgg(&mon, species, TRUE);
    isEgg = TRUE;
    SetMonData(&mon, MON_DATA_IS_EGG, &isEgg);

    return GiveCapturedMonToPlayer(&mon);
}

void HasEnoughMonsForDoubleBattle(void)
{
    switch (GetMonsStateToDoubles())
    {
    case PLAYER_HAS_TWO_USABLE_MONS:
        gSpecialVar_Result = PLAYER_HAS_TWO_USABLE_MONS;
        break;
    case PLAYER_HAS_ONE_MON:
        gSpecialVar_Result = PLAYER_HAS_ONE_MON;
        break;
    case PLAYER_HAS_ONE_USABLE_MON:
        gSpecialVar_Result = PLAYER_HAS_ONE_USABLE_MON;
        break;
    }
}

static bool32 CheckPartyMonHasHeldItem(enum Item item)
{
    int i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        enum Species species = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES_OR_EGG);
        if (species != SPECIES_NONE && species != SPECIES_EGG && GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_HELD_ITEM) == item)
            return TRUE;
    }
    return FALSE;
}

bool8 DoesPartyHaveEnigmaBerry(void)
{
    bool8 hasItem = CheckPartyMonHasHeldItem(ITEM_ENIGMA_BERRY_E_READER);
    if (hasItem == TRUE)
        GetBerryNameByBerryType(BERRY_ID_ENGIMA_E_READER, gStringVar1);

    return hasItem;
}

void CreateScriptedWildMon(enum Species species, u8 level, enum Item item)
{
    u8 heldItem[2];

    ZeroEnemyPartyMons();
    species = GetRandomSpeciesForm(species);
    u32 personality = GetMonPersonality(species,
        GetSynchronizedGender(STATIC_WILDMON_ORIGIN, species),
        GetSynchronizedNature(STATIC_WILDMON_ORIGIN, species),
        RANDOM_UNOWN_LETTER);
    CreateMonWithIVs(&gParties[B_TRAINER_OPPONENT_A][0], species, level, personality, OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
    GiveMonInitialMoveset(&gParties[B_TRAINER_OPPONENT_A][0]);
    if (item)
    {
        heldItem[0] = item;
        heldItem[1] = item >> 8;
        SetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_HELD_ITEM, heldItem);
    }
}
void CreateScriptedDoubleWildMon(enum Species species1, u8 level1, enum Item item1, enum Species species2, u8 level2, enum Item item2)
{
    u8 heldItem1[2];
    u8 heldItem2[2];

    ZeroEnemyPartyMons();
    u32 personality = GetMonPersonality(species1,
        GetSynchronizedGender(STATIC_WILDMON_ORIGIN, species1),
        GetSynchronizedNature(STATIC_WILDMON_ORIGIN, species1),
        RANDOM_UNOWN_LETTER);
    CreateMonWithIVs(&gParties[B_TRAINER_OPPONENT_A][0], species1, level1, personality, OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
    GiveMonInitialMoveset(&gParties[B_TRAINER_OPPONENT_A][0]);
    if (item1)
    {
        heldItem1[0] = item1;
        heldItem1[1] = item1 >> 8;
        SetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_HELD_ITEM, heldItem1);
    }

    personality = GetMonPersonality(species2,
        GetSynchronizedGender(STATIC_WILDMON_ORIGIN, species2),
        GetSynchronizedNature(STATIC_WILDMON_ORIGIN, species2),
        RANDOM_UNOWN_LETTER);
    CreateMonWithIVs(&gParties[B_TRAINER_OPPONENT_A][1], species2, level2, personality, OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
    GiveMonInitialMoveset(&gParties[B_TRAINER_OPPONENT_A][1]);
    if (item2)
    {
        heldItem2[0] = item2;
        heldItem2[1] = item2 >> 8;
        SetMonData(&gParties[B_TRAINER_OPPONENT_A][1], MON_DATA_HELD_ITEM, heldItem2);
    }
}

void ScriptSetMonMoveSlot(u8 monIndex, enum Move move, u8 slot)
{
// Allows monIndex to go out of bounds of gParties[B_TRAINER_PLAYER]. Doesn't occur in vanilla
#ifdef BUGFIX
    if (monIndex >= PARTY_SIZE)
#else
    if (monIndex > PARTY_SIZE)
#endif
        monIndex = gPartiesCount[B_TRAINER_PLAYER] - 1;

    SetMonMoveSlot(&gParties[B_TRAINER_PLAYER][monIndex], move, slot);
}

// Note: When control returns to the event script, gSpecialVar_Result will be
// TRUE if the party selection was successful.
void ChooseHalfPartyForBattle(void)
{
    gMain.savedCallback = CB2_ReturnFromChooseHalfParty;
    VarSet(VAR_FRONTIER_FACILITY, FACILITY_MULTI_OR_EREADER);
    InitChooseHalfPartyForBattle(0);
}

static void CB2_ReturnFromChooseHalfParty(void)
{
    switch (gSelectedOrderFromParty[0])
    {
    case 0:
        gSpecialVar_Result = FALSE;
        break;
    default:
        gSpecialVar_Result = TRUE;
        break;
    }

    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

void ChoosePartyForBattleFrontier(void)
{
    gMain.savedCallback = CB2_ReturnFromChooseBattleFrontierParty;
    InitChooseHalfPartyForBattle(gSpecialVar_0x8004 + 1);
}

static void CB2_ReturnFromChooseBattleFrontierParty(void)
{
    switch (gSelectedOrderFromParty[0])
    {
    case 0:
        gSpecialVar_Result = FALSE;
        break;
    default:
        gSpecialVar_Result = TRUE;
        break;
    }

    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

void ReducePlayerPartyToSelectedMons(void)
{
    struct Pokemon party[MAX_FRONTIER_PARTY_SIZE];
    int i;

    CpuFill32(0, party, sizeof party);

    // copy the selected Pokémon according to the order.
    for (i = 0; i < MAX_FRONTIER_PARTY_SIZE; i++)
        if (gSelectedOrderFromParty[i]) // as long as the order keeps going (did the player select 1 mon? 2? 3?), do not stop
            party[i] = gParties[B_TRAINER_PLAYER][gSelectedOrderFromParty[i] - 1]; // index is 0 based, not literal

    CpuFill32(0, gParties[B_TRAINER_PLAYER], sizeof gParties[B_TRAINER_PLAYER]);

    // overwrite the first 4 with the order copied to.
    for (i = 0; i < MAX_FRONTIER_PARTY_SIZE; i++)
        gParties[B_TRAINER_PLAYER][i] = party[i];

    CalculatePlayerPartyCount();
}

void CanHyperTrain(struct ScriptContext *ctx)
{
    u32 stat = ScriptReadByte(ctx);
    u32 partyIndex = VarGet(ScriptReadHalfword(ctx));

    Script_RequestEffects(SCREFF_V1);

    assertf(stat < NUM_STATS, "invalid stat: %d", stat)
    {
        gSpecialVar_Result = FALSE;
        return;
    }

    CalculatePlayerPartyCount();
    assertf(partyIndex < gPartiesCount[B_TRAINER_PLAYER], "invalid party index: %d", partyIndex)
    {
        gSpecialVar_Result = FALSE;
        return;
    }

    if (!GetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_HYPER_TRAINED_HP + stat)
     && GetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_HP_IV + stat) < MAX_PER_STAT_IVS)
    {
        gSpecialVar_Result = TRUE;
    }
    else
    {
        gSpecialVar_Result = FALSE;
    }
}

void HyperTrain(struct ScriptContext *ctx)
{
    u32 stat = ScriptReadByte(ctx);
    u32 partyIndex = VarGet(ScriptReadHalfword(ctx));

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);

    assertf(stat < NUM_STATS, "invalid stat: %d", stat)
    {
        return;
    }

    CalculatePlayerPartyCount();
    assertf(partyIndex < gPartiesCount[B_TRAINER_PLAYER], "invalid party index: %d", partyIndex)
    {
        return;
    }

    bool32 data = TRUE;
    SetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_HYPER_TRAINED_HP + stat, &data);
    CalculateMonStats(&gParties[B_TRAINER_PLAYER][partyIndex]);
}

void HasGigantamaxFactor(struct ScriptContext *ctx)
{
    u32 partyIndex = VarGet(ScriptReadHalfword(ctx));

    Script_RequestEffects(SCREFF_V1);

    if (partyIndex < PARTY_SIZE)
        gSpecialVar_Result = GetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_GIGANTAMAX_FACTOR);
    else
        gSpecialVar_Result = FALSE;
}

void ToggleGigantamaxFactor(struct ScriptContext *ctx)
{
    u32 partyIndex = VarGet(ScriptReadHalfword(ctx));

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);

    gSpecialVar_Result = FALSE;

    if (partyIndex < PARTY_SIZE)
    {
        bool32 gigantamaxFactor;

        if (gSpeciesInfo[SanitizeSpeciesId(GetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_SPECIES))].isMythical)
            return;

        gigantamaxFactor = GetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_GIGANTAMAX_FACTOR);
        gigantamaxFactor = !gigantamaxFactor;
        SetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_GIGANTAMAX_FACTOR, &gigantamaxFactor);
        gSpecialVar_Result = TRUE;
    }
}

void CheckTeraType(struct ScriptContext *ctx)
{
    u32 partyIndex = VarGet(ScriptReadHalfword(ctx));

    Script_RequestEffects(SCREFF_V1);

    gSpecialVar_Result = TYPE_NONE;

    if (partyIndex < PARTY_SIZE)
        gSpecialVar_Result = GetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_TERA_TYPE);
}

void SetTeraType(struct ScriptContext *ctx)
{
    enum Type type = ScriptReadByte(ctx);
    u32 partyIndex = VarGet(ScriptReadHalfword(ctx));

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);

    if (type < NUMBER_OF_MON_TYPES && partyIndex < PARTY_SIZE)
        SetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_TERA_TYPE, &type);
}

/* Creates a Pokemon via script
 * if side/slot are assigned, it will create the mon at the assigned party location
 * if slot == PARTY_SIZE, it will give the mon to first available party or storage slot
 */
static u32 ScriptGiveMonParameterized(u8 side, u8 slot, enum Species species, u8 level, enum Item item, enum PokeBall ball, u8 nature, u8 abilityNum, u8 gender, u16 *evs, u16 *ivs, enum Move *moves, enum ShinyMode shinyMode, bool8 gmaxFactor, enum Type teraType, u8 dmaxLevel)
{
    struct Pokemon mon;
    u32 i;
    bool32 isShiny;

    ResolveRandomMonGeneration(species, &ball, moves);

    u32 personality = GetMonPersonality(species, gender, nature, RANDOM_UNOWN_LETTER);
    CreateMon(&mon, species, level, personality, OTID_STRUCT_PLAYER_ID);

    // shininess
    if (shinyMode == SHINY_MODE_ALWAYS || (P_FLAG_FORCE_SHINY != 0 && FlagGet(P_FLAG_FORCE_SHINY)))
        isShiny = TRUE;
    else if (shinyMode == SHINY_MODE_NEVER || (P_FLAG_FORCE_NO_SHINY != 0 && FlagGet(P_FLAG_FORCE_NO_SHINY)))
        isShiny = FALSE;
    else
        isShiny = GetMonData(&mon, MON_DATA_IS_SHINY);

    SetMonData(&mon, MON_DATA_IS_SHINY, &isShiny);

    // gigantamax factor
    SetMonData(&mon, MON_DATA_GIGANTAMAX_FACTOR, &gmaxFactor);

    // Dynamax Level
    SetMonData(&mon, MON_DATA_DYNAMAX_LEVEL, &dmaxLevel);

    // tera type
    if (teraType == TYPE_NONE || teraType == TYPE_MYSTERY || teraType >= NUMBER_OF_MON_TYPES)
        teraType = GetTeraTypeFromPersonality(&mon);
    SetMonData(&mon, MON_DATA_TERA_TYPE, &teraType);

    // EV and IV
    for (i = 0; i < NUM_STATS; i++)
    {
        // EV
        if (evs[i] <= MAX_PER_STAT_EVS)
            SetMonData(&mon, MON_DATA_HP_EV + i, &evs[i]);

        // IV
        if (ivs[i] <= MAX_PER_STAT_IVS)
            SetMonData(&mon, MON_DATA_HP_IV + i, &ivs[i]);
    }
    CalculateMonStats(&mon);

    // moves
    bool32 all_default_flag = TRUE;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (moves[i] != MOVE_DEFAULT)
        {
            all_default_flag = FALSE;
            break;
        }
    }
    if (all_default_flag)
    {
        GiveMonInitialMoveset(&mon);
    }
    else
    {
        for (i = 0; i < MAX_MON_MOVES; i++)
        {
            if (moves[i] == MOVE_NONE)
                break;
            if (moves[i] < MOVES_COUNT)
            {
                SetMonMoveSlot(&mon, moves[i], i);
            }
            else if (moves[i] == MOVE_DEFAULT)
            {
                GiveMonDefaultMove(&mon, i);
                continue;
            }
            else
            {
                assertf(FALSE, "invalid move: %d", moves[i]) {}
            }
        }
    }

    // ability
    if (abilityNum != NUM_ABILITY_PERSONALITY)
    {
        assertf(abilityNum < NUM_ABILITY_SLOTS && GetAbilityBySpecies(species, abilityNum) != ABILITY_NONE,
                "invalid ability num %d for species %d", abilityNum, species)
        {
            // If the ability num is invalid, we loop to find a valid one
            do {
                abilityNum = Random() % NUM_ABILITY_SLOTS; // includes hidden abilities
            } while (GetAbilityBySpecies(species, abilityNum) == ABILITY_NONE);
        }
        SetMonData(&mon, MON_DATA_ABILITY_NUM, &abilityNum);
    }

    // ball
    if (ball > POKEBALL_COUNT)
        ball = BALL_POKE;
    SetMonData(&mon, MON_DATA_POKEBALL, &ball);

    // held item
    SetMonData(&mon, MON_DATA_HELD_ITEM, &item);

    // In case a mon with a form changing item is given. Eg: SPECIES_ARCEUS_NORMAL with ITEM_SPLASH_PLATE will transform into SPECIES_ARCEUS_WATER upon gifted.
    TryFormChange(&mon, FORM_CHANGE_ITEM_HOLD, B_TRAINER_PLAYER);

    if (side == B_SIDE_PLAYER)
        return GiveScriptedMonToPlayer(&mon, slot);

    assertf(slot < PARTY_SIZE, "invalid slot: %d", slot)
    {
        return MON_CANT_GIVE;
    }
    CopyMon(&gParties[B_TRAINER_OPPONENT_A][slot], &mon, sizeof(struct Pokemon));
    return MON_GIVEN_TO_PARTY;
}

u32 ScriptGiveMon(enum Species species, u8 level, enum Item item)
{
    struct Pokemon mon;
    u8 heldItem[2];

    CreateRandomMon(&mon, species, level);
    if (item)
    {
        heldItem[0] = item;
        heldItem[1] = item >> 8;
        SetMonData(&mon, MON_DATA_HELD_ITEM, heldItem);
    }

    return GiveScriptedMonToPlayer(&mon, PARTY_SIZE);
}

#define PARSE_FLAG(n, default_) (flags & (1 << (n))) ? VarGet(ScriptReadHalfword(ctx)) : (default_)

/* Give or create a mon to either player or opponent
 */


void ScrCmd_createmon(struct ScriptContext *ctx)
{
    u8 side            = ScriptReadByte(ctx);
    u8 slot            = ScriptReadByte(ctx);
    enum Species species = VarGet(ScriptReadHalfword(ctx));
    u8 level           = VarGet(ScriptReadHalfword(ctx));

    u32 flags          = ScriptReadWord(ctx);
    enum Item item     = PARSE_FLAG(0, ITEM_NONE);
    enum PokeBall ball = PARSE_FLAG(1, BALL_POKE);
    u8 nature          = PARSE_FLAG(2, NATURE_RANDOM);
    u8 abilityNum      = PARSE_FLAG(3, NUM_ABILITY_PERSONALITY);
    u8 gender          = PARSE_FLAG(4, MON_GENDER_RANDOM);

    u32 i;

    species = GetRandomSpeciesForm(species);
    u16 evs[NUM_STATS];
    for (i = 0; i < NUM_STATS; i++)
    {
        evs[i] = PARSE_FLAG(5 + i, 0);
        assertf(evs[i] <= MAX_PER_STAT_EVS, "invalid ev value of %d above maximum of %d", evs[i], MAX_PER_STAT_EVS)
        {
            evs[i] = MAX_PER_STAT_EVS;
        }
    }

    u16 ivs[NUM_STATS];
    u32 nonFixedIvCount = 0;
    enum Stat availableIVs[NUM_STATS];
    enum Stat selectedIvs[NUM_STATS];
    for (i = 0; i < NUM_STATS; i++)
    {
        ivs[i] = PARSE_FLAG(11 + i, USE_RANDOM_IVS);
        assertf(ivs[i] <= USE_RANDOM_IVS, "invalid iv value of %d above maximum of %d", ivs[i], MAX_PER_STAT_IVS)
        {
            ivs[i] = MAX_PER_STAT_IVS;
        }
        if (ivs[i] == USE_RANDOM_IVS)
        {
            availableIVs[nonFixedIvCount] = i;
            ivs[i] = Random() % (MAX_PER_STAT_IVS + 1);
            nonFixedIvCount++;
        }
    }

    // Perfect IV calculation
    if (gSpeciesInfo[species].perfectIVCount != 0)
    {
        // Select the IVs that will be perfected.
        for (i = 0; i < nonFixedIvCount && i < gSpeciesInfo[species].perfectIVCount; i++)
        {
            u8 index = Random() % (nonFixedIvCount - i);
            selectedIvs[i] = availableIVs[index];
            RemoveIVIndexFromList(availableIVs, index);
        }
        for (i = 0; i < nonFixedIvCount && i < gSpeciesInfo[species].perfectIVCount; i++)
        {
            ivs[selectedIvs[i]] = MAX_PER_STAT_IVS;
        }
    }

    enum Move moves[MAX_MON_MOVES];
    for (i = 0; i < MAX_MON_MOVES; i++)
        moves[i] = PARSE_FLAG(17 + i, MOVE_DEFAULT);

    enum ShinyMode shinyMode = PARSE_FLAG(21, SHINY_MODE_RANDOM);
    bool8 gmaxFactor         = PARSE_FLAG(22, FALSE);
    enum Type teraType       = PARSE_FLAG(23, NUMBER_OF_MON_TYPES);
    u8 dmaxLevel             = PARSE_FLAG(24, 0);

    enum GeneratedMonOrigin origin;
    if (side == 0)
    {
        Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);
        origin = GIFTMON_ORIGIN;
    }
    else
    {
        Script_RequestEffects(SCREFF_V1);
        origin = STATIC_WILDMON_ORIGIN;
    }

    if (gender == MON_GENDER_MAY_CUTE_CHARM)
        gender = GetSynchronizedGender(origin, species);
    if (nature == NATURE_MAY_SYNCHRONIZE)
        nature = GetSynchronizedNature(origin, species);

    gSpecialVar_Result = ScriptGiveMonParameterized(side, slot, species, level, item, ball, nature, abilityNum, gender, evs, ivs, moves, shinyMode, gmaxFactor, teraType, dmaxLevel);
}

#undef PARSE_FLAG

void Script_GetChosenMonOffensiveEVs(void)
{
    ConvertIntToDecimalStringN(gStringVar1, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_ATK_EV), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_SPATK_EV), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar3, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_SPEED_EV), STR_CONV_MODE_LEFT_ALIGN, 3);
}

void Script_GetChosenMonDefensiveEVs(void)
{
    ConvertIntToDecimalStringN(gStringVar1, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_HP_EV), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_DEF_EV), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar3, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_SPDEF_EV), STR_CONV_MODE_LEFT_ALIGN, 3);
}

void Script_GetChosenMonOffensiveIVs(void)
{
    ConvertIntToDecimalStringN(gStringVar1, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_ATK_IV), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_SPATK_IV), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar3, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_SPEED_IV), STR_CONV_MODE_LEFT_ALIGN, 3);
}

void Script_GetChosenMonDefensiveIVs(void)
{
    ConvertIntToDecimalStringN(gStringVar1, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_HP_IV), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_DEF_IV), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar3, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_SPDEF_IV), STR_CONV_MODE_LEFT_ALIGN, 3);
}

void Script_SetStatus1(struct ScriptContext *ctx)
{
    u32 status1 = VarGet(ScriptReadHalfword(ctx));
    u32 slot = VarGet(ScriptReadHalfword(ctx));

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);

    if (slot >= PARTY_SIZE)
    {
        enum Species species;

        for (slot = 0; slot < PARTY_SIZE; slot++)
        {
            species = GetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_SPECIES);
            if (species != SPECIES_NONE
             && species != SPECIES_EGG
             && GetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_HP) != 0)
                SetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_STATUS, &status1);
        }
    }
    else
    {
        SetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_STATUS, &status1);
    }
}

void Script_SetKO(struct ScriptContext *ctx)
{
    u32 slot = VarGet(ScriptReadHalfword(ctx));

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);

    if (slot < PARTY_SIZE)
    {
        u32 hp = 0;
        SetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_HP, &hp);
    }
}

void Script_GiveRandomBerry(struct ScriptContext *ctx)
{
    enum BerryId loBerry = ScriptReadByte(ctx);
    enum BerryId hiBerry = ScriptReadByte(ctx);

    gSpecialVar_Result = BerryTypeToItemId(RandomUniform(RNG_RANDOM_BERRY, loBerry, hiBerry));
}

// Les deux oeufs de Souriverte offerts par les facteurs (VAR_0x8004 : 0 ou 1)
u16 GiveFacteurEgg(void)
{
    static const enum Move moves[2][MAX_MON_MOVES] = {
        { MOVE_UPPER_HAND, MOVE_POUND, MOVE_SAND_ATTACK, MOVE_NONE },
        { MOVE_FUSION_FLARE, MOVE_SAPPY_SEED, MOVE_ROCK_POLISH, MOVE_SPARKLY_SWIRL },
    };
    struct Pokemon mon;
    u32 egg = gSpecialVar_0x8004 != 0;
    u32 abilityNum = egg ? 2 : Random() % 2; // le second a le talent caché
    enum PokeBall ball = BALL_STRANGE;

    CreateEgg(&mon, GetRandomSpeciesForm(SPECIES_SOURIVERTE), TRUE);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        SetMonMoveSlot(&mon, moves[egg][i], i);
    SetMonData(&mon, MON_DATA_ABILITY_NUM, &abilityNum);
    SetMonData(&mon, MON_DATA_POKEBALL, &ball);

    return GiveCapturedMonToPlayer(&mon);
}

static bool32 NameContains(const u8 *name, const u8 *part)
{
    for (u32 i = 0; name[i] != EOS; i++)
    {
        u32 j = 0;
        while (part[j] != EOS && name[i + j] != EOS)
        {
            u8 c = name[i + j];
            if (c >= CHAR_A && c <= CHAR_Z)
                c += CHAR_a - CHAR_A;
            if (c != part[j])
                break;
            j++;
        }
        if (part[j] == EOS)
            return TRUE;
    }
    return FALSE;
}

// Le Kraknoix du grand-père, donné par Norman
u16 GiveGrandpaKraknoix(void)
{
    static const u8 sOtName[] = _("Pépé");
    static const u8 sDodo[] = _("dodo");
    static const u8 sDori[] = _("dori");
    static const enum Move sMoves[MAX_MON_MOVES] = {MOVE_THOUSAND_WAVES, MOVE_ICE_FANG, MOVE_ELECTROWEB, MOVE_ESPRIT_DRAGON};
    struct Pokemon mon;
    enum PokeBall ball = BALL_CHERISH;
    u8 otGender = MALE;
    bool32 isShiny = NameContains(gSaveBlock2Ptr->playerName, sDodo) || NameContains(gSaveBlock2Ptr->playerName, sDori);
    u32 personality = GetMonPersonality(SPECIES_TRAPINCH_GOLD, MON_GENDER_RANDOM, NATURE_RANDOM, RANDOM_UNOWN_LETTER);

    CreateMon(&mon, SPECIES_TRAPINCH_GOLD, 5, personality, OTID_STRUCT_PRESET(GRANDPA_OT_ID));
    SetMonData(&mon, MON_DATA_OT_NAME, sOtName);
    SetMonData(&mon, MON_DATA_OT_GENDER, &otGender);
    SetMonData(&mon, MON_DATA_IS_SHINY, &isShiny);
    SetMonData(&mon, MON_DATA_POKEBALL, &ball);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        SetMonMoveSlot(&mon, sMoves[i], i);
    CalculateMonStats(&mon);

    return GiveScriptedMonToPlayer(&mon, PARTY_SIZE);
}

// Le Sepiatop du premier combat du Voyageur : Rotomeca Ball, Ruban Voyageur, DO « Voyageur » (n° 00001)
// Le nom du DO est limité à PLAYER_NAME_LENGTH (7) caractères : il est tronqué.
u16 GiveVoyageurSepiatop(void)
{
    static const u8 sOtName[] = _("Voyageur");
    static const enum Move sMoves[MAX_MON_MOVES] = {MOVE_PSYBEAM, MOVE_PECK, MOVE_HYPNOSIS, MOVE_PROTECT};
    struct Pokemon mon;
    enum PokeBall ball = BALL_ROTOMECA;
    enum Item item = ITEM_ABILITY_CAPSULE;
    u8 otGender = MALE;
    u8 abilityNum = 0; // Contestation
    u8 ribbon = TRUE;
    u8 ivs = 10;
    u32 personality = GetMonPersonality(SPECIES_INKAY, MON_GENDER_RANDOM, NATURE_ADAMANT, RANDOM_UNOWN_LETTER);

    CreateMon(&mon, SPECIES_INKAY, 14, personality, OTID_STRUCT_PRESET(VOYAGEUR_OT_ID));
    SetMonData(&mon, MON_DATA_OT_NAME, sOtName);
    SetMonData(&mon, MON_DATA_OT_GENDER, &otGender);
    SetMonData(&mon, MON_DATA_POKEBALL, &ball);
    SetMonData(&mon, MON_DATA_HELD_ITEM, &item);
    SetMonData(&mon, MON_DATA_ABILITY_NUM, &abilityNum);
    SetMonData(&mon, MON_DATA_TRAVELER_RIBBON, &ribbon);
    for (u32 i = 0; i < NUM_STATS; i++)
        SetMonData(&mon, MON_DATA_HP_IV + i, &ivs);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        SetMonMoveSlot(&mon, sMoves[i], i);
    CalculateMonStats(&mon);

    return GiveScriptedMonToPlayer(&mon, PARTY_SIZE);
}

static const u8 sText_PartnerGift_Pikio[] = _("PIKIO");
static const u8 sText_PartnerGift_Kobe[] = _("KOBE");
static const u8 sText_PartnerGift_Tromp[] = _("TROMP");
static const u8 sText_PartnerGift_Alban[] = _("ALBAN");
static const u8 sText_PartnerGift_The[] = _("THE");
static const u8 sText_PartnerGift_Ludovic[] = _("LUDOVIC");
static const u8 sText_PartnerGift_Gnagnaa[] = _("GNAGNAA");
static const u8 sText_PartnerGift_Isis[] = _("ISIS");

// Dons des anciens échanges PNJ d'Émeraude : Copain Ball, Ruban Partenaire, surnom et DO imposés.
static u16 GivePartnerGiftMon(enum Species species, u8 level, const u8 *nickname, const u8 *otName, u8 otGender, u32 otId, enum Item item)
{
    struct Pokemon mon;
    enum PokeBall ball = BALL_FRIEND;
    u8 ribbon = TRUE;
    u32 personality = GetMonPersonality(species, MON_GENDER_RANDOM, NATURE_RANDOM, RANDOM_UNOWN_LETTER);

    CreateMon(&mon, species, level, personality, OTID_STRUCT_PRESET(otId));
    SetMonData(&mon, MON_DATA_NICKNAME, nickname);
    SetMonData(&mon, MON_DATA_OT_NAME, otName);
    SetMonData(&mon, MON_DATA_OT_GENDER, &otGender);
    SetMonData(&mon, MON_DATA_POKEBALL, &ball);
    SetMonData(&mon, MON_DATA_HELD_ITEM, &item);
    SetMonData(&mon, MON_DATA_PARTNER_RIBBON, &ribbon);
    CalculateMonStats(&mon);

    return GiveScriptedMonToPlayer(&mon, PARTY_SIZE);
}

// Rustboro, maison 1
u16 GiveRustboroTaupikeau(void)
{
    return GivePartnerGiftMon(SPECIES_WIGLETT, 20, sText_PartnerGift_Pikio, sText_PartnerGift_Kobe, MALE, 38726, ITEM_SERIOUS_MINT);
}

// Cimetronelle, maison 1
u16 GiveFortreeTerracool(void)
{
    return GivePartnerGiftMon(SPECIES_TOEDSCOOL, 25, sText_PartnerGift_Tromp, sText_PartnerGift_Alban, MALE, 73996, ITEM_MODEST_MINT);
}

// Pacifiville, maison 3
u16 GivePacifidlogPoltchageist(void)
{
    return GivePartnerGiftMon(SPECIES_POLTCHAGEIST, 30, sText_PartnerGift_The, sText_PartnerGift_Ludovic, MALE, 46285, ITEM_CHOICE_SPECS);
}

// Salon de la Zone de Combat
u16 GiveBattleFrontierMotisma(void)
{
    return GivePartnerGiftMon(SPECIES_ROTOM, 40, sText_PartnerGift_Gnagnaa, sText_PartnerGift_Isis, FEMALE, 91481, ITEM_AIR_BALLOON);
}

// Le Mordudor Obscur du Professeur (130e Obscur) : niveau 5, Obscur Ball.
// Trois attaques Obscures et Ruée d'Or, bloquée jusqu'à 40 % de jauge.
u16 GiveMordudorObscur(void)
{
    static const enum Move sMoves[MAX_MON_MOVES] = {MOVE_PIECES_NOIRES, MOVE_BLOCAGE_NOIR, MOVE_ONDE_NOIRE, MOVE_MAKE_IT_RAIN};
    struct Pokemon mon;
    enum PokeBall ball = BALL_OBSCUR;
    u32 personality = GetMonPersonality(SPECIES_GIMMIGHOUL_CHEST, MON_GENDER_RANDOM, NATURE_RANDOM, RANDOM_UNOWN_LETTER);

    CreateMon(&mon, SPECIES_GIMMIGHOUL_CHEST, 5, personality, OTID_STRUCT_PLAYER_ID);
    SetMonData(&mon, MON_DATA_POKEBALL, &ball);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        SetMonMoveSlot(&mon, sMoves[i], i);
    MakeMonShadow(&mon, SHADOW_ID_MORDUDOR);
    NoteMonInObscursDex(&mon, OBSCURS_DEX_SHADOW);
    CalculateMonStats(&mon);

    return GiveScriptedMonToPlayer(&mon, PARTY_SIZE);
}

// La Meloetta Gloire Passée Obscure du vieux directeur de Poivressel : niveau 22, Mémoire Ball,
// Jambes Cassées, Ruban Beauté (rang Normal). Chant Antique ne revient qu'à la purification.
u16 GiveMeloettaGloirePassee(void)
{
    static const enum Move sMoves[MAX_MON_MOVES] = {MOVE_RYTHME_NOIR, MOVE_FOLIE_NOIRE, MOVE_ECHOED_VOICE, MOVE_CONFUSE_RAY};
    struct Pokemon mon;
    enum PokeBall ball = BALL_CHERISH;
    u8 abilityNum = 0; // Jambes Cassées
    u8 ribbon = 1;     // Ruban Beauté, rang Normal
    u32 personality = GetMonPersonality(SPECIES_MELOETTA_GLOIRE_PASSE, MON_GENDER_RANDOM, NATURE_RANDOM, RANDOM_UNOWN_LETTER);

    CreateMon(&mon, SPECIES_MELOETTA_GLOIRE_PASSE, 22, personality, OTID_STRUCT_PLAYER_ID);
    SetMonData(&mon, MON_DATA_POKEBALL, &ball);
    SetMonData(&mon, MON_DATA_ABILITY_NUM, &abilityNum);
    SetMonData(&mon, MON_DATA_BEAUTY_RIBBON, &ribbon);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        SetMonMoveSlot(&mon, sMoves[i], i);
    MakeMonShadow(&mon, SHADOW_ID_MELOETTA);
    NoteMonInObscursDex(&mon, OBSCURS_DEX_SHADOW);
    CalculateMonStats(&mon);

    return GiveScriptedMonToPlayer(&mon, PARTY_SIZE);
}

// TRUE si un Pokémon de l'équipe a le Ruban Artiste (on teste le ruban, pas l'espèce)
bool8 PartyHasArtistRibbon(void)
{
    for (u32 i = 0; i < gPlayerPartyCount; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SANITY_HAS_SPECIES)
         && GetMonData(&gPlayerParty[i], MON_DATA_ARTIST_RIBBON))
            return TRUE;
    }
    return FALSE;
}

// Cherche dans l'équipe la lignée aux yeux dorés du grand-père (Kraknoix, Vibraninf, Libégon).
// Renvoie TRUE et met son nom dans gStringVar1 si elle est présente.
u16 GetGrandpaMonInParty(void)
{
    for (u32 i = 0; i < gPlayerPartyCount; i++)
    {
        enum Species species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG);

        if (species == SPECIES_TRAPINCH_GOLD || species == SPECIES_VIBRAVA_GOLD || species == SPECIES_FLYGON_GOLD)
        {
            StringCopy(gStringVar1, GetSpeciesName(species));
            return TRUE;
        }
    }
    return FALSE;
}
