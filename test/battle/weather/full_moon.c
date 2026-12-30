#include "global.h"
#include "battle_util.h"
#include "rtc.h"
#include "test/battle.h"

// Pleine Lune : météo personnalisée (capacité Pleine Lune, talent Astre Lunaire de Séléroc,
// et certaines nuits en extérieur). Voir changements.md.

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_PLEINE_LUNE) == EFFECT_WEATHER);
    ASSUME(GetMoveWeatherType(MOVE_PLEINE_LUNE) == BATTLE_WEATHER_FULL_MOON);
}

SINGLE_BATTLE_TEST("Full Moon lasts 5 turns")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_PLEINE_LUNE); }
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PLEINE_LUNE, player);
        MESSAGE("La pleine lune se lève!");
        MESSAGE("La pleine lune brille.");
        MESSAGE("La pleine lune brille.");
        MESSAGE("La pleine lune brille.");
        MESSAGE("La pleine lune brille.");
        MESSAGE("La lune se voile.");
    }
}

SINGLE_BATTLE_TEST("Lunar Star (Astre Lunaire) sets up a Full Moon for 5 turns on switch-in")
{
    GIVEN {
        WITH_CONFIG(B_ABILITY_WEATHER, GEN_6);
        PLAYER(SPECIES_LUNATONE) { Ability(ABILITY_ASTRE_LUNAIRE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ASTRE_LUNAIRE);
        MESSAGE("La pleine lune se lève!");
        MESSAGE("La pleine lune brille.");
        MESSAGE("La pleine lune brille.");
        MESSAGE("La pleine lune brille.");
        MESSAGE("La pleine lune brille.");
        MESSAGE("La lune se voile.");
    }
}

SINGLE_BATTLE_TEST("Full Moon boosts Ghost, Dark and Moonblast by 1.3x and weakens Psychic and Normal to 0.75x", s16 damage)
{
    enum Move weatherMove, move;
    PARAMETRIZE { weatherMove = MOVE_CELEBRATE;   move = MOVE_SHADOW_BALL; }
    PARAMETRIZE { weatherMove = MOVE_PLEINE_LUNE; move = MOVE_SHADOW_BALL; }
    PARAMETRIZE { weatherMove = MOVE_CELEBRATE;   move = MOVE_DARK_PULSE; }
    PARAMETRIZE { weatherMove = MOVE_PLEINE_LUNE; move = MOVE_DARK_PULSE; }
    PARAMETRIZE { weatherMove = MOVE_CELEBRATE;   move = MOVE_MOONBLAST; }
    PARAMETRIZE { weatherMove = MOVE_PLEINE_LUNE; move = MOVE_MOONBLAST; }
    PARAMETRIZE { weatherMove = MOVE_CELEBRATE;   move = MOVE_PSYCHIC; }
    PARAMETRIZE { weatherMove = MOVE_PLEINE_LUNE; move = MOVE_PSYCHIC; }
    PARAMETRIZE { weatherMove = MOVE_CELEBRATE;   move = MOVE_HYPER_VOICE; }
    PARAMETRIZE { weatherMove = MOVE_PLEINE_LUNE; move = MOVE_HYPER_VOICE; }
    GIVEN {
        ASSUME(GetMoveType(MOVE_SHADOW_BALL) == TYPE_GHOST);
        ASSUME(GetMoveType(MOVE_DARK_PULSE) == TYPE_DARK);
        ASSUME(GetMoveType(MOVE_MOONBLAST) == TYPE_FAIRY);
        ASSUME(GetMoveType(MOVE_PSYCHIC) == TYPE_PSYCHIC);
        ASSUME(GetMoveType(MOVE_HYPER_VOICE) == TYPE_NORMAL);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, weatherMove); }
        TURN { MOVE(player, move, WITH_RNG(RNG_DAMAGE_MODIFIER, 0)); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.3), results[1].damage);
        EXPECT_MUL_EQ(results[2].damage, Q_4_12(1.3), results[3].damage);
        EXPECT_MUL_EQ(results[4].damage, Q_4_12(1.3), results[5].damage);
        EXPECT_MUL_EQ(results[6].damage, Q_4_12(0.75), results[7].damage);
        EXPECT_MUL_EQ(results[8].damage, Q_4_12(0.75), results[9].damage);
    }
}

