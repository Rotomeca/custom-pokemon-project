#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Passeur d'Âmes heals 25% max HP when the user KOs the target")
{
    GIVEN {
        PLAYER(SPECIES_DUSKNOIR) { Ability(ABILITY_PASSEUR_D_AMES); HP(100); MaxHP(200); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SHADOW_PUNCH); SEND_OUT(opponent, 1); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_PASSEUR_D_AMES);
        HP_BAR(player, damage: -50);
    }
}

DOUBLE_BATTLE_TEST("Passeur d'Âmes heals 25% max HP when an ally faints")
{
    GIVEN {
        PLAYER(SPECIES_DUSKNOIR) { Ability(ABILITY_PASSEUR_D_AMES); HP(100); MaxHP(200); Speed(1); }
        PLAYER(SPECIES_WOBBUFFET) { HP(1); Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); }
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_TACKLE, target: playerRight); MOVE(opponentRight, MOVE_CELEBRATE); MOVE(playerLeft, MOVE_CELEBRATE); }
    } SCENE {
        ABILITY_POPUP(playerLeft, ABILITY_PASSEUR_D_AMES);
        HP_BAR(playerLeft, damage: -50);
    }
}
