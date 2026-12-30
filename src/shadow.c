#include "global.h"
#include "move.h"
#include "pokemon.h"
#include "data.h"
#include "obscurs_dex.h"
#include "string.h"
#include "shadow.h"
#include "script_pokemon_util.h"
#include "pokemon_storage_system.h"
#include "event_data.h"
#include "constants/moves.h"
#include "constants/party_menu.h"

STATIC_ASSERT(SHADOW_STEPS == 256, shadowStepsMatchesCounter);

bool32 IsMonShadow(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE
        && GetMonData(mon, MON_DATA_IS_SHADOW);
}

void MakeMonShadow(struct Pokemon *mon, u32 shadowId)
{
    u32 isShadow = TRUE;
    u32 gauge = SHADOW_HEART_GAUGE_MAX;
    u32 none = 0;

    // Le bit doit être posé en premier : les autres champs en dépendent.
    SetMonData(mon, MON_DATA_IS_SHADOW, &isShadow);
    SetMonData(mon, MON_DATA_HEART_GAUGE, &gauge);
    SetMonData(mon, MON_DATA_REVERSE_MODE, &none);
    SetMonData(mon, MON_DATA_SHADOW_EXP, &none);
    SetMonData(mon, MON_DATA_SHADOW_ID, &shadowId);
}

u32 GetMonHeartGauge(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_HEART_GAUGE);
}

u32 GetMonHeartGaugePercent(struct Pokemon *mon)
{
    return (GetMonHeartGauge(mon) * 100 + SHADOW_HEART_GAUGE_MAX - 1) / SHADOW_HEART_GAUGE_MAX;
}

void ReduceMonHeartGauge(struct Pokemon *mon, u32 amount)
{
    u32 gauge;

    if (!IsMonShadow(mon) || GetMonData(mon, MON_DATA_IS_EGG))
        return;

    gauge = GetMonHeartGauge(mon);
    gauge = (gauge > amount) ? gauge - amount : 0;
    SetMonData(mon, MON_DATA_HEART_GAUGE, &gauge);
}

bool32 IsShadowMove(enum Move move)
{
    return move != MOVE_NONE && GetMoveType(move) == TYPE_SHADOW;
}

// Les attaques normales d'un Pokémon obscur se débloquent une par une.
bool32 IsMonMoveSlotLocked(struct Pokemon *mon, u32 moveSlot)
{
    static const u8 sUnlockPercents[] =
    {
        SHADOW_UNLOCK_MOVE_1_PERCENT,
        SHADOW_UNLOCK_MOVE_2_PERCENT,
        SHADOW_UNLOCK_MOVE_3_PERCENT,
    };
    enum Move move;
    u32 rank = 0;

    if (!IsMonShadow(mon))
        return FALSE;

    move = GetMonData(mon, MON_DATA_MOVE1 + moveSlot);
    if (move == MOVE_NONE || IsShadowMove(move))
        return FALSE;

    for (u32 i = 0; i < moveSlot; i++)
    {
        move = GetMonData(mon, MON_DATA_MOVE1 + i);
        if (move != MOVE_NONE && !IsShadowMove(move))
            rank++;
    }

    if (rank >= ARRAY_COUNT(sUnlockPercents))
        rank = ARRAY_COUNT(sUnlockPercents) - 1;

    // Mordudor n'a qu'une attaque normale (Ruée d'Or) : elle se débloque plus tard que le palier habituel.
    if (GetMonData(mon, MON_DATA_SHADOW_ID) == SHADOW_ID_MORDUDOR)
        return GetMonHeartGaugePercent(mon) > SHADOW_MORDUDOR_UNLOCK_PERCENT;

    return GetMonHeartGaugePercent(mon) > sUnlockPercents[rank];
}

bool32 IsShadowSnagged(u32 shadowId)
{
    if (shadowId == 0 || shadowId > MAX_SHADOW_ID)
        return FALSE;
    shadowId--;
    return (gSaveBlock3Ptr->snaggedShadows[shadowId / 8] >> (shadowId % 8)) & 1;
}

void SetShadowSnagged(u32 shadowId)
{
    if (shadowId == 0 || shadowId > MAX_SHADOW_ID)
        return;
    shadowId--;
    gSaveBlock3Ptr->snaggedShadows[shadowId / 8] |= 1 << (shadowId % 8);
}

u32 GetObscursDexState(u32 shadowId)
{
    if (shadowId == 0 || shadowId > MAX_SHADOW_ID)
        return OBSCURS_DEX_UNKNOWN;
    shadowId--;
    return (gSaveBlock3Ptr->obscursDexState[shadowId / 2] >> ((shadowId % 2) * 4)) & 0xF;
}

