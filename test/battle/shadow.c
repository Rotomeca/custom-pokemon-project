#include "global.h"
#include "test/battle.h"
#include "shadow.h"

SINGLE_BATTLE_TEST("Shadow moves are super effective against normal Pokémon and weak against Shadow ones", s16 damage)
{
    bool32 shadowTarget;
    PARAMETRIZE { shadowTarget = FALSE; }
    PARAMETRIZE { shadowTarget = TRUE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Shadow(shadowTarget); }
    } WHEN {
        TURN { MOVE(player, MOVE_CHARGE_NOIRE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CHARGE_NOIRE, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[1].damage, Q_4_12(4.0), results[0].damage);
    }
}

SINGLE_BATTLE_TEST("Shadow moves do not use PP")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { MovesWithPP({MOVE_CHARGE_NOIRE, 5}); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CHARGE_NOIRE); }
    } THEN {
        EXPECT_EQ(player->pp[0], 5);
    }
}

SINGLE_BATTLE_TEST("Shadow End costs half of the user's current HP")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { HP(200); MaxHP(400); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_RETOUR_NOIR); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_RETOUR_NOIR, player);
        HP_BAR(opponent);
        HP_BAR(player, damage: 100);
    }
}

SINGLE_BATTLE_TEST("Shadow Half halves every Pokémon's HP")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { HP(200); MaxHP(400); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(300); MaxHP(400); }
    } WHEN {
        TURN { MOVE(player, MOVE_CHUTE_NOIRE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CHUTE_NOIRE, player);
        HP_BAR(player, damage: 100);
        HP_BAR(opponent, damage: 150);
    }
}

SINGLE_BATTLE_TEST("Shadow Sky damages only non-Shadow Pokémon")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Shadow(TRUE); MaxHP(320); HP(320); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(320); HP(320); }
    } WHEN {
        TURN { MOVE(player, MOVE_CIEL_NOIR); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CIEL_NOIR, player);
        HP_BAR(opponent, damage: 20);
        NOT HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Shadow Shed removes Reflect and Light Screen")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_REFLECT); }
        TURN { MOVE(opponent, MOVE_LIGHT_SCREEN); MOVE(player, MOVE_PERCEE_NOIRE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PERCEE_NOIRE, player);
    } THEN {
        EXPECT(!(gSideStatuses[B_SIDE_OPPONENT] & SIDE_STATUS_SCREEN_ANY));
    }
}

DOUBLE_BATTLE_TEST("Shadow Panic confuses both foes")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_FOLIE_NOIRE); }
    } THEN {
        EXPECT(opponentLeft->volatiles.confusionTurns > 0);
        EXPECT(opponentRight->volatiles.confusionTurns > 0);
    }
}

DOUBLE_BATTLE_TEST("Shadow Hold traps both foes")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_BLOCAGE_NOIR); }
    } THEN {
        EXPECT(opponentLeft->volatiles.escapePrevention);
        EXPECT(opponentRight->volatiles.escapePrevention);
    }
}

SINGLE_BATTLE_TEST("Shadow Pokémon can be snagged from a Trainer, who then sends the next one")
{
    GIVEN {
        GIVE_PLAYER_ITEM(ITEM_SNAG_MACHINE, 1);
        GIVE_PLAYER_ITEM(ITEM_MASTER_BALL, 1);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_TRAPINCH_GOLD);
        OPPONENT(SPECIES_CATERPIE) { Shadow(TRUE); }
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { USE_ITEM(player, ITEM_MASTER_BALL); SEND_OUT(opponent, 1); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(opponent->species, SPECIES_WYNAUT);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_SPECIES), SPECIES_CATERPIE);
        EXPECT(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_IS_SHADOW));
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES), SPECIES_NONE);
    }
}

