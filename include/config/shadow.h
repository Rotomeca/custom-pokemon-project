#ifndef GUARD_CONFIG_SHADOW_H
#define GUARD_CONFIG_SHADOW_H

// Pokémon Obscurs (Pokémon XD)

#define SHADOW_HEART_GAUGE_MAX          3000 // Jauge de conscience pleine

#define SHADOW_GAUGE_LOSS_BATTLE        100  // Envoyé au combat, une fois par combat
#define SHADOW_GAUGE_LOSS_CALL          300  // Appel en mode Retour
#define SHADOW_GAUGE_LOSS_STEPS         100  // Tous les SHADOW_STEPS pas
#define SHADOW_STEPS                    256

// Pourcentage de jauge restante sous lequel chaque élément se débloque
#define SHADOW_UNLOCK_MOVE_1_PERCENT    80
#define SHADOW_UNLOCK_MOVE_2_PERCENT    60
#define SHADOW_UNLOCK_MOVE_3_PERCENT    40
#define SHADOW_SHOW_NATURE_PERCENT      60
#define SHADOW_SHOW_EXP_PERCENT         20

#define SHADOW_REVERSE_MODE_CHANCE      20   // % après une attaque Obscure
#define SHADOW_REVERSE_MODE_HP_FRACTION 16   // Perd 1/16 des PV max par tour
#define SHADOW_REVERSE_DISOBEY_CHANCE   30   // % sur une attaque normale

#define SHADOW_SPEED_BOOST_PERCENT      150  // Vitesse en combat (100 = aucun bonus)
#define MAX_SHADOW_STORED_EXP           0xFFFFFF
#define SHADOW_TINT_COLOR               RGB(12, 2, 20) // Teinte violette du sprite
#define SHADOW_TINT_COEFF               6              // 0 à 16
#define SHADOW_PERFUME_GAUGE_LOSS       500  // Parfum
#define SHADOW_PERFUME_DARK_GAUGE_LOSS  1000 // Parfum Sombre (le Parfum Pur vide toute la jauge)
#define SHADOW_PURIFY_EXP_PERCENT       80   // Part de l'EXP en réserve rendue à la purification

#define MAX_SHADOW_ID                   130  // Les 130 Pokémon Obscurs
#define SHADOW_ID_MORDUDOR              1    // Donné par le Professeur
#define SHADOW_ID_MELOETTA              2    // Donnée à Vergazon
#define SHADOW_ID_RIOLU                 3    // Riolu du rival : incapturable, jamais raté
#define SHADOW_ID_RAYQUAZA              126  // Il faut les yeux dorés pour le purifier
#define SHADOW_ID_SYLVEROY              130  // Sauvage, source du Groupe Ombre
#define SHADOW_MORDUDOR_UNLOCK_PERCENT  40   // Pourcentage de jauge sous lequel Ruée d'Or se débloque

#endif // GUARD_CONFIG_SHADOW_H