// L'état ne peut jamais redescendre.
void RaiseObscursDexState(u32 shadowId, u32 state)
{
    u32 shift;

    if (shadowId == 0 || shadowId > MAX_SHADOW_ID || state <= GetObscursDexState(shadowId))
        return;
    shadowId--;
    shift = (shadowId % 2) * 4;
    gSaveBlock3Ptr->obscursDexState[shadowId / 2] &= ~(0xF << shift);
    gSaveBlock3Ptr->obscursDexState[shadowId / 2] |= state << shift;
}

u32 GetObscursDexPlace(u32 shadowId)
{
    if (shadowId == 0 || shadowId > MAX_SHADOW_ID)
        return 0;
    return gSaveBlock3Ptr->obscursDexPlace[shadowId - 1];
}

void SetObscursDexPlace(u32 shadowId, u32 place)
{
    if (shadowId == 0 || shadowId > MAX_SHADOW_ID)
        return;
    gSaveBlock3Ptr->obscursDexPlace[shadowId - 1] = place;
}

u32 CountObscursDexPurified(void)
{
    u32 count = 0;

    for (u32 id = 1; id <= MAX_SHADOW_ID; id++)
    {
        if (GetObscursDexState(id) == OBSCURS_DEX_PURIFIED)
            count++;
    }
    return count;
}

// Fait monter l'entrée du Dex et note le lieu de la première rencontre.
void NoteMonInObscursDex(struct Pokemon *mon, u32 state)
{
    u32 id = GetMonData(mon, MON_DATA_SHADOW_ID);

    if (id == 0 || id > MAX_SHADOW_ID)
        return;
    if (GetObscursDexPlace(id) == 0)
        SetObscursDexPlace(id, gMapHeader.regionMapSectionId + 1);
    RaiseObscursDexState(id, state);
    // Le premier Obscur autre que Mordudor déclenche l'appel du Prof. If (Célébi a trouvé comment purifier)
    if (state == OBSCURS_DEX_SHADOW && id != SHADOW_ID_MORDUDOR && !FlagGet(FLAG_CELEBI_CALL_DONE))
        FlagSet(FLAG_CELEBI_CALL_PENDING);
}

bool32 IsShadowMissed(u32 shadowId)
{
    return GetObscursDexState(shadowId) == OBSCURS_DEX_MISSED;
}

// Fin d'un combat de Dresseur : les Obscurs qui n'ont pas été capturés sont ratés.
// Ils rejoignent l'équipe du professeur, qui les fait retenter. Le Riolu du rival n'est jamais raté.
void RegisterMissedShadows(void)
{
    for (enum BattleTrainer trainer = B_TRAINER_OPPONENT_A; trainer < MAX_BATTLE_TRAINERS; trainer++)
    {
        if (!(trainer & BIT_SIDE))
            continue;

        for (u32 i = 0; i < PARTY_SIZE; i++)
        {
            struct Pokemon *mon = &gParties[trainer][i];
            u32 id;

            if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || !IsMonShadow(mon))
                continue;
            id = GetMonData(mon, MON_DATA_SHADOW_ID);
            if (id == SHADOW_ID_RIOLU || IsShadowSnagged(id))
                continue;
            RaiseObscursDexState(id, OBSCURS_DEX_MISSED);
        }
    }
}

// Le Prof. If affronte avec les Obscurs ratés : son équipe est reconstruite à chaque fois,
// à partir des Pokémon Obscurs des Dresseurs (Shadow: N dans trainers.party).
static EWRAM_DATA struct Trainer sProfIfTrainer = {0};
static EWRAM_DATA struct TrainerMon sProfIfParty[PARTY_SIZE] = {0};

u32 CountMissedShadows(void)
{
    u32 count = 0;

    for (u32 id = 1; id <= MAX_SHADOW_ID; id++)
    {
        if (IsShadowMissed(id))
            count++;
    }
    return count;
}

u16 GetMissedShadowCount(void)
{
    return CountMissedShadows();
}

const struct Trainer *GetProfIfTrainer(void)
{
    enum DifficultyLevel difficulty = GetTrainerDifficultyLevel(TRAINER_PROF_IF);
    const struct Trainer *source = gTrainers[difficulty];
    u32 count = 0;

    memcpy(&sProfIfTrainer, &source[TRAINER_PROF_IF], sizeof(struct Trainer));
    for (u32 trainer = 0; trainer < TRAINERS_COUNT && count < PARTY_SIZE; trainer++)
    {
        for (u32 i = 0; i < source[trainer].partySize && count < PARTY_SIZE; i++)
        {
            const struct TrainerMon *mon = &source[trainer].party[i];

            if (mon->shadowId != 0 && trainer != TRAINER_PROF_IF && IsShadowMissed(mon->shadowId))
                sProfIfParty[count++] = *mon;
        }
    }
    // Sans Obscur raté, on garde l'équipe modèle : le script ne lance pas le combat.
    if (count != 0)
    {
        sProfIfTrainer.party = sProfIfParty;
        sProfIfTrainer.partySize = count;
    }
    return &sProfIfTrainer;
}

