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

// Specials (data/specials.inc)
void CanPurifyChosenMon(void);
void PurifyChosenMon(void);

#endif // GUARD_SHADOW_H
