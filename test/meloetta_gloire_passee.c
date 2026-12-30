#include "global.h"
#include "event_data.h"
#include "item_menu.h"
#include "pokemon.h"
#include "test/overworld_script.h"
#include "test/test.h"

TEST("(Meloetta Gloire Passée) Danseuse a Jambes Cassées, Chanteuse a Voix Cassée")
{
    EXPECT_EQ(GetSpeciesAbility(SPECIES_MELOETTA_GLOIRE_PASSE, 0), ABILITY_JAMBES_CASSEES);
    EXPECT_EQ(GetSpeciesAbility(SPECIES_MELOETTA_GLOIRE_PASSE, 2), ABILITY_VOIX_CASSEE);
    EXPECT_EQ(GetSpeciesAbility(SPECIES_MELOETTA_GLOIRE_PASSE_CHANTEUSE, 0), ABILITY_JAMBES_CASSEES);
    EXPECT_EQ(GetSpeciesAbility(SPECIES_MELOETTA_GLOIRE_PASSE_CHANTEUSE, 2), ABILITY_VOIX_CASSEE);
}

TEST("(Meloetta Gloire Passée) L'apparence suit l'emplacement du talent")
{
    EXPECT_EQ(GetMeloettaGloirePasseFormForAbilityNum(SPECIES_MELOETTA_GLOIRE_PASSE, 2), SPECIES_MELOETTA_GLOIRE_PASSE_CHANTEUSE);
    EXPECT_EQ(GetMeloettaGloirePasseFormForAbilityNum(SPECIES_MELOETTA_GLOIRE_PASSE_CHANTEUSE, 0), SPECIES_MELOETTA_GLOIRE_PASSE);
    EXPECT_EQ(GetMeloettaGloirePasseFormForAbilityNum(SPECIES_MELOETTA_ARIA, 2), SPECIES_MELOETTA_ARIA);
}

TEST("(Meloetta Gloire Passée) La Partition Oubliée alterne entre Forme Chant et Gloire Passée")
{
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_MELOETTA_ARIA, 20, 0, OTID_STRUCT_PLAYER_ID);
    gSpecialVar_ItemId = ITEM_PARTITION_OUBLIEE;

    EXPECT(TryFormChange(&gParties[B_TRAINER_PLAYER][0], FORM_CHANGE_ITEM_USE, B_TRAINER_PLAYER));
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_MELOETTA_GLOIRE_PASSE);
    EXPECT(TryFormChange(&gParties[B_TRAINER_PLAYER][0], FORM_CHANGE_ITEM_USE, B_TRAINER_PLAYER));
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_MELOETTA_ARIA);
}

TEST("(Meloetta Gloire Passée) La Partition Oubliée n'a aucun effet sur une Meloetta Obscure")
{
    u32 shadow = TRUE;
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_MELOETTA_GLOIRE_PASSE, 20, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_IS_SHADOW, &shadow);
    gSpecialVar_ItemId = ITEM_PARTITION_OUBLIEE;

    EXPECT(!TryFormChange(&gParties[B_TRAINER_PLAYER][0], FORM_CHANGE_ITEM_USE, B_TRAINER_PLAYER));
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_MELOETTA_GLOIRE_PASSE);
}