// Seuls les yeux dorés de la lignée dorée de Kraknoix voient l'aura obscure.
static bool32 PlayerHasGoldenEyes(void)
{
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        u32 species = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES_OR_EGG);

        if (species == SPECIES_TRAPINCH_GOLD
         || species == SPECIES_VIBRAVA_GOLD
         || species == SPECIES_FLYGON_GOLD)
            return TRUE;
    }
    return FALSE;
}

// Détecte le Pokémon obscur si possible. Une détection est définitive.
bool32 TryDetectShadowMon(struct Pokemon *mon)
{
    u32 id = GetMonData(mon, MON_DATA_SHADOW_ID);
    bool32 hasId = (id != 0 && id <= MAX_SHADOW_ID);

    if (hasId && (gSaveBlock3Ptr->detectedShadows[(id - 1) / 8] & (1 << ((id - 1) % 8))))
        return TRUE;
    if (!PlayerHasGoldenEyes())
        return FALSE;
    if (hasId)
        gSaveBlock3Ptr->detectedShadows[(id - 1) / 8] |= 1 << ((id - 1) % 8);
    return TRUE;
}

void UpdateShadowHeartStepCounter(void)
{
    // shadowSteps est un u8 : il revient à zéro tous les 256 pas.
    if (++gSaveBlock3Ptr->shadowSteps != 0)
        return;

    for (u32 i = 0; i < PARTY_SIZE; i++)
        ReduceMonHeartGauge(&gParties[B_TRAINER_PLAYER][i], SHADOW_GAUGE_LOSS_STEPS);
}

bool32 CanPurifyMon(struct Pokemon *mon)
{
    return IsMonShadow(mon)
        && !GetMonData(mon, MON_DATA_IS_EGG)
        && GetMonHeartGauge(mon) == 0;
}

static bool32 MonKnowsMoveInSlots(struct Pokemon *mon, enum Move move)
{
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        if (GetMonData(mon, MON_DATA_MOVE1 + i) == move)
            return TRUE;
    }
    return FALSE;
}

// Dernière attaque apprise par niveau que le Pokémon ne connaît pas encore.
static enum Move GetPurificationMove(struct Pokemon *mon)
{
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(GetMonData(mon, MON_DATA_SPECIES));
    u32 level = GetMonData(mon, MON_DATA_LEVEL);
    enum Move found = MOVE_NONE;

    for (u32 i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (learnset[i].level <= level && !MonKnowsMoveInSlots(mon, learnset[i].move))
            found = learnset[i].move;
    }
    return found;
}

// Les attaques de Mordudor à la purification, dans l'ordre de ses attaques Obscures.
static const enum Move sMordudorPurifiedMoves[] = {MOVE_PAY_DAY, MOVE_MALIGNANT_CHAIN, MOVE_BITTER_MALICE};

static void ReplaceShadowMoves(struct Pokemon *mon, u32 shadowId)
{
    u32 ppBonuses = GetMonData(mon, MON_DATA_PP_BONUSES);
    u32 slot = 0;
    u32 shadowRank = 0;
    const struct ObscursDexEntry *entry = GetObscursDexEntry(shadowId);
    enum Move special = entry != NULL ? entry->specialMove : MOVE_NONE;

    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        if (!IsShadowMove(GetMonData(mon, MON_DATA_MOVE1 + i)))
            continue;

        if (shadowId == SHADOW_ID_MORDUDOR && shadowRank < ARRAY_COUNT(sMordudorPurifiedMoves))
            SetMonMoveSlot(mon, sMordudorPurifiedMoves[shadowRank], i);
        else if (shadowRank == 0 && special != MOVE_NONE && !MonKnowsMoveInSlots(mon, special))
            SetMonMoveSlot(mon, special, i); // L'attaque spéciale du tableau, que l'espèce n'apprend pas seule
        else
            SetMonMoveSlot(mon, GetPurificationMove(mon), i);
        shadowRank++;
        ppBonuses &= ~(3 << (i * 2));
    }
    SetMonData(mon, MON_DATA_PP_BONUSES, &ppBonuses);

    // Retire les trous laissés si le Pokémon n'avait plus rien à apprendre.
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        enum Move move = GetMonData(mon, MON_DATA_MOVE1 + i);
        u32 pp = GetMonData(mon, MON_DATA_PP1 + i);

        if (move == MOVE_NONE)
            continue;
        if (slot != i)
        {
            u32 none = MOVE_NONE;
            u32 bonus = (ppBonuses >> (i * 2)) & 3;

            SetMonData(mon, MON_DATA_MOVE1 + slot, &move);
            SetMonData(mon, MON_DATA_PP1 + slot, &pp);
            SetMonData(mon, MON_DATA_MOVE1 + i, &none);
            SetMonData(mon, MON_DATA_PP1 + i, &none);
            ppBonuses &= ~((3 << (i * 2)) | (3 << (slot * 2)));
            ppBonuses |= bonus << (slot * 2);
            SetMonData(mon, MON_DATA_PP_BONUSES, &ppBonuses);
        }
        slot++;
    }
}