SINGLE_BATTLE_TEST("Shadow snag: taking the Trainer's last Pokémon wins the battle")
{
    GIVEN {
        GIVE_PLAYER_ITEM(ITEM_SNAG_MACHINE, 1);
        GIVE_PLAYER_ITEM(ITEM_MASTER_BALL, 1);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_TRAPINCH_GOLD);
        OPPONENT(SPECIES_CATERPIE) { Shadow(TRUE); }
    } WHEN {
        TURN { USE_ITEM(player, ITEM_MASTER_BALL); }
    } THEN {
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_WON);
    }
}

SINGLE_BATTLE_TEST("Shadow snag: the Rotomeca Ball captures a Trainer's Shadow Pokémon")
{
    GIVEN {
        GIVE_PLAYER_ITEM(ITEM_SNAG_MACHINE, 1);
        GIVE_PLAYER_ITEM(ITEM_ROTOMECA_BALL, 1);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_TRAPINCH_GOLD);
        OPPONENT(SPECIES_MEWTWO) { Shadow(TRUE); }
    } WHEN {
        TURN { USE_ITEM(player, ITEM_ROTOMECA_BALL); }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_SPECIES), SPECIES_MEWTWO);
        EXPECT(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_IS_SHADOW));
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_WON);
    }
}

SINGLE_BATTLE_TEST("Shadow snag: the Obscur Ball is x4 on a Trainer's Shadow Pokémon")
{
    u32 poke, obscur;
    GIVEN {
        GIVE_PLAYER_ITEM(ITEM_SNAG_MACHINE, 1);
        GIVE_PLAYER_ITEM(ITEM_POKE_BALL, 1);
        GIVE_PLAYER_ITEM(ITEM_OBSCUR_BALL, 1);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_TRAPINCH_GOLD);
        OPPONENT(SPECIES_CATERPIE) { Shadow(TRUE); }
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { USE_ITEM(player, ITEM_POKE_BALL, WITH_RNG(RNG_BALLTHROW_SHAKE, MAX_u16)); }
        TURN { USE_ITEM(player, ITEM_OBSCUR_BALL, WITH_RNG(RNG_BALLTHROW_SHAKE, MAX_u16)); }
    } SCENE {
        CATCHING_CHANCE(&poke);
        CATCHING_CHANCE(&obscur);
    } THEN {
        EXPECT_GT(obscur, poke * 3);
    }
}

SINGLE_BATTLE_TEST("Shadow snag: the Obscur Ball is refused on a Trainer's normal Pokémon")
{
    GIVEN {
        GIVE_PLAYER_ITEM(ITEM_SNAG_MACHINE, 1);
        GIVE_PLAYER_ITEM(ITEM_OBSCUR_BALL, 1);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_CATERPIE);
    } WHEN {
        TURN { USE_ITEM(player, ITEM_OBSCUR_BALL); }
    } SCENE {
        MESSAGE("L'adversaire détourne la Poké Ball!");
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES), SPECIES_CATERPIE);
    }
}

DOUBLE_BATTLE_TEST("Shadow snag: the ball goes to the Shadow Pokémon in a double battle")
{
    GIVEN {
        GIVE_PLAYER_ITEM(ITEM_SNAG_MACHINE, 1);
        GIVE_PLAYER_ITEM(ITEM_MASTER_BALL, 1);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        PLAYER(SPECIES_TRAPINCH_GOLD);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_CATERPIE) { Shadow(TRUE); }
    } WHEN {
        TURN { USE_ITEM(playerLeft, ITEM_MASTER_BALL); MOVE(playerRight, MOVE_CELEBRATE); MOVE(opponentLeft, MOVE_CELEBRATE); }
        TURN { MOVE(playerLeft, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][3], MON_DATA_SPECIES), SPECIES_CATERPIE);
        EXPECT_EQ(opponentLeft->species, SPECIES_WOBBUFFET);
        EXPECT_GT(opponentLeft->hp, 0);
    }
}