SINGLE_BATTLE_TEST("Full Moon makes Hidden Power fail, including Unown's")
{
    u32 species;
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    PARAMETRIZE { species = SPECIES_UNOWN; }
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_HIDDEN_POWER) == EFFECT_HIDDEN_POWER);
        PLAYER(species);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_PLEINE_LUNE); }
        TURN { MOVE(player, MOVE_HIDDEN_POWER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PLEINE_LUNE, opponent);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_HIDDEN_POWER, player);
        MESSAGE("Mais cela échoue!");
    }
}

SINGLE_BATTLE_TEST("Full Moon Weather Ball is Ghost and Dark at once: 2x power, both effectivenesses multiply, boosted once", s16 damage)
{
    enum Move weatherMove;
    PARAMETRIZE { weatherMove = MOVE_CELEBRATE; }
    PARAMETRIZE { weatherMove = MOVE_PLEINE_LUNE; }
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_WEATHER_BALL) == EFFECT_WEATHER_BALL);
        ASSUME(GetSpeciesType(SPECIES_WOBBUFFET, 0) == TYPE_PSYCHIC);
        ASSUME(GetSpeciesType(SPECIES_WOBBUFFET, 1) == TYPE_PSYCHIC);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, weatherMove); }
        TURN { MOVE(player, MOVE_WEATHER_BALL, WITH_RNG(RNG_DAMAGE_MODIFIER, 0)); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WEATHER_BALL, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        // Double puissance x4 (Spectre et Ténèbres sur Psy) x1.3 (Pleine Lune, une seule fois).
        // Q_4_12(10.4) déborde de EXPECT_MUL_EQ (max 7.999), et la puissance doublée n'est pas exactement
        // un x2 sur les dégâts (arrondis). On encadre donc le rapport : sans Pleine Lune x1.3 il vaudrait 8,
        // avec le bonus compté deux fois 13.5.
        EXPECT_GE(results[1].damage, results[0].damage * 10);
        EXPECT_LE(results[1].damage, results[0].damage * 105 / 10);
    }
}

SINGLE_BATTLE_TEST("Full Moon Weather Ball doesn't affect Normal-type Pokémon")
{
    GIVEN {
        ASSUME(GetSpeciesType(SPECIES_SNORLAX, 0) == TYPE_NORMAL);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, MOVE_PLEINE_LUNE); }
        TURN { MOVE(player, MOVE_WEATHER_BALL, WITH_RNG(RNG_DAMAGE_MODIFIER, 0)); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PLEINE_LUNE, player);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_WEATHER_BALL, player);
    }
}

SINGLE_BATTLE_TEST("Full Moon Weather Ball gets STAB from a Dark-type user", s16 damage)
{
    u32 species;
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    PARAMETRIZE { species = SPECIES_UMBREON; }
    GIVEN {
        ASSUME(GetSpeciesType(SPECIES_UMBREON, 0) == TYPE_DARK);
        ASSUME(GetSpeciesType(SPECIES_UMBREON, 1) == TYPE_DARK);
        PLAYER(species) { SpAttack(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_PLEINE_LUNE); }
        TURN { MOVE(player, MOVE_WEATHER_BALL); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WEATHER_BALL, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.5), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Full Moon makes Moonlight recover 2/3 of the user's max HP")
{
    GIVEN {
        WITH_CONFIG(B_TIME_OF_DAY_HEALING_MOVES, GEN_3);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); MaxHP(300); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_PLEINE_LUNE); }
        TURN { MOVE(player, MOVE_MOONLIGHT); }
    } SCENE {
        HP_BAR(player, damage: -(300 * 2 / 3));
    }
}

SINGLE_BATTLE_TEST("Full Moon makes Synthesis and Morning Sun recover 1/4 of the user's max HP")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_SYNTHESIS; }
    PARAMETRIZE { move = MOVE_MORNING_SUN; }
    GIVEN {
        WITH_CONFIG(B_TIME_OF_DAY_HEALING_MOVES, GEN_3);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); MaxHP(400); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_PLEINE_LUNE); }
        TURN { MOVE(player, move, WITH_RNG(RNG_DAMAGE_MODIFIER, 0)); }
    } SCENE {
        HP_BAR(player, damage: -(400 / 4));
    }
}