void PurifyMon(struct Pokemon *mon)
{
    u32 species = GetMonData(mon, MON_DATA_SPECIES);
    u32 exp = GetMonData(mon, MON_DATA_EXP);
    u32 stored = GetMonData(mon, MON_DATA_SHADOW_EXP);
    u32 maxExp = gExperienceTables[gSpeciesInfo[species].growthRate][MAX_LEVEL];
    u32 shadowId = GetMonData(mon, MON_DATA_SHADOW_ID);
    u32 zero = 0;
    u32 ribbon = TRUE;

    exp = min(exp + stored * SHADOW_PURIFY_EXP_PERCENT / 100, maxExp);

    // Les champs obscurs doivent être vidés tant que le bit est encore posé.
    SetMonData(mon, MON_DATA_HEART_GAUGE, &zero);
    SetMonData(mon, MON_DATA_REVERSE_MODE, &zero);
    SetMonData(mon, MON_DATA_SHADOW_EXP, &zero);
    SetMonData(mon, MON_DATA_SHADOW_ID, &zero);
    SetMonData(mon, MON_DATA_IS_SHADOW, &zero);

    SetMonData(mon, MON_DATA_EXP, &exp);
    CalculateMonStats(mon); // Met à jour le niveau et rend les EV
    ReplaceShadowMoves(mon, shadowId);
    SetMonData(mon, MON_DATA_NATIONAL_RIBBON, &ribbon);
    RaiseObscursDexState(shadowId, OBSCURS_DEX_PURIFIED);
}

// gSpecialVar_0x8004 : emplacement choisi avec ChoosePartyMon.
// Le Pokémon choisi par chooseboxmon : dans l'équipe, ou dans le PC.
static bool32 IsChosenMonInParty(void)
{
    return gSpecialVar_0x8004 < PARTY_SIZE;
}

u16 GetPurifyBlockReason(void)
{
    struct BoxPokemon *boxMon = GetSelectedBoxMonFromPcOrParty();
    u32 id = GetBoxMonData(boxMon, MON_DATA_SHADOW_ID);

    if (!IsBoxMonShadow(boxMon) || GetBoxMonData(boxMon, MON_DATA_IS_EGG))
        return PURIFY_NOT_SHADOW;
    // La jauge se lit sur le Pokémon complet : la copie suffit pour une lecture.
    struct Pokemon mon;
    BoxMonToMon(boxMon, &mon);
    if (GetMonHeartGauge(&mon) != 0)
        return PURIFY_GAUGE_NOT_EMPTY;
    if ((id == SHADOW_ID_RAYQUAZA || id == SHADOW_ID_SYLVEROY) && !PlayerHasGoldenEyes())
        return PURIFY_NEEDS_GOLDEN_EYES;
    return PURIFY_OK;
}

void CanPurifyChosenMon(void)
{
    gSpecialVar_Result = GetPurifyBlockReason() == PURIFY_OK;
}

void PurifyChosenMon(void)
{
    struct BoxPokemon *boxMon;
    struct Pokemon mon;

    if (GetPurifyBlockReason() != PURIFY_OK)
        return;

    if (IsChosenMonInParty())
    {
        PurifyMon(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004]);
        return;
    }
    // Pokémon du PC : on purifie une copie, puis on la range à sa place.
    boxMon = GetSelectedBoxMonFromPcOrParty();
    BoxMonToMon(boxMon, &mon);
    PurifyMon(&mon);
    *boxMon = mon.box;
}

void AddMonShadowExp(struct Pokemon *mon, u32 exp)
{
    u32 stored = GetMonData(mon, MON_DATA_SHADOW_EXP) + exp;

    if (stored > MAX_SHADOW_STORED_EXP)
        stored = MAX_SHADOW_STORED_EXP;
    SetMonData(mon, MON_DATA_SHADOW_EXP, &stored);
}

bool32 IsBoxMonShadow(struct BoxPokemon *boxMon)
{
    return GetBoxMonData(boxMon, MON_DATA_SPECIES) != SPECIES_NONE
        && GetBoxMonData(boxMon, MON_DATA_IS_SHADOW);
}

// Special : le Pokémon choisi (équipe ou PC) est-il obscur ?
void IsSelectedMonShadow(void)
{
    gSpecialVar_Result = IsBoxMonShadow(GetSelectedBoxMonFromPcOrParty());
}
