#ifndef GUARD_SCRIPT_POKEMON_UTIL_H
#define GUARD_SCRIPT_POKEMON_UTIL_H

u32 ScriptGiveMon(enum Species species, u8 level, enum Item item);
u8 ScriptGiveEgg(enum Species species);
void CreateScriptedWildMon(enum Species species, u8 level, enum Item item);
void CreateScriptedDoubleWildMon(enum Species species, u8 level, enum Item item, enum Species species2, u8 level2, enum Item item2);
void ScriptSetMonMoveSlot(u8 monIndex, enum Move move, u8 slot);
void ReducePlayerPartyToSelectedMons(void);
void HealPlayerParty(void);
void Script_GetChosenMonOffensiveEVs(void);
void Script_GetChosenMonDefensiveEVs(void);
void Script_GetChosenMonOffensiveIVs(void);
void Script_GetChosenMonDefensiveIVs(void);

u16 GiveFacteurEgg(void);
u16 GiveGrandpaKraknoix(void);
u16 GiveVoyageurSepiatop(void);
u16 GiveRustboroTaupikeau(void);
u16 GiveFortreeTerracool(void);
u16 GivePacifidlogPoltchageist(void);
u16 GiveBattleFrontierMotisma(void);
u16 GiveMordudorObscur(void);
u16 GiveMeloettaGloirePassee(void);
bool8 PartyHasArtistRibbon(void);
u16 GetGrandpaMonInParty(void);

// ID du grand-père : trop grand pour les 16 bits affichés, l'écran de résumé le traite à part
#define GRANDPA_OT_ID 99999
#define VOYAGEUR_OT_ID 1

#endif // GUARD_SCRIPT_POKEMON_UTIL_H