SINGLE_BATTLE_TEST("Full Moon halves Solar Beam's power", s16 damage)
{
    enum Move weatherMove;
    PARAMETRIZE { weatherMove = MOVE_CELEBRATE; }
    PARAMETRIZE { weatherMove = MOVE_PLEINE_LUNE; }
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_SOLAR_BEAM) == EFFECT_SOLAR_BEAM);
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_POWER_HERB); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, weatherMove); }
        TURN { MOVE(player, MOVE_SOLAR_BEAM); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SOLAR_BEAM, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(0.5), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Full Moon makes status moves never miss")
{
    PASSES_RANDOMLY(100, 100, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_HYPNOSIS) < 100);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_PLEINE_LUNE); }
        TURN { MOVE(player, MOVE_HYPNOSIS); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_HYPNOSIS, player);
        STATUS_ICON(opponent, sleep: TRUE);
    }
}

SINGLE_BATTLE_TEST("Full Moon lowers the priority of status moves by one")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(10); }
    } WHEN {
        TURN { MOVE(player, MOVE_PLEINE_LUNE); }
        TURN { MOVE(player, MOVE_GROWL); MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PLEINE_LUNE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_GROWL, player);
    }
}

SINGLE_BATTLE_TEST("Full Moon: Prankster and the priority drop cancel each other out")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); }
        OPPONENT(SPECIES_VOLBEAT) { Ability(ABILITY_PRANKSTER); Speed(10); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_PLEINE_LUNE); }
        TURN { MOVE(player, MOVE_SCRATCH); MOVE(opponent, MOVE_CONFUSE_RAY); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PLEINE_LUNE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CONFUSE_RAY, opponent);
    }
}

SINGLE_BATTLE_TEST("Full Moon lets Prankster-affected moves affect Dark-type Pokémon")
{
    GIVEN {
        WITH_CONFIG(B_PRANKSTER_DARK_TYPES, GEN_7);
        ASSUME(GetSpeciesType(SPECIES_UMBREON, 0) == TYPE_DARK);
        PLAYER(SPECIES_UMBREON);
        OPPONENT(SPECIES_VOLBEAT) { Ability(ABILITY_PRANKSTER); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_PLEINE_LUNE); }
        TURN { MOVE(opponent, MOVE_CONFUSE_RAY); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PLEINE_LUNE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CONFUSE_RAY, opponent);
        NOT MESSAGE("Ça n'affecte pas Noctali…");
    }
}

SINGLE_BATTLE_TEST("Full Moon doesn't transform Castform")
{
    GIVEN {
        PLAYER(SPECIES_CASTFORM_NORMAL) { Ability(ABILITY_FORECAST); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_PLEINE_LUNE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PLEINE_LUNE, opponent);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_CASTFORM_NORMAL);
    }
}

TEST("Full Moon nights: 25 fixed dates per year, twice the number of full moons")
{
    u32 count = 0;

    for (u32 month = MONTH_JAN; month <= MONTH_DEC; month++)
    {
        for (u32 day = 1; day <= 31; day++)
        {
            if (IsFullMoonDate(month, day))
                count++;
        }
    }
    EXPECT_EQ(count, 25);
    EXPECT(IsFullMoonDate(MONTH_JAN, 8));
    EXPECT(!IsFullMoonDate(MONTH_JAN, 9));
}

AI_SINGLE_BATTLE_TEST("AI doesn't use Hidden Power under a Full Moon")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_LUNATONE) { Ability(ABILITY_ASTRE_LUNAIRE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_HIDDEN_POWER, MOVE_TACKLE); }
    } WHEN {
        TURN { EXPECT_MOVE(opponent, MOVE_TACKLE); }
    }
}

// Pleine Lune n'est utile à l'IA que si elle a une attaque Spectre ou Ténèbres (ou Lune Spectrale, Pouvoir Lunaire…) :
// les attaques Psy et Normal y sont affaiblies. Test générique « above Splash » : test/battle/ai/values_moves_over_splash.c
AI_SINGLE_BATTLE_TEST("Full Moon is used by the AI when it has a Ghost move")
{
    GIVEN {
        ASSUME(GetMoveType(MOVE_SHADOW_BALL) == TYPE_GHOST);
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_SPLASH, MOVE_PLEINE_LUNE, MOVE_SHADOW_BALL); }
    } WHEN {
        TURN { EXPECT_MOVE(opponent, MOVE_PLEINE_LUNE); }
    }
}

AI_SINGLE_BATTLE_TEST("Full Moon is not used by the AI when it only has Psychic or Normal moves")
{
    GIVEN {
        ASSUME(GetMoveType(MOVE_PSYCHIC) == TYPE_PSYCHIC);
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_PLEINE_LUNE, MOVE_PSYCHIC); }
    } WHEN {
        TURN { NOT_EXPECT_MOVE(opponent, MOVE_PLEINE_LUNE); }
    }
}