SINGLE_BATTLE_TEST("Shadow moves can trigger Reverse Mode")
{
    PASSES_RANDOMLY(SHADOW_REVERSE_MODE_CHANCE, 100, RNG_SHADOW_REVERSE_MODE);
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Shadow(TRUE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CHARGE_NOIRE); }
    } SCENE {
        MESSAGE("Qulbutoké entre en\nmode Retour!\pAppuie sur L pour l'appeler.\p");
    }
}

SINGLE_BATTLE_TEST("Shadow Reverse Mode hurts the Pokémon at the end of each turn")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Shadow(TRUE); ReverseMode(TRUE); MaxHP(320); HP(320); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, WITH_RNG(RNG_SHADOW_DISOBEY, FALSE)); }
    } SCENE {
        HP_BAR(player, damage: 20);
    }
}

SINGLE_BATTLE_TEST("Shadow Reverse Mode can make the Pokémon refuse a normal move")
{
    PASSES_RANDOMLY(SHADOW_REVERSE_DISOBEY_CHANCE, 100, RNG_SHADOW_DISOBEY);
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Shadow(TRUE); ReverseMode(TRUE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
    }
}

SINGLE_BATTLE_TEST("Shadow Pokémon can't select its normal moves while its heart is closed")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Shadow(TRUE); HeartGauge(SHADOW_HEART_GAUGE_MAX); Moves(MOVE_CELEBRATE, MOVE_CHARGE_NOIRE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, allowed: FALSE); MOVE(player, MOVE_CHARGE_NOIRE); }
    }
}

WILD_BATTLE_TEST("Shadow Pokémon stores its Exp. Points instead of gaining them")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(50); Shadow(TRUE); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        NOT EXPERIENCE_BAR(player);
    } THEN {
        EXPECT(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SHADOW_EXP) > 0);
    }
}

AI_SINGLE_BATTLE_TEST("Shadow Half is used by the AI only when it has less HP than its target")
{
    u32 hp;
    enum Move expected;

    PARAMETRIZE { hp = 50;  expected = MOVE_CHUTE_NOIRE; }
    PARAMETRIZE { hp = 200; expected = MOVE_SPLASH; }
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_CHUTE_NOIRE) == EFFECT_SHADOW_HALF);
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET) { HP(200); MaxHP(200); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(hp); MaxHP(200); Moves(MOVE_SPLASH, MOVE_CHUTE_NOIRE); }
    } WHEN {
        if (hp < 200)
            TURN { EXPECT_MOVE(opponent, expected); }
        else
            TURN { SCORE_GT(opponent, MOVE_SPLASH, MOVE_CHUTE_NOIRE); }
    }
}

AI_SINGLE_BATTLE_TEST("Shadow Sky is used by the AI against non-Shadow Pokémon")
{
    GIVEN {
        ASSUME(GetMoveWeatherType(MOVE_CIEL_NOIR) == BATTLE_WEATHER_SHADOW);
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Shadow(TRUE); Moves(MOVE_SPLASH, MOVE_CIEL_NOIR); }
    } WHEN {
        TURN { EXPECT_MOVE(opponent, MOVE_CIEL_NOIR); }
    }
}

SINGLE_BATTLE_TEST("Shadow detection: without golden eyes, a foe shows no aura and its Shadow moves are a mystery")
{
    GIVEN {
        GIVE_PLAYER_ITEM(ITEM_SNAG_MACHINE, 1);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Shadow(TRUE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_CHARGE_NOIRE); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_SHADOW_AURA);
        MESSAGE("Qulbutoké ennemi utilise\nune étrange attaque!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CHARGE_NOIRE, opponent);
    } THEN {
        EXPECT_EQ(GetSnagTargetBattler(), MAX_BATTLERS_COUNT);
    }
}

