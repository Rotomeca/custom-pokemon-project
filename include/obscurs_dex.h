#ifndef GUARD_OBSCURS_DEX_H
#define GUARD_OBSCURS_DEX_H

struct ObscursDexEntry
{
    u16 species;
    u16 specialMove; // Attaque spéciale de la purification
    u8 level;
};

const struct ObscursDexEntry *GetObscursDexEntry(u32 shadowId);
void Task_OpenObscursDexFromStartMenu(u8 taskId);

#endif // GUARD_OBSCURS_DEX_H
