#ifndef GUARD_SHADOW_H
#define GUARD_SHADOW_H

#include "config/shadow.h"

struct Pokemon;

bool32 IsMonShadow(struct Pokemon *mon);
bool32 IsBoxMonShadow(struct BoxPokemon *boxMon);
void AddMonShadowExp(struct Pokemon *mon, u32 exp);
void MakeMonShadow(struct Pokemon *mon, u32 shadowId);
u32 GetMonHeartGauge(struct Pokemon *mon);
u32 GetMonHeartGaugePercent(struct Pokemon *mon);
void ReduceMonHeartGauge(struct Pokemon *mon, u32 amount);
bool32 IsShadowMove(enum Move move);
bool32 IsMonMoveSlotLocked(struct Pokemon *mon, u32 moveSlot);
bool32 IsShadowSnagged(u32 shadowId);
void SetShadowSnagged(u32 shadowId);
void UpdateShadowHeartStepCounter(void);
bool32 TryDetectShadowMon(struct Pokemon *mon);
bool32 CanPurifyMon(struct Pokemon *mon);
void PurifyMon(struct Pokemon *mon);

// Pourquoi le Pokémon choisi (équipe ou PC) ne peut pas être purifié par Célébi
enum PurifyBlockReason
{
    PURIFY_OK,
    PURIFY_NOT_SHADOW,
    PURIFY_GAUGE_NOT_EMPTY,
    PURIFY_NEEDS_GOLDEN_EYES, // Rayquaza et Sylveroy
};

// Obscurs Dex : l'état ne fait que monter (?, Vu, Raté, Obscur, Purifié)
enum ObscursDexState
{
    OBSCURS_DEX_UNKNOWN,
    OBSCURS_DEX_SEEN,
    OBSCURS_DEX_MISSED, // Raté : chez le professeur, à retenter
    OBSCURS_DEX_SHADOW,
    OBSCURS_DEX_PURIFIED,
};

u32 GetObscursDexState(u32 shadowId);
void RaiseObscursDexState(u32 shadowId, u32 state);
u32 GetObscursDexPlace(u32 shadowId); // MAPSEC + 1, 0 si inconnu
void SetObscursDexPlace(u32 shadowId, u32 place);
u32 CountObscursDexPurified(void);
void NoteMonInObscursDex(struct Pokemon *mon, u32 state);
bool32 IsShadowMissed(u32 shadowId);
u32 CountMissedShadows(void);

// Specials (data/specials.inc)
u16 GetMissedShadowCount(void);
u16 GetPurifyBlockReason(void);
void RegisterMissedShadows(void);

// Specials (data/specials.inc)
void CanPurifyChosenMon(void);
void PurifyChosenMon(void);

#endif // GUARD_SHADOW_H