SINGLE_BATTLE_TEST("Shadow detection: the golden line in the party reveals the foe's aura and moves")
{
    u32 species;
    PARAMETRIZE { species = SPECIES_TRAPINCH_GOLD; }
    PARAMETRIZE { species = SPECIES_VIBRAVA_GOLD; }
    PARAMETRIZE { species = SPECIES_FLYGON_GOLD; }
    GIVEN {
        GIVE_PLAYER_ITEM(ITEM_SNAG_MACHINE, 1);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(species);
        OPPONENT(SPECIES_WOBBUFFET) { Shadow(TRUE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_CHARGE_NOIRE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_SHADOW_AURA);
        MESSAGE("Qulbutoké ennemi est\nun Pokémon Obscur!");
        MESSAGE("Qulbutoké ennemi utilise\nCharge Noire!");
    } THEN {
        EXPECT_NE(GetSnagTargetBattler(), MAX_BATTLERS_COUNT);
    }
}

SINGLE_BATTLE_TEST("Shadow detection: a Shadow Pokémon sent out mid-battle shows its aura")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_TRAPINCH_GOLD);
        OPPONENT(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET) { Shadow(TRUE); }
    } WHEN {
        TURN { SWITCH(opponent, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_SHADOW_AURA);
        MESSAGE("Qulbutoké ennemi est\nun Pokémon Obscur!");
    }
}

SINGLE_BATTLE_TEST("Shadow detection: the player's own Shadow Pokémon needs no golden eyes")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Shadow(TRUE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CHARGE_NOIRE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_SHADOW_AURA);
        MESSAGE("Qulbutoké utilise\nCharge Noire!");
    }
}

SINGLE_BATTLE_TEST("Missed Shadow: a Shadow foe left at the end of a trainer fight is registered as missed")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Shadow(TRUE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPLASH); }
    } THEN {
        u32 id = 40;
        SetMonData(&gEnemyParty[0], MON_DATA_SHADOW_ID, &id);
        EXPECT_EQ(GetObscursDexState(40), OBSCURS_DEX_UNKNOWN);
        RegisterMissedShadows();
        EXPECT(IsShadowMissed(40));
    }
}

SINGLE_BATTLE_TEST("Missed Shadow: a snagged Shadow and the rival's Riolu are never missed")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Shadow(TRUE); }
        OPPONENT(SPECIES_RIOLU) { Shadow(TRUE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPLASH); }
    } THEN {
        u32 id = 41;
        u32 riolu = SHADOW_ID_RIOLU;
        SetMonData(&gEnemyParty[0], MON_DATA_SHADOW_ID, &id);
        SetMonData(&gEnemyParty[1], MON_DATA_SHADOW_ID, &riolu);
        SetShadowSnagged(41);
        RegisterMissedShadows();
        EXPECT(!IsShadowMissed(41));
        EXPECT(!IsShadowMissed(SHADOW_ID_RIOLU));
    }
}

TEST("Obscurs Dex: a state never goes back down")
{
    RaiseObscursDexState(50, OBSCURS_DEX_SHADOW);
    RaiseObscursDexState(50, OBSCURS_DEX_MISSED);
    EXPECT_EQ(GetObscursDexState(50), OBSCURS_DEX_SHADOW);
    RaiseObscursDexState(51, OBSCURS_DEX_PURIFIED);
    EXPECT_EQ(GetObscursDexState(50), OBSCURS_DEX_SHADOW);
    EXPECT_EQ(GetObscursDexState(51), OBSCURS_DEX_PURIFIED);
}

SINGLE_BATTLE_TEST("Rythme Noir : Voix Cassée ne le change pas en type Combat", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_NONE; }
    PARAMETRIZE { ability = ABILITY_VOIX_CASSEE; }
    GIVEN {
        ASSUME(IsSoundMove(MOVE_RYTHME_NOIR));
        ASSUME(GetMoveType(MOVE_RYTHME_NOIR) == TYPE_SHADOW);
        PLAYER(SPECIES_WOBBUFFET) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_RYTHME_NOIR); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Rythme Noir : Brouhaha obscur, personne ne peut s'endormir")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_RYTHME_NOIR); }
        TURN { MOVE(opponent, MOVE_SPLASH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_RYTHME_NOIR, player);
        MESSAGE("Qulbutoké continue son brouhaha!");
    }
}
