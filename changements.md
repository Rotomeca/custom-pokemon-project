# Changements du hack

Base : pokeemerald-expansion (commit `1b077e5cb4`, version 1.16.4). Ce document couvre les commits jusqu'à `cc2dbe94f3` (30/12/2026).

## Sommaire

1. [Aventure et scénario](#1-aventure-et-scénario)
2. [Mécaniques de combat](#2-mécaniques-de-combat)
3. [Talents](#3-talents)
4. [Attaques](#4-attaques)
5. [Objets](#5-objets)
6. [Équilibrage de Pokémon existants](#6-équilibrage-de-pokémon-existants)
7. [Confort et technique](#7-confort-et-technique)
8. [Autres modifications](#8-autres-modifications)
9. [Points à vérifier](#9-points-à-vérifier)
10. [Historique des commits](#10-historique-des-commits)
- [Annexe A : rencontres sauvages](#annexe-a--rencontres-sauvages)
- [Annexe B : Fakedex](#annexe-b--fakedex)
- [Annexe C : champions, Ligue et Timmy](#annexe-c--champions-ligue-et-timmy)
- [Annexe D : tous les dresseurs modifiés](#annexe-d--tous-les-dresseurs-modifiés)
- [Annexe E : Pokémon Obscurs](#annexe-e--pokémon-obscurs)

## 1. Aventure et scénario

### Starters

| Joueur | Plante | Feu | Eau |
|---|---|---|---|
| Garçon | Chétiflor | Salamèche | Kaiminus |
| Fille | Germignon | Feunnec | Gobou |

- Le premier combat se fait contre Compagnol, qui remplace aussi Zigzaton sur la carte de la route 101.

### Pokémon offerts

| Quand | Qui | Cadeau |
|---|---|---|
| Route 103, avant le premier duel | Rivale ou rival | Fectre (starter Plante), Geneau (starter Feu) ou Acéteau (starter Eau). Niv. 5, IV 31, Bizarre Ball, 1 chance sur 2 d'être chromatique |
| Laboratoire, avec le Pokédex | Prof. Seko | Singe du type manquant, niv. 5, toujours chromatique, talent caché, attaque spéciale : Flotajou (`Haute pression`), Feuillajou (`Coloplante`) ou Flamajou (`Exifeu`) |
| Première sortie de l'arène de Clémentiville | Norman | Kraknoix du grand-père (voir ci-dessous) |
| Centre Pokémon de Clémentiville | Facteur (combat à gagner d'abord) | Œuf de Souriverte, talent normal au hasard, Bizarre Ball |
| Arène de Vermilava | Facteur | Œuf de Souriverte avec talent caché et attaques spéciales |
| Route Victoire | Timmy, après son combat | Floette Éternelle femelle, niv. 45 |

**Attaques des œufs**

- Clémentiville : Prio-Parade, Écras'Face, Jet de Sable.
- Vermilava : Flamme Croix, Évo-Écolo, Poliroche, Évo-Fabulo.

**Kraknoix du grand-père**

- Niveau 5, Mémoire Ball.
- Attaques : Myria-Vagues, Crocs Givre, Toile Élek, Esprit Dragon.
- Dresseur d'origine « Pépé », ID 99999.
- Forme dorée (yeux dorés), qui évolue en Vibraninf doré puis Libégon doré. Ces deux formes ont encore les visuels d'origine.
- Chromatique si le nom du joueur contient « dodo » ou « dori » (majuscules comprises).
- Envoyé au PC si l'équipe est pleine.

### Timmy

- Il capture et joue une Floette à la place de Tarsal (tutoriel de capture, dialogues, Match Call et équipes).

### Récompenses des arènes et autres

| Badge | Champion | Récompense ajoutée |
|---|---|---|
| 1 | Roxanne | Multi Exp, activé d'office |
| 2 | Bastien | Bracelet Z et cristal Z Combat |
| 3 | Voltère | Méga-Anneau et méga-gemme(s) du starter |
| 4 | Adriane | Poignet Dynamax |
| 5 | Norman | Orbe Téracristal |

Méga-gemmes données par Voltère :

| Starter | Gemme(s) |
|---|---|
| Chétiflor | Empiflorite |
| Salamèche | Dracaufite X et Y |
| Kaiminus | Aligatueurite |
| Germignon | Méganiumite |
| Feunnec | Goupelinite |
| Gobou | Laggronite |

- M. Rochard donne le cristal Z du type du starter après la livraison de la lettre, à la place du Multi Exp.
- Au Bois Clémenti, le chercheur Devon donne un autre objet (voir [Points à vérifier](#9-points-à-vérifier)).

## 2. Mécaniques de combat

### Combats en double

- Les dresseurs du début (routes 102 et 104, Bois Clémenti) se battent en double.
- Les champions, la Ligue et Timmy se battent en duo.
- Un dresseur en double peut être affronté même avec un seul Pokémon : la vérification des deux Pokémon valides a été retirée.

### IA des dresseurs

- Le niveau d'IA dépend de l'importance du dresseur.
- L'IA sait utiliser Exifeu et Esprit Dragon, en simple comme en duo.

### Après le 8e badge

- Chaque dresseur a au moins un Pokémon avec un cristal Z, choisi d'après son attaque la plus puissante.
- Sur la Route Victoire, un deuxième Pokémon reçoit en plus une méga-gemme ou le Téracristal.

### Dynamax et Téracristal

- L'Orbe Téracristal se recharge dans les Centres Pokémon.
- Le bouton START permet de passer de Dynamax à Téracristal pendant le choix de l'attaque.
- Sanscorps a une forme Gigamax avec l'attaque Terror G-Max.

## 3. Talents

### Nouveaux talents

| Talent | Effet |
|---|---|
| Nectar Toxique | Au contact : 10 % de chances d'empoisonner, 5 % d'empoisonner gravement. Les attaques Poison offensives sont super efficaces contre l'Acier |
| Magma Vivant | Attaques Feu x1,5. Perd 1/10 des PV max après avoir infligé des dégâts (1/5 au soleil). Glace x2 et Eau x0,5 contre lui. Vitesse divisée par 2 sous la neige. Peut brûler au contact (10 %) |
| Hypnotiseur | À l'entrée : rien (50 %), endort l'adversaire d'en face (40 %) ou son propre camp (10 %) |
| Hydrotension, Trankiherb, Roussit | Attaques Eau, Plante ou Feu x1,1. Contre une Méga ou un Dynamax, « pas très efficace » devient neutre |
| Duo | Attaque deux fois |
| Trio | Attaque trois fois, chaque coup faisant un tiers des dégâts |
| Spectre | Attaques Spectre x1,5 |
| Nature ténèbres | Attaques Ténèbres x1,5 |
| Absorb' Âme | Les attaques Spectre reçues soignent |
| Instable | Touché au contact, le Pokémon lance Explosion gratuitement |
| Il te fixe | Traverse les abris, les clones et les murs |
| Vide | Les attaques offensives échouent contre lui tant qu'il n'a pas agi dans le tour |
| Mystique | Les attaques physiques deviennent spéciales, avec une puissance x1,25 |
| Esprit du Désert | Lévitation, lève une tempête de sable à l'entrée et n'en subit pas les dégâts |
| Ennemis Jurés | Talent de Mangriffe et de Séviper, en deux versions (chacune cible l'autre espèce). Dégâts x1,5 contre l'espèce rivale. Après un K.O., augmente de 1 cran la stat offensive la plus haute (2 crans si la victime est l'espèce rivale, cumulable en double). Ne peut être ni copié, ni échangé, ni tracé |
| Yeux Dorés | Attaque avec la plus faible des deux stats offensives, multipliée par 1,2. Ignore aussi les hausses de Déf/Déf. Spé de la cible et les murs (Protection, Mur Lumière, Voile Aurore) |
| Grâce Apaisante | À l'entrée, remet à zéro les stats de tous les Pokémon sur le terrain, alliés compris. Talent caché de Milobellus |
| Passeur d'Âmes | Récupère 25 % des PV max à chaque K.O. sur le terrain (allié, ennemi ou causé par lui). Deuxième talent de Noctunoir |
| Rancune Tenace | Dégâts x1,5 contre le dernier Pokémon qui a blessé le porteur avec une attaque (ni poison, ni météo, ni pièges). Souvenir effacé si la cible tombe K.O. ou si un autre Pokémon blesse le porteur. Talent de Branette |
| Pas Titubant | 30 % de chances d'esquiver une attaque, jamais deux fois de suite. Remplace Tempo Perso chez Spinda |
| Souvenir d'une Mère | Une fois par combat, survit à une attaque fatale avec 1 PV et gagne +1 Attaque (pas contre les dégâts indirects ; un multi-coups peut l'achever). Talent caché d'Osselait et d'Ossatueur. Nom affiché « Souvenir Mère » (limite de 16 caractères) |
| Auréole | Ignore la première attaque offensive reçue (tout type), une fois par combat ; le premier coup d'un multi-coups l'use. Immunité à tous les dégâts indirects (comme Garde Magik). Talent caché de Munja, qui garde Garde Mystik en talent normal |
| Carillon | Effet de Lévitation et attaques sonores x1,3. Talent de Méga-Éoko |
| Gardiens du Sceau | +1 Défense et Déf. Spé. à l'entrée si un Regi est dans l'équipe. Seul talent des formes Gardien de Relicanth et Wailord, dont les petits sont des Relicanth et Wailmer de forme de base. Nom affiché « Gardiens Sceau » (limite de 16 caractères) |
| Jambes Cassées | À l'entrée, en simple : Vitesse -2. En double (allié en vie) : Vitesse -1 et +1 Défense pour l'allié. Talent normal de Meloetta Gloire Passée |
| Voix Cassée | Les attaques sonores deviennent de type Combat, sans bonus de puissance. Talent caché de Meloetta Gloire Passée |
| Prototype | Aucun type tant que ses types sont ceux de l'espèce : ni STAB, ni faiblesse, ni immunité de type. Détrempage et les changements de type le remplacent ; la Téracristallisation aussi. Talent caché de Type:0 |
| Système Alpha+ | Comme Système Alpha (type selon la ROM), avec -25 % de dégâts reçus des Ultra-Chimères. Talent caché de Silvallié ; un Type:0 Prototype évolue en Silvallié Système Alpha+ |
| Alphabet Ancien | Puissance Cachée à 120, toujours avec le STAB, du type le plus efficace contre la cible (types seuls ; égalité : Psy). Talent caché de Zarbi, qui garde Lévitation en normal |
| Présage | À l'entrée, révèle l'attaque adverse la plus dangereuse (même choix que Prédiction) ; la première fois qu'elle touche, elle est subie à moitié. Perdu si Absol méga-évolue avant. Deuxième talent d'Absol (remplace Chanceux) |
| Artiste | Seul talent de Queulorior Artiste. À chaque entrée, tire un talent : Tableau Neutre 50 %, Tableau Raté 30 %, Tableau Parfait 10 %, Défaitiste 5 %, Calque 5 %. Ni copiable, ni échangeable |
| Tableau Neutre | Via Artiste. +1 Déf **ou** Déf. Spé. au hasard (les deux en double). « Queulorior peint un joli tableau. » |
| Tableau Raté | Via Artiste. Atq. et Atq. Spé. -1, Vitesse +1. « Oups… Queulorior a renversé sa peinture ! » |
| Tableau Parfait | Via Artiste. Vitesse, Défense et Déf. Spé. +1. « Un chef-d'œuvre ! » |

Meloetta Gloire Passée existe en deux apparences, deux espèces liées : Danseuse (Jambes Cassées, talent normal) et Chanteuse (Voix Cassée, talent caché). Le Patch Talent change le talent et l'apparence. La Partition Oubliée (objet clé, réutilisable) alterne entre Forme Chant et Gloire Passée (l'apparence suit le slot de talent) ; sans effet sur une Meloetta Obscure.

Les talents Début simple et Teratype sont décrits dans [la section 8](#8-autres-modifications).

## 4. Attaques

| Attaque | Type | Cat. | Puiss. | Préc. | PP | Effet |
|---|---|---|---|---|---|---|
| Hydrolécule | Eau | Spé. | 90 / 60 / 5 | 100 | 15 | 90 si le lanceur est Eau avec un second type (qui s'ajoute à l'attaque), 60 s'il est seulement Eau, 5 sinon |
| Déferlante | Eau | Phys. | 60 | 100 | 15 | Pose les Pièges de Roc |
| Attrap' | Plante | Phys. | 35 | 85 | 15 | Piège 4 à 5 tours |
| Peuralanuit | Ténèbres | Spé. | 100 | 75 | 5 | Piège 4 à 5 tours. Physique si le lanceur peut encore évoluer. Aussi apprise par Darkrai |
| Atk Danl'do | Ténèbres | Spé. | 60 | 100 | 15 | Vitesse +1 pour un lanceur Ténèbres ou à Nature ténèbres |
| Flam. Spectrales | Feu | Spé. | 30 x3 | 99 | 10 | Coup Feu, coup Spectre, puis coup Feu et Spectre |
| Runes | Spectre | Statut | - | - | 10 | Abri : absorbe Spectre et Psy (soin de 1/4), 10 % de brûler l'attaquant. Les attaques Ténèbres passent à 30 % et brisent la protection |
| Haute pression | Eau | Spé. | 50 / 80 | 100 | 15 | 80 à partir du niv. 50. Super efficace contre l'Acier |
| Exifeu | Feu | Statut | - | - | 10 | Donne Torche. Si le lanceur l'a déjà, Défense +1 |
| Coloplante | Plante | Phys. | 40 / 100 | 100 | 15 | 100 à partir du niv. 50 |
| Magmacho | Roche | Phys. | 80 | 100 | 10 | 30 % de brûler. Aussi apprise par Heatran et Limagma |
| Solherbe | Plante | Phys. | 80 | 100 | 10 | Fait venir le soleil sur un Champ Herbu. Aussi apprise par Méganium |
| Pupille | Spectre | Spé. | 111 | 99 | 2 | Priorité +1. Touche les Normal, mais la précision du lanceur baisse alors. Les PP Plus ajoutent 1 PP chacun |
| Pluie rouge | Eau | Spé. | 80 | 100 | 10 | Fait tomber la pluie |
| Esprit Dragon | Dragon | Statut | - | - | 20 | Atq. Spé. et Vitesse +1. La première fois depuis l'entrée, le lanceur devient aussi Dragon pur avec Mystique, jusqu'à sa sortie |
| Screameur | Spectre | Spé. | 200 | - | 1 | Capacité Z de Sanscorps. Maudit la cible sans coûter de PV |
| Terror G-Max | Normal | - | - | - | - | Attaque G-Max de Sanscorps, super efficace contre les Spectre |
| Sceau Ancien | Roche | Statut | - | - | 5 | Défense et Déf. Spé. +1 pour le lanceur et son allié. Une seule fois par combat et par équipe (si un Pokémon l'a utilisée, aucun autre ne peut). Apprise au niveau 1 par les formes Gardien de Relicanth et Wailord |
| Anti-Chimère | Normal | Phys. | 80 | 100 | 10 | Contre une Ultra-Chimère : puissance doublée (160), ignore résistances et immunités de type. Apprise par Silvallié à l'évolution |

**Queulorior Artiste** : forme à part (n° 1607, mêmes stats et attaques que Queulorior), seul porteur d'Artiste. Ses petits sont des Queulorior normaux (comme les formes Gardien). Pas encore distribué : le don du musée (Ruban Artiste, quatre Gribouille) reste à faire. Sprites : ceux de Queulorior pour l'instant.

**Movepool des formes Gardien** : base inchangée, plus Sceau Ancien (niv. 1). Relicanth : Garde Large et Vif Roc (1), Par Ici (50), Soin (55), Bouclier Royal (60). Wailord : Fontaine de Vie et Aria de l'Écume (1), Vibra Soin (50), Requiem (55), Onde Originelle (60).

## 5. Objets

| Objet | Rôle |
|---|---|
| Sanscorpsite | Méga-gemme de Sanscorps |
| Sanscorpsozélite | Cristal Z : toute attaque Spectre offensive de Sanscorps devient Screameur |
| Multi Exp | Objet rare activable et désactivable (fonctionnement des générations récentes) |
| Pierre Dimensionnelle | Fait évoluer les Pokémon qui évoluaient par échange, à partir d'un niveau (voir ci-dessous). Nom affiché « Pierre Dimension » (limite de 20 caractères). Prix provisoire : 5000 ; icône provisoire (celle du Fil de Liaison) |
| Baromètre | Objet unique de Morphéo (voir ci-dessous). Icône provisoire. Pas encore distribué en jeu (Centre Météo, plus tard) |
| Toupie | Objet tenu de Spinda (voir ci-dessous). Icône provisoire |

### Pierre Dimensionnelle

Elle remplace l'échange. Comme une pierre d'évolution, elle s'utilise depuis le menu de l'équipe. Elle est gérée par les données d'évolution : `{EVO_ITEM, ITEM_PIERRE_DIMENSIONNELLE, cible, CONDITIONS({IF_MIN_LEVEL, N})}`. La nouvelle condition `IF_MIN_LEVEL` vérifie le niveau (et s'affiche dans le Pokédex).

| Cas | Niveau requis |
|---|---|
| Pokémon de base (un bébé compte comme base) | 30 |
| Pokémon déjà évolué une fois | 45 |

**Liste complète** : tout ce que le moteur faisait évoluer par échange, avec ou sans objet tenu. Sepiatop (niv. 30) et Dofin (niv. 38) évoluent déjà par niveau dans le moteur, sans condition impossible : ils n'ont pas besoin de la pierre.

| Niveau | Pokémon → évolution |
|---|---|
| 30 (base) | Onix → Steelix ; Insécateur → Cizayox ; Porygon → Porygon2 ; Ramoloss → Roigada ; Brocélôme → Desséliande ; les quatre Pitrouille → les quatre Banshitrouye ; Carabing → Lançargot ; Escargaume → Limaspeed ; Fluvetin → Cocotine ; Sucroquin → Cupcanaille |
| 45 (déjà évolué une fois) | Têtarte → Tarpaud ; Hypocéan → Hyporoi ; Rhinoféros → Rhinastoc ; Élektek → Élekable ; Magmar → Maganon ; Porygon2 → Porygon-Z ; Téraclope → Noctunoir ; Kadabra → Alakazam ; Machopeur → Mackogneur ; Gravalanch (et d'Alola) → Grolem (et d'Alola) ; Spectrum → Ectoplasma ; Géolithe → Gigalithe ; Ouvrifier → Bétochef |

- La pierre seule suffit, même quand l'évolution d'origine demandait un objet tenu.
- **Coquiperl** : niveau 30, et il doit **tenir son objet d'origine**. Dent Océan → Serpang, Écaille Océan → Rosabyss. L'objet tenu est consommé avec la pierre. Sans l'un des deux (ou sous le niveau 30), la pierre n'a aucun effet et n'est pas consommée.
- Le Fil de Liaison, les anciens objets d'évolution (Peau Métal, Écaille Draco, Électiriseur, Magmariseur, Tissu Fauche, Protecteur, Améliorator, CD Douteux, Sachet Senteur, Chantibonbon, Roche Royale) et la Bel'Écaille ne font plus évoluer personne. Barpau évolue donc seulement par beauté (170).
- Il ne reste aucune évolution par échange dans les données.
- **Exceptions** : Meltan (le Voyageur le fera évoluer) n'a aucune évolution par pierre. Mordudor (les deux formes) évolue seulement avec 999 pièces de Mordudor dans le sac (déjà le cas dans les données, vérifié par un test ; le sac accepte bien 999 exemplaires).

### Obscur Ball et Rotomeca Ball

- **Obscur Ball** (la « Shadow Ball » du document de conception ; à ne pas confondre avec l'attaque Ball'Ombre) : capture x4 sur un Pokémon Obscur, x0,1 sur un autre. Elle marche avec le Snatcheur contre le Pokémon Obscur d'un Dresseur (refusée sur un Pokémon normal de Dresseur). Reste à faire : les dons du professeur (5, puis une par badge) et la vente après la Ligue.
- **Rotomeca Ball** : capture garantie. Elle marche avec le Snatcheur, comme la Master Ball. Reste à faire : les dons du Voyageur et la Ball de Là-Bas.

### Baromètre (Morphéo)

- Transformé (formes Soleil, Pluie, Neige) : Atq. Spé. (attaques spéciales) et Vitesse x1,5.
- La météo posée par le porteur dure 8 tours, quelle que soit sa forme.
- Objet normal pour le joueur (donner, reprendre, jeter dans les menus et le PC). « Impossible à retirer » ne vaut que contre les capacités adverses : Sabotage, Larcin, Tour de Magie, Passe-Passe… ne peuvent pas le prendre ni l'échanger à un Morphéo. Sur un autre Pokémon, il n'a aucun effet et se retire normalement.

### Toupie (Spinda)

- À **chaque entrée** en combat, Attaque, Défense, Atq. Spé., Déf. Spé. et Vitesse x1,5, **sauf une**, tirée au hasard. Le message d'entrée donne la stat exclue : « La Toupie de Spinda tourne! Tout monte, sauf : … ! ».
- Sans effet sur un autre Pokémon que Spinda.
- 5 % des Spinda sauvages la portent (objet rare de l'espèce, donc aussi hors Route 113 si on en trouve ailleurs).
- Les boosts s'appliquent aux calculs de dégâts et de vitesse (pas à Force Partage, Tricherie…).

### Anciens objets d'évolution

Ils ne servent plus à évoluer. Tenus, ils donnent **x1,2** à un type pour n'importe quel porteur, et **x1,3** au Pokémon qu'ils faisaient évoluer (même effet que les objets de type classiques, la puissance de la capacité est multipliée).

| Objet | Type | x1,3 pour |
|---|---|---|
| Peau Métal | Acier | Steelix, Cizayox |
| Écaille Draco | Dragon | Hyporoi |
| Électriseur | Électrik | Élekable |
| Magmariseur | Feu | Maganon |
| Tissu Fauche | Spectre | Noctunoir |
| Protecteur | Roche | Rhinastoc |
| Améliorator | Normal | Porygon2 |
| CD Douteux | Normal | Porygon-Z |
| Sachet Senteur | Fée | Cocotine |
| Chantibonbon | Fée | Cupcanaille |
| Bel'Écaille | Eau | Milobellus |

- **Roche Royale** garde son effet (peut apeurer).
- **Dent Océan** et **Écaille Océan** gardent leur effet sur Coquiperl, plus **x1,3 sur l'Eau** pour Serpang (Dent) et Rosabyss (Écaille). Pas de bonus pour les autres Pokémon.
- Les descriptions des objets sont mises à jour. Les objets ne sont plus utilisables pour évoluer (ils ne l'étaient déjà pas depuis le sac, `I_USE_EVO_HELD_ITEMS_FROM_BAG` est à FALSE).

## 6. Équilibrage de Pokémon existants

| Pokémon | Changement |
|---|---|
| Méga-Empiflor | Stats : Att 97, Déf 95, AtqS 160, DéfS 85, Vit 71. Talent Nectar Toxique |
| Heatran | Talent Magma Vivant |
| Méga-Sépiatroce | Stats : Att 60, Déf 101, AtqS 121, DéfS 101, Vit 113. Talent Hypnotiseur |
| Hypnomade | Talent caché Hypnotiseur |
| Méga-Draïeul | Talent Crachin |
| Mangriffe | Att 115 → 125, Vit 90 → 110, AtqS 60 → 40. Talent Ennemis Jurés |
| Séviper | Att 100 → 110, Déf 60 → 63, Vit 65 → 70, AtqS 100 → 110, DéfS 60 → 63. Talent Ennemis Jurés |
| Séléroc | Vit 70 → 80, AtqS 95 → 115 |
| Solaroc | Att 95 → 115, Vit 70 → 80 |
| Kecleon | Att 90 → 95, Vit 40 → 35 |
| Morphéo (forme Soleil) | Att 70 → 60, Déf 70 → 65, AtqS 70 → 75, DéfS 70 → 75, Vit 70 → 75 |
| Morphéo (forme Pluie) | Att 70 → 60, Déf 70 → 75, AtqS 70 → 75, DéfS 70 → 65, Vit 70 → 75 |
| Morphéo (forme Neige) | Att 70 → 50, Déf 70 → 75, AtqS 70 → 70, DéfS 70 → 75, Vit 70 → 75 |

Les nouveaux Pokémon sont détaillés dans [l'annexe B](#annexe-b--fakedex). Souriverte et Sourifier ont une apparence tirée au hasard.

## 7. Confort et technique

- Vitesse du texte rapide par défaut, et deux fois plus rapide qu'avant.
- Animations de combat jouées à vitesse x2, pauses de combat réduites de moitié.
- Glissade d'introduction des combats supprimée.
- L'éclosion conserve le talent de l'œuf.
- Un Pokémon capturé chez un Dresseur ne devient plus un mauvais œuf : son ID de Dresseur sert de clé de chiffrement, donc le changer impose de rechiffrer le Pokémon (test dans `test/pokemon.c`).
- Sprites sans transparence partielle pour Sourifier, Garmissile et Poirme.
- Taux de capture et bonheur de Garmissile et Poirme corrigés.
- Tests ajoutés pour les nouveaux talents, attaques et mécaniques (dossier `test/`).

## 8. Autres modifications

### Terapagos

- Forme normale : talent **Début simple**, avec Tera Shift en talent caché. Avec Début simple, il passe en forme Téracristal après avoir lancé Pluie Térast.
- Forme Stellaire : **Téraformation 0** retire la météo et le terrain, puis devient **Teratype**, y compris après un retour au combat.
- **Teratype** inverse la table des types tant que son porteur est sur le terrain.
- Nouveau message : « La table des types est inversée! ».
- Tests adaptés (`faint.c`, `terastal.c`) et nouveau fichier `test/battle/ability/teratype.c`.

### Dresseurs

| Dresseur | Équipe actuelle | Avant |
|---|---|---|
| Jean-Marie | Miaouss niv. 8, Miaouss d'Alola niv. 10, Miaouss de Galar niv. 7, Mordudor (marcheur) niv. 9 | Miaouss, Capumain |
| Gina & Mia | Mordudor (coffre) niv. 7, Guérilande niv. 7 | Nidoran♀, Nidoran♂ |
| Aude | Flamajou, Flotajou, Feuillajou niv. 10 | Ceribou, Granivol |

### Bois Clémenti

- Nouvelles rencontres (voir [l'annexe A](#annexe-a--rencontres-sauvages)).
- Le chercheur Devon donne `ITEM_BEAST_BALL` au lieu d'une Super Ball.

## 9. Points à vérifier

Ces points viennent de la lecture du code. Rien n'a été compilé ni testé pour ce document.

- **Ultra Ball** : le dialogue dit « ULTRA BALL », mais `ITEM_BEAST_BALL` est l'Ultra-Ball des Ultra-Chimères. La classique est `ITEM_ULTRA_BALL`.
- **Neige au premier combat** : le code la déclenche si le premier Pokémon est Heatran, qui n'est plus un starter. Elle ne devrait donc jamais se produire.
- **Dynamax** : `FLAG_DYNAMAX_BATTLE` est activé dès la nouvelle partie, alors que le script d'Adriane l'active aussi.
- **Descriptions de talents** : Hydrotension, Trankiherb et Roussit annoncent « renforce », le bonus réel est de x1,1.

## 10. Historique des commits

| Commit | Date | Sujet |
|---|---|---|
| `7d92821bd0` | 22/12/2026 | Add new abilities and modify Pokémon stats for balance adjustments |
| `720aa89279` | 22/12/2026 | Add Hypnotizer ability and related battle scripts |
| `6c916b91d4` | 22/12/2026 | Rétablit les permissions d'exécution perdues lors du commit précédent |
| `20e2152c04` | 22/12/2026 | Ajout de la famille Geneau et de nouveaux talents |
| `a7183ce4c5` | 22/12/2026 | Ajout de la famille Acéteau et de nouveaux talents |
| `6bd583bfff` | 22/12/2026 | Ajout de la famille Fectre et de nouveaux talents |
| `58a446aa0e` | 22/12/2026 | Les starters deviennent Acéteau, Fectre et Geneau |
| `123956dc80` | 22/12/2026 | Accélère le texte et les animations de combat |
| `afebed7c38` | 22/12/2026 | Nouvelles rencontres sur les routes 101, 102 et 104 |
| `ed147b46f1` | 22/12/2026 | Nouveau début d'aventure et IA des dresseurs |
| `a4ff9d0357` | 22/12/2026 | Les dresseurs du début se battent en double, même contre un seul Pokémon |
| `65488dcf47` | 22/12/2026 | Ajout de Garmissile et Poirme, nouveau talent Instable |
| `9f0ee26ab0` | 22/12/2026 | Ajout de Souriverte et Escarchaud, nouvelle attaque Magmacho |
| `ac442d98f6` | 22/12/2026 | Ajout de Sourifier, Solherbe et des deux facteurs |
| `f3ba30899a` | 23/12/2026 | Ajout de Sanscorps, mécaniques de combat par badge et équipes des champions |
| `ed9593998c` | 23/12/2026 | Ajout du Kraknoix du grand-père, d'Esprit Dragon et du talent Mystique |
| `09ded588f2` | 23/12/2026 | Multi Exp après le premier badge, cristal Z de M. Rochard et correction du Kraknoix |
| `bbf7a837c8` | 28/12/2026 | Lignée dorée de Kraknoix, nouveaux talents et refonte d'Esprit Dragon |
| `426e90b75c` | 28/12/2026 | Ajout des Pokémon Obscurs de XD et de leur détection par les yeux dorés |
| `718c4add91` | 29/12/2026 | Modification des stats de base de certains Pokémon |
| `7331f52af5` | 29/12/2026 | Ajout du talent Ennemis Jurés |
| `d1015022b7` | 29/12/2026 | Ajout de la pleine lune |
| `b7948a188c` | 29/12/2026 | Ajout de nouveaux talents (Astre Solaire, Astre Lunaire, Éclipse) |
| `b3f2705f52` | 29/12/2026 | Les Pokémon capturés chez un Dresseur ne deviennent plus des mauvais œufs |
| `87bcb9f7be` | 29/12/2026 | Modification des stats de Morphéo |
| `41171afe12` | 30/12/2026 | Ajout des talents Cœur Tendre et Admiration |
| `ee7ec64790` | 30/12/2026 | Correction des tests IA (Pleine Lune, temps de réflexion) |
| `e88feb862c` | 30/12/2026 | Correction des tests Pleine Lune (jet de dégâts fixé, débordement Q_4_12) |
| `cc2dbe94f3` | 30/12/2026 | Amélioration du talent Yeux Dorés |

## Annexe A : rencontres sauvages

Tables modifiées par rapport à la base. Les niveaux sont indiqués entre parenthèses.

- **Route 101, herbes** : Tissenboule (2), Manglouton (2-3), Chenipotte (3), Granivol (3), Spewpa (3), Medhyèna (3), Zigzaton (2-3), Zigzaton de Galar (2-3)
- **Route 102, herbes** : Medhyèna (3), Chenipotte (3-4), Poichigeon (4), Tournicoton (3), Nénupiot (4), Fouinette (3), Zigzaton de Galar (3), Korillon (4), Tarsal (4), Zigzaton (4), Grainipiot (3)
- **Route 102, surf** : Marill (20-35), Mustébouée (5-20), Poissirène (20-30)
- **Route 102, pêche** : Bargantua (5-45), Embrochet (10-30), Écrapince (20-40)
- **Route 103, herbes** : Snubbull (2-3), Medhyèna (4), Sancoki (2-4), Zigzaton (3-4)
- **Route 104, herbes** : Goélise (4), Minisange (4), Lixy (4), Marill (5), Mustébouée (5), Pâtachiot (4), Rozbouton (5), Bombydou (5), Zapétrel (4), Machoc (5), Évoli (5), Riolu (5)
- **Route 104, surf** : Goélise (10-30), Viskuse (15-25), Bekipan (15-25), Lovdisc (25-30), Lokhlass (25-30)
- **Route 104, pêche** : Magicarpe (5-30), Écayon (5-10), Wishiwashi (10-30), Krabby (10-30), Stari (25-30), Carvanha (30-35), Hypotrempe (20-25), Barpau (35-40), Minidraco (40-45)
- **Bois Clémenti, herbes** : Larveyette (5), Chenipan (5), Aspicot (5-6), Rozbouton (5-6), Hoothoot (5-6), Pichu (5-6), Cheniti (6)

## Annexe B : Fakedex

### Geneau (n° 1573)

- **Types :** Eau
- **Talents :** Hydrotension ; caché : Corps Sain
- **Stats :** PV 50, Att 50, Déf 55, AtqS 60, DéfS 60, Vit 40 (total 315)
- **Évolution :** Frône au niveau 16
- **Capture / EXP :** 45 / 60 ; croissance : MEDIUM_SLOW
- **Sexe / taille / poids :** PERCENT_FEMALE(25) ; 0.4 m ; 0.1 kg
- **Par niveau :** 1 Groz'Yeux, 1 Écume, 7 Pistolet à O, 10 Bulles d'O, 15 Croissance, 27 Repos, 27 Ball'Météo, 32 Extrasenseur, 48 Vibraqua, 49 Hydrocanon, 56 Eau Revoir, 59 Demi-Tour, 76 Anneau Hydro, 85 Copie-Type, 100 Aria de l'Écume
- **CT :** Vibraqua, Plénitude, Grêle, Puiss. Cachée, Provoc, Laser Glace, Ultralaser, Mur Lumière, Abri, Danse Pluie, Rune Protect, Tonnerre, Fatal-Foudre, Reflet, Repos, Échange, Surf, Saumure, Flash, Séduction, Distorsion

### Frône (n° 1574)

- **Types :** Eau / Glace
- **Talents :** Hydrotension ; caché : Peau Gelée
- **Stats :** PV 65, Att 52, Déf 75, AtqS 75, DéfS 80, Vit 45 (total 392)
- **Évolution :** Genôche au niveau 36
- **Capture / EXP :** 45 / 142 ; croissance : MEDIUM_SLOW
- **Sexe / taille / poids :** PERCENT_FEMALE(25) ; 0.2 m ; 0.6 kg
- **Par niveau :** Évo. Hydrolécule, 1 Groz'Yeux, 1 Écume, 7 Pistolet à O, 20 Bulles d'O, 25 Laser Glace, 25 Croissance, 25 Repos, 25 Ball'Météo, 27 Extrasenseur, 30 Lyophilisation, 34 Vibraqua, 40 Demi-Tour, 45 Anneau Hydro, 50 Tempête Verte, 65 Piège de Roc, 76 Hydrocanon, 99 Blizzard
- **CT :** Vibraqua, Plénitude, Toxik, Grêle, Puiss. Cachée, Provoc, Laser Glace, Blizzard, Ultralaser, Mur Lumière, Abri, Danse Pluie, Rune Protect, Lance-Soleil, Tonnerre, Fatal-Foudre, Retour, Reflet, Protection, Repos, Échange, Surf, Saumure, Flash, Séduction, Luminocanon, Distorsion

### Genôche (n° 1575)

- **Types :** Eau / Roche
- **Talents :** Hydrotension ; caché : Fermeté
- **Stats :** PV 75, Att 105, Déf 110, AtqS 60, DéfS 95, Vit 20 (total 465)
- **Évolution :** aucune
- **Capture / EXP :** 45 / 233 ; croissance : MEDIUM_SLOW
- **Sexe / taille / poids :** PERCENT_FEMALE(25) ; 2.4 m ; 89.8 kg
- **Par niveau :** Évo. Déferlante, 1 Groz'Yeux, 1 Sacrifice, 1 Jet-Pierres, 36 Séisme, 48 Pince-Masse, 56 Explosion, 65 Vitesse Extrême, 85 Mégafouet, 99 Colère
- **CT :** Mitra-Poing, Draco-Griffe, Vibraqua, Grêle, Puiss. Cachée, Laser Glace, Blizzard, Ultralaser, Abri, Danse Pluie, Rune Protect, Frustration, Séisme, Retour, Tunnel, Casse-Brique, Reflet, Protection, Repos, Larcin, Échange, Coupe, Surf, Force, Éclate-Roc, Cascade, Plongée, Saumure, Vampi-Poing, Giga Impact, Poliroche, Flash, Gyroballe, Danse Lames, Piège de Roc, Séduction

### Acéteau (n° 1576)

- **Types :** Plante
- **Talents :** Trankiherb ; caché : Absorbe-Eau
- **Stats :** PV 65, Att 45, Déf 45, AtqS 55, DéfS 75, Vit 30 (total 315)
- **Évolution :** Hentacule au niveau 16
- **Capture / EXP :** 45 / 60 ; croissance : MEDIUM_SLOW
- **Sexe / taille / poids :** PERCENT_FEMALE(25) ; 0.1 m ; 0.1 kg
- **Par niveau :** 1 Mimi-Queue, 1 Vole-Vie, 13 Croissance, 20 Poudre Toxik, 20 Para-Spore, 20 Poudre Dodo, 27 Sécrétion, 27 Draco-Rage, 33 Grincement, 38 Soin, 45 Constriction, 56 Méga-Sangsue, 65 Vampigraine, 75 Danse Fleurs, 89 Ocroupi, 99 Éco-Sphère
- **CT :** Toxik, Balle Graine, Zénith, Provoc, Abri, Danse Pluie, Giga-Sangsue, Frustration, Lance-Soleil, Retour, Reflet, Protection, Aéropique, Tourmente, Force Cachée, Repos, Attraction, Échange, Saisie, Coupe, Flash, Éco-Sphère, Saumure, Ténacité, Feu Follet, Vent Argenté, Cage Éclair, Boost, Séduction, Blabla Dodo, Nœud Herbe

### Hentacule (n° 1577)

- **Types :** Plante / Ténèbres
- **Talents :** Trankiherb ; caché : Duo
- **Stats :** PV 65, Att 60, Déf 60, AtqS 70, DéfS 65, Vit 50 (total 370)
- **Évolution :** Sipherbe au niveau 36
- **Capture / EXP :** 45 / 142 ; croissance : MEDIUM_SLOW
- **Sexe / taille / poids :** PERCENT_FEMALE(25) ; 1.8 m ; 3.4 kg
- **Par niveau :** Évo. Attrap', 1 Mimi-Queue, 1 Vole-Vie, 16 Méga-Sangsue, 20 Vampigraine, 24 Vole-Force, 25 Croissance, 27 Poudre Toxik, 27 Para-Spore, 27 Poudre Dodo, 30 Sécrétion, 30 Draco-Rage, 33 Grincement, 38 Soin, 40 Constriction, 50 Ocroupi, 60 Éco-Sphère, 73 Bombe Acide, 75 Danse Fleurs, 76 Phytomixeur, 85 Enroulement, 99 Aurasphère, 100 Peuralanuit
- **CT :** Toxik, Balle Graine, Zénith, Provoc, Abri, Danse Pluie, Giga-Sangsue, Frustration, Lance-Soleil, Queue de Fer, Retour, Reflet, Protection, Aéropique, Tourmente, Force Cachée, Repos, Attraction, Échange, Saisie, Coupe, Flash, Éco-Sphère, Saumure, Ténacité, Feu Follet, Vent Argenté, Cage Éclair, Boost, Séduction, Blabla Dodo, Nœud Herbe, Demi-Tour

### Sipherbe (n° 1578)

- **Types :** Plante
- **Talents :** Trankiherb ; caché : Nature ténèbres
- **Stats :** PV 80, Att 75, Déf 70, AtqS 110, DéfS 65, Vit 75 (total 475)
- **Évolution :** aucune
- **Capture / EXP :** 45 / 236 ; croissance : MEDIUM_SLOW
- **Sexe / taille / poids :** PERCENT_FEMALE(25) ; 40.0 m ; 4.4 kg
- **Par niveau :** Évo. Atk Danl'do, 1 Mimi-Queue, 1 Méga-Sangsue, 1 Vampigraine, 10 Croissance, 15 Poudre Toxik, 15 Para-Spore, 15 Poudre Dodo, 20 Sécrétion, 20 Draco-Rage, 24 Vole-Force, 25 Grincement, 36 Soin, 40 Constriction, 42 Ocroupi, 50 Aurasphère, 57 Éco-Sphère, 61 Bombe Acide, 67 Phytomixeur, 75 Enroulement, 80 Danse Fleurs, 87 Danse Draco, 93 Lumi-Queue, 99 Paresse
- **CT :** Vibraqua, Toxik, Balle Graine, Zénith, Provoc, Abri, Danse Pluie, Giga-Sangsue, Rune Protect, Frustration, Lance-Soleil, Queue de Fer, Tonnerre, Fatal-Foudre, Retour, Reflet, Protection, Bombe Beurk, Aéropique, Tourmente, Force Cachée, Repos, Échange, Saisie, Coupe, Flash, Éco-Sphère, Saumure, Ténacité, Draco-Choc, Feu Follet, Vent Argenté, Cage Éclair, Boost, Séduction, Blabla Dodo, Nœud Herbe, Demi-Tour, Luminocanon

### Fectre (n° 1579)

- **Types :** Feu
- **Talents :** Roussit ; caché : Spectre
- **Stats :** PV 55, Att 5, Déf 80, AtqS 70, DéfS 65, Vit 40 (total 315)
- **Évolution :** Fache au niveau 16
- **Capture / EXP :** 45 / 60 ; croissance : MEDIUM_SLOW
- **Sexe / taille / poids :** PERCENT_FEMALE(25) ; 0.7 m ; 0.1 kg
- **Par niveau :** 1 Groz'Yeux, 1 Flammèche, 10 Entrave, 15 Vole-Vie, 18 Choc Mental, 22 Hypnose, 27 Psyko, 32 Lance-Flammes, 40 Clonage, 47 Rune Protect, 55 Balance, 64 Zénith, 75 Voile Miroir, 87 Onde Vide, 99 Ombre Portée
- **CT :** Plénitude, Puiss. Cachée, Zénith, Provoc, Ultralaser, Mur Lumière, Abri, Frustration, Lance-Soleil, Tonnerre, Psyko, Ball'Ombre, Onde de Choc, Lance-Flammes, Déflagration, Force Cachée, Échange, Saisie, Surchauffe, Flash, Feu Follet, Embargo, Représailles, Séduction, Blabla Dodo, Dévorêve, Vantardise, Clonage, Luminocanon, Distorsion, Rayon Chargé

### Fache (n° 1580)

- **Types :** Feu / Spectre
- **Talents :** Roussit ; caché : Trio
- **Stats :** PV 70, Att 25, Déf 45, AtqS 95, DéfS 35, Vit 70 (total 340)
- **Évolution :** Faudron au niveau 36
- **Capture / EXP :** 45 / 142 ; croissance : MEDIUM_SLOW
- **Sexe / taille / poids :** PERCENT_FEMALE(25) ; 0.9 m ; 0.1 kg
- **Par niveau :** Évo. Flam. Spectrales, 1 Groz'Yeux, 1 Entrave, 1 Flammèche, 12 Vole-Vie, 16 Choc Mental, 22 Feu Ensorcelé, 25 Ball'Ombre, 28 Hypnose, 33 Cortège Funèbre, 37 Clonage, 40 Lance-Flammes, 40 Rune Protect, 50 Balance, 60 Zénith, 70 Voile Miroir, 80 Onde Vide, 90 Ombre Portée, 99 Surchauffe
- **CT :** Plénitude, Puiss. Cachée, Zénith, Provoc, Ultralaser, Mur Lumière, Abri, Frustration, Lance-Soleil, Tonnerre, Fatal-Foudre, Psyko, Ball'Ombre, Reflet, Onde de Choc, Lance-Flammes, Déflagration, Tourmente, Force Cachée, Échange, Saisie, Surchauffe, Flash, Feu Follet, Embargo, Représailles, Séduction, Blabla Dodo, Dévorêve, Vantardise, Clonage, Luminocanon, Distorsion, Rayon Chargé

### Faudron (n° 1581)

- **Types :** Feu / Spectre
- **Talents :** Roussit ; caché : Absorb' Âme
- **Stats :** PV 70, Att 10, Déf 45, AtqS 160, DéfS 90, Vit 90 (total 465)
- **Évolution :** aucune
- **Capture / EXP :** 45 / 236 ; croissance : MEDIUM_SLOW
- **Sexe / taille / poids :** PERCENT_FEMALE(25) ; 1.4 m ; 20.4 kg
- **Par niveau :** Évo. Runes, 1 Groz'Yeux, 1 Entrave, 1 Flammèche, 10 Vole-Vie, 12 Choc Mental, 18 Hypnose, 22 Feu Ensorcelé, 25 Clonage, 33 Rune Protect, 33 Cortège Funèbre, 36 Lance-Flammes, 42 Balance, 51 Zénith, 62 Voile Miroir, 70 Ball'Ombre, 75 Surchauffe, 80 Onde Vide, 90 Ombre Portée, 99 Ball'Brume
- **CT :** Plénitude, Puiss. Cachée, Zénith, Provoc, Ultralaser, Mur Lumière, Abri, Frustration, Lance-Soleil, Tonnerre, Fatal-Foudre, Séisme, Retour, Tunnel, Psyko, Ball'Ombre, Reflet, Onde de Choc, Lance-Flammes, Bombe Beurk, Déflagration, Tourmente, Force Cachée, Échange, Saisie, Surchauffe, Flash, Feu Follet, Embargo, Griffe Ombre, Représailles, Giga Impact, Poliroche, Séduction, Vibrobscur, Blabla Dodo, Dévorêve, Vantardise, Demi-Tour, Clonage, Luminocanon, Distorsion

### Garmissile (bleu) (n° 1582)

- **Types :** Eau
- **Talents :** Sniper ; caché : Crachin
- **Stats :** PV 70, Att 90, Déf 50, AtqS 80, DéfS 50, Vit 90 (total 430)
- **Évolution :** Poirme (classique) au niveau 30
- **Capture / EXP :** 255 / 150 ; croissance : FAST
- **Sexe / taille / poids :** PERCENT_FEMALE(12.5) ; 0.2 m ; 0.4 kg
- **Par niveau :** 1 Bélier, 1 Flammèche, 1 Grincement, 5 Pilonnage, 6 Eau Revoir, 7 Furie, 13 Stockage, 13 Relâche, 13 Avale, 15 Camouflage, 18 Double Volée, 20 Tête de Fer, 24 Tir de Précision, 50 Boutefeu
- **CT :** Vibraqua, Toxik, Puiss. Cachée, Provoc, Laser Glace, Blizzard, Ultralaser, Abri, Danse Pluie, Frustration, Queue de Fer, Onde de Choc, Façade, Force Cachée, Repos, Attraction, Larcin, Coupe, Surf, Force, Éclate-Roc, Cascade, Plongée, Ténacité, Vent Argenté, Explosion, Représailles, Giga Impact, Poliroche, Gyroballe, Piège de Roc, Blabla Dodo, Vantardise, Demi-Tour, Luminocanon

### Garmissile (rouge) (n° 1583)

- **Types :** Eau
- **Talents :** Infiltration ; caché : Turbo
- **Stats :** PV 70, Att 90, Déf 50, AtqS 80, DéfS 50, Vit 90 (total 430)
- **Évolution :** Poirme (mine) au niveau 30
- **Capture / EXP :** 255 / 150 ; croissance : FAST
- **Sexe / taille / poids :** PERCENT_FEMALE(12.5) ; 0.2 m ; 0.4 kg
- **Par niveau :** 1 Bélier, 1 Flammèche, 1 Grincement, 5 Pilonnage, 6 Eau Revoir, 7 Furie, 13 Stockage, 13 Relâche, 13 Avale, 15 Camouflage, 18 Double Volée, 20 Tête de Fer, 24 Tir de Précision, 50 Boutefeu
- **CT :** Vibraqua, Toxik, Puiss. Cachée, Provoc, Laser Glace, Blizzard, Ultralaser, Abri, Danse Pluie, Frustration, Queue de Fer, Onde de Choc, Façade, Force Cachée, Repos, Attraction, Larcin, Coupe, Surf, Force, Éclate-Roc, Cascade, Plongée, Ténacité, Vent Argenté, Explosion, Représailles, Giga Impact, Poliroche, Gyroballe, Piège de Roc, Blabla Dodo, Vantardise, Demi-Tour, Luminocanon

### Poirme (classique) (n° 1584)

- **Types :** Eau / Combat
- **Talents :** Longue Portée ; caché : Crachin
- **Stats :** PV 80, Att 110, Déf 80, AtqS 100, DéfS 80, Vit 100 (total 550)
- **Évolution :** aucune
- **Capture / EXP :** 125 / 200 ; croissance : MEDIUM_SLOW
- **Sexe / taille / poids :** PERCENT_FEMALE(25) ; 1.2 m ; 25.4 kg
- **Par niveau :** Évo. Draco-Flèches, 1 Écras'Face, 1 Mimi-Queue, 5 Pistolet à O, 8 Yoga, 15 Protection, 19 Coud'Krâne, 22 Détection, 30 Corps Perdu, 33 Aqua-Brèche, 40 Triple Flèche, 45 Ébullition, 45 Rayon Lune, 50 Voile Miroir, 69 Baston, 69 Surpuissance, 79 Régénération
- **CT :** Vibraqua, Plénitude, Toxik, Grêle, Gonflette, Puiss. Cachée, Provoc, Laser Glace, Abri, Danse Pluie, Rune Protect, Frustration, Queue de Fer, Séisme, Retour, Casse-Brique, Tomberoche, Aéropique, Façade, Force Cachée, Repos, Larcin, Coupe, Surf, Éclate-Roc, Cascade, Plongée, Saumure, Ténacité, Représailles, Poliroche, Lame de Roc, Danse Lames, Piège de Roc, Éboulement, Vantardise, Demi-Tour

### Poirme (mine) (n° 1585)

- **Types :** Eau / Acier
- **Talents :** Instable ; caché : Magnépiège
- **Stats :** PV 80, Att 80, Déf 110, AtqS 80, DéfS 100, Vit 100 (total 550)
- **Évolution :** aucune
- **Capture / EXP :** 125 / 200 ; croissance : MEDIUM_SLOW
- **Sexe / taille / poids :** PERCENT_FEMALE(25) ; 1.2 m ; 25.4 kg
- **Par niveau :** Évo. Destruction, 1 Écras'Face, 1 Mimi-Queue, 5 Pistolet à O, 8 Yoga, 15 Protection, 19 Coud'Krâne, 22 Détection, 30 Corps Perdu, 33 Big Splash, 45 Ébullition, 45 Rayon Lune, 50 Explosion, 50 Voile Miroir, 55 Métalaser, 69 Baston, 69 Surpuissance, 79 Régénération
- **CT :** Vibraqua, Plénitude, Toxik, Grêle, Gonflette, Puiss. Cachée, Provoc, Laser Glace, Abri, Danse Pluie, Rune Protect, Frustration, Queue de Fer, Séisme, Retour, Casse-Brique, Tomberoche, Aéropique, Façade, Force Cachée, Repos, Larcin, Coupe, Surf, Éclate-Roc, Cascade, Plongée, Saumure, Ténacité, Représailles, Poliroche, Lame de Roc, Danse Lames, Piège de Roc, Éboulement, Vantardise, Demi-Tour

### Souriverte (n° 1586)

- **Types :** Normal / Plante
- **Talents :** Fuite / Ramassage ; caché : Sécheresse
- **Stats :** PV 55, Att 81, Déf 60, AtqS 50, DéfS 70, Vit 97 (total 413)
- **Évolution :** Escarchaud avec la Pierre Feu, Sourifier au niveau 30
- **Capture / EXP :** 255 / 57 ; croissance : FAST
- **Sexe / taille / poids :** PERCENT_FEMALE(50) ; 0.4 m ; 2.3 kg
- **Par niveau :** 1 Écras'Face, 1 Jet de Sable, 3 Mimi-Queue, 5 Morsure, 8 Rugissement, 12 Poudre Toxik, 12 Para-Spore, 12 Poudre Dodo, 18 Tunnel, 24 Vampirisme, 29 Croc de Mort, 35 Larcin, 45 Queue de Fer, 51 Racines, 62 Queue-Poison, 75 Tranche-Nuit, 85 Crocs Éclair, 95 Crocs Givre, 95 Crocs Feu, 99 Tête de Fer
- **CT :** Draco-Griffe, Balle Graine, Puiss. Cachée, Zénith, Provoc, Abri, Danse Pluie, Giga-Sangsue, Rune Protect, Queue de Fer, Retour, Reflet, Protection, Aéropique, Tourmente, Façade, Force Cachée, Repos, Attraction, Larcin, Échange, Saisie, Coupe, Éco-Sphère, Faux-Chage, Ténacité, Représailles, Danse Lames

### Escarchaud (n° 1591)

- **Types :** Eau / Feu
- **Talents :** Échauffement / Cuvette ; caché : Sécheresse
- **Stats :** PV 85, Att 80, Déf 120, AtqS 80, DéfS 120, Vit 20 (total 505)
- **Évolution :** aucune
- **Capture / EXP :** 127 / 116 ; croissance : SLOW
- **Sexe / taille / poids :** PERCENT_FEMALE(25) ; 1.5 m ; 15.3 kg
- **Par niveau :** Évo. Magmacho, Évo. Rempart Brûlant, 1 Écras'Face, 1 Groz'Yeux, 1 Pistolet à O, 1 Laser Glace, 20 Bulles d'O, 20 Sécrétion, 23 Abîme, 28 Jet-Pierres, 32 Séisme, 33 Gaz Toxik, 40 Toxik, 45 Destruction, 46 Éboulement, 52 Clonage, 60 Conversion 2, 70 Tempête Sable, 70 Aurore, 80 Camouflage, 90 Giclédo, 99 Rayon Gemme
- **CT :** Plénitude, Toxik, Gonflette, Puiss. Cachée, Zénith, Provoc, Ultralaser, Mur Lumière, Abri, Giga-Sangsue, Rune Protect, Frustration, Lance-Soleil, Tonnerre, Séisme, Protection, Lance-Flammes, Déflagration, Tomberoche, Tourmente, Force Cachée, Repos, Attraction, Larcin, Saisie, Surchauffe, Surf, Force, Flash, Éclate-Roc, Cascade, Plongée, Exploforce, Saumure, Rayon Chargé, Ténacité, Feu Follet, Embargo, Explosion, Giga Impact, Poliroche, Avalanche, Gyroballe, Piège de Roc, Éboulement, Blabla Dodo, Vantardise, Clonage, Luminocanon

### Sourifier (n° 1592)

- **Types :** Normal / Fée
- **Talents :** Toison Herbue / Infiltration ; caché : Créa-Herbe
- **Stats :** PV 50, Att 110, Déf 55, AtqS 110, DéfS 50, Vit 130 (total 505)
- **Évolution :** aucune
- **Capture / EXP :** 127 / 116 ; croissance : MEDIUM_SLOW
- **Sexe / taille / poids :** PERCENT_FEMALE(50) ; 0.6 m ; 3.3 kg
- **Par niveau :** Évo. Solherbe, 1 Écras'Face, 1 Jet de Sable, 1 Mimi-Queue, 2 Morsure, 5 Rugissement, 13 Poudre Toxik, 13 Para-Spore, 13 Poudre Dodo, 25 Tunnel, 30 Vampirisme, 34 Croc de Mort, 35 Larcin, 45 Queue de Fer, 51 Racines, 53 Phytomixeur, 62 Queue-Poison, 75 Tranche-Nuit, 85 Crocs Éclair, 95 Crocs Givre, 95 Crocs Feu, 97 Éco-Sphère, 99 Tête de Fer
- **CT :** Draco-Griffe, Balle Graine, Puiss. Cachée, Zénith, Provoc, Abri, Danse Pluie, Giga-Sangsue, Rune Protect, Queue de Fer, Retour, Reflet, Protection, Aéropique, Tourmente, Façade, Force Cachée, Repos, Attraction, Larcin, Échange, Saisie, Coupe, Éco-Sphère, Faux-Chage, Ténacité, Représailles, Danse Lames, Luminocanon

### Sanscorps (n° 1597)

- **Types :** Spectre / Normal
- **Talents :** Boom Final / Aura Ténébreuse ; caché : Il te fixe
- **Stats :** PV 75, Att 100, Déf 100, AtqS 110, DéfS 120, Vit 69 (total 574)
- **Évolution :** aucune
- **Capture / EXP :** 25 / 285 ; croissance : MEDIUM_SLOW
- **Sexe / taille / poids :** PERCENT_FEMALE(75) ; 2.7 m ; 1.7 kg
- **Par niveau :** 1 Hantise, 1 Hypnose, 1 Buée Noire, 1 Giga-Sangsue, 1 Pics Toxik, 1 Étonnement, 1 Léchouille, 5 Regard Noir, 8 Grimace, 10 Ball'Ombre, 13 Bluff, 17 Onde Folie, 20 Ombre Nocturne, 22 Dépit, 25 Souvenir, 30 Ball'Météo, 35 Vibrobscur, 40 Regard Médusant, 42 Châtiment, 45 Onde Vide, 48 Cauchemar, 50 Distorsion, 55 Malédiction, 60 Vent Mauvais, 65 Change Éclair, 70 Rayon Simple, 75 Lien du Destin, 80 Revenant, 85 Poison Croix, 88 Requiem, 91 Boue-Bombe, 95 Hydro-Queue, 99 Explonuit, 99 Pupille, 100 Pluie rouge
- **CT :** Plénitude, Toxik, Grêle, Gonflette, Puiss. Cachée, Zénith, Provoc, Blizzard, Ultralaser, Mur Lumière, Abri, Danse Pluie, Giga-Sangsue, Rune Protect, Frustration, Lance-Soleil, Queue de Fer, Fatal-Foudre, Retour, Psyko, Ball'Ombre, Reflet, Protection, Onde de Choc, Repos, Attraction, Larcin, Échange, Saisie, Coupe, Force, Flash, Éclate-Roc, Atterrissage, Exploforce, Éco-Sphère, Faux-Chage, Rayon Chargé, Draco-Choc, Feu Follet, Embargo, Boost, Vibrobscur, Plaie Croix, Blabla Dodo, Dévorêve, Vantardise, Demi-Tour, Clonage, Luminocanon, Distorsion

### Méga-Sanscorps (n° 1598)

- **Types :** Spectre / Ténèbres
- **Talents :** Vide / Vide ; caché : Vide
- **Stats :** PV 75, Att 140, Déf 100, AtqS 150, DéfS 100, Vit 109 (total 674)
- **Évolution :** aucune
- **Capture / EXP :** 25 / 285 ; croissance : MEDIUM_SLOW
- **Sexe / taille / poids :** PERCENT_FEMALE(75) ; 2.7 m ; 1.7 kg
- **Par niveau :** 1 Hantise, 1 Hypnose, 1 Buée Noire, 1 Giga-Sangsue, 1 Pics Toxik, 1 Étonnement, 1 Léchouille, 5 Regard Noir, 8 Grimace, 10 Ball'Ombre, 13 Bluff, 17 Onde Folie, 20 Ombre Nocturne, 22 Dépit, 25 Souvenir, 30 Ball'Météo, 35 Vibrobscur, 40 Regard Médusant, 42 Châtiment, 45 Onde Vide, 48 Cauchemar, 50 Distorsion, 55 Malédiction, 60 Vent Mauvais, 65 Change Éclair, 70 Rayon Simple, 75 Lien du Destin, 80 Revenant, 85 Poison Croix, 88 Requiem, 91 Boue-Bombe, 95 Hydro-Queue, 99 Explonuit, 99 Pupille, 100 Pluie rouge
- **CT :** Plénitude, Toxik, Grêle, Gonflette, Puiss. Cachée, Zénith, Provoc, Blizzard, Ultralaser, Mur Lumière, Abri, Danse Pluie, Giga-Sangsue, Rune Protect, Frustration, Lance-Soleil, Queue de Fer, Fatal-Foudre, Retour, Psyko, Ball'Ombre, Reflet, Protection, Onde de Choc, Repos, Attraction, Larcin, Échange, Saisie, Coupe, Force, Flash, Éclate-Roc, Atterrissage, Exploforce, Éco-Sphère, Faux-Chage, Rayon Chargé, Draco-Choc, Feu Follet, Embargo, Boost, Vibrobscur, Plaie Croix, Blabla Dodo, Dévorêve, Vantardise, Demi-Tour, Clonage, Luminocanon, Distorsion

### Sanscorps Gigamax (n° 1599)

- **Types :** Spectre / Normal
- **Talents :** Boom Final / Aura Ténébreuse ; caché : Il te fixe
- **Stats :** PV 75, Att 100, Déf 100, AtqS 110, DéfS 120, Vit 69 (total 574)
- **Évolution :** aucune
- **Capture / EXP :** 25 / 285 ; croissance : MEDIUM_SLOW
- **Sexe / taille / poids :** PERCENT_FEMALE(75) ; 24.0 m ; 1.7 kg
- **Par niveau :** 1 Hantise, 1 Hypnose, 1 Buée Noire, 1 Giga-Sangsue, 1 Pics Toxik, 1 Étonnement, 1 Léchouille, 5 Regard Noir, 8 Grimace, 10 Ball'Ombre, 13 Bluff, 17 Onde Folie, 20 Ombre Nocturne, 22 Dépit, 25 Souvenir, 30 Ball'Météo, 35 Vibrobscur, 40 Regard Médusant, 42 Châtiment, 45 Onde Vide, 48 Cauchemar, 50 Distorsion, 55 Malédiction, 60 Vent Mauvais, 65 Change Éclair, 70 Rayon Simple, 75 Lien du Destin, 80 Revenant, 85 Poison Croix, 88 Requiem, 91 Boue-Bombe, 95 Hydro-Queue, 99 Explonuit, 99 Pupille, 100 Pluie rouge
- **CT :** Plénitude, Toxik, Grêle, Gonflette, Puiss. Cachée, Zénith, Provoc, Blizzard, Ultralaser, Mur Lumière, Abri, Danse Pluie, Giga-Sangsue, Rune Protect, Frustration, Lance-Soleil, Queue de Fer, Fatal-Foudre, Retour, Psyko, Ball'Ombre, Reflet, Protection, Onde de Choc, Repos, Attraction, Larcin, Échange, Saisie, Coupe, Force, Flash, Éclate-Roc, Atterrissage, Exploforce, Éco-Sphère, Faux-Chage, Rayon Chargé, Draco-Choc, Feu Follet, Embargo, Boost, Vibrobscur, Plaie Croix, Blabla Dodo, Dévorêve, Vantardise, Demi-Tour, Clonage, Luminocanon, Distorsion

## Annexe C : champions, Ligue et Timmy

Tous les combats sont en duo. IV identiques dans les six statistiques.

### 1 · Roxanne (Roche)

**Mécaniques : aucune.** IV 8.

**Stratégie :** Tarinor lance Tempête de sable : les Roche gagnent de la Déf. Spé. Plusieurs ont Fermeté et survivent à un coup fatal. Éboulement touche tes deux Pokémon.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Selutin | 12 | Baie Oran | Fermeté | Prudent | 0 | Jet-Pierres, Tir de Boue, Armure, Abri |
| Nodulithe | 12 | - | Fermeté | Rigide | 0 | Boule Roc, Coup d'Boule, Armure, Coud'Boue |
| Rocabot | 13 | - | Esprit Vital | Jovial | 0 | Jet-Pierres, Morsure, Grondement, Abri |
| Charbi | 12 | - | Ignifugé | Malin | 0 | Tomberoche, Brouillard, Tour Rapide, Abri |
| Anorith | 13 | - | Armurbaston | Rigide | 0 | Tomberoche, Taillade, Pistolet à O, Abri |
| Tarinor | 15 | Baie Sitrus | Fermeté | Relax | 0 | Tempête Sable, Tomberoche, Cage Éclair, Abri |

### 2 · Bastien (Combat)

**Mécaniques : Z.** IV 12.

**Stratégie :** Kungfouine place Bluff pendant que Makuhita attaque. Méditikka et Pandespiègle font Coup d'Main pour gonfler la capacité Z.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Kungfouine | 17 | Baie Oran | Attention | Jovial | 40 Vit / 40 Att | Bluff, Forte-Paume, Météores, Abri |
| Pandespiègle | 16 | Baie Oran | Poing de Fer | Rigide | 40 Att / 40 PV | Coup d'Main, Cogne, Tomberoche, Abri |
| Charpenti | 16 | - | Cran | Rigide | 40 Att / 40 PV | Balayette, Jet-Pierres, Puissance, Abri |
| Méditikka | 17 | - | Force Pure | Jovial | 40 Vit / 40 Att | Coup d'Main, Forte-Paume, Choc Mental, Abri |
| Machoc | 17 | Baie Oran | Annule Garde | Rigide | 40 Att / 40 PV | Balayette, Pisto-Poing, Tomberoche, Gonflette |
| Makuhita | 19 | Combazélite | Isograisse | Rigide | 40 Att / 40 PV | Forte-Paume, Bluff, Tomberoche, Abri |

### 3 · Voltère (Électrik)

**Mécaniques : Méga.** IV 15.

**Stratégie :** Décharge frappe tout le monde, mais Emolga (Motorisé), Pachirisu (Absorb Volt) et Élecsprint (Paratonnerre) l'absorbent. Pachirisu détourne les coups avec Par Ici.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Emolga | 21 | Baie Oran | Motorisé | Timide | 64 Vit / 64 Att Spé | Onde de Choc, Acrobatie, Encore, Abri |
| Pachirisu | 21 | Baie Sitrus | Absorbe-Volt | Calme | 64 PV / 64 Déf Spé | Par Ici, Frotte-Frimous., Coup d'Main, Abri |
| Posipi | 21 | - | Plus | Timide | 64 Vit / 64 Att Spé | Onde de Choc, Coup d'Main, Météores, Abri |
| Négapi | 21 | - | Moins | Timide | 64 Vit / 64 Att Spé | Onde de Choc, Cage Éclair, Météores, Abri |
| Magnéton | 22 | Baie Oran | Fermeté | Modeste | 64 Att Spé / 64 PV | Coup d'Jus, Miroi-Tir, Cage Éclair, Abri |
| Élecsprint | 24 | Élecsprintite | Paratonnerre | Timide | 64 Att Spé / 64 Vit | Coup d'Jus, Aboiement, Rebondifeu, Abri |

### 4 · Adriane (Feu)

**Mécaniques : Dynamax.** IV 18.

**Stratégie :** Goupix pose le Soleil (Roche Chaude), Scovilain devient deux fois plus rapide avec Chlorophylle, Scolocendre passe Gigamax et piège ton équipe.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Goupix | 25 | Roche Chaude | Sécheresse | Timide | 100 Vit / 100 Att Spé | Flammèche, Entrave, Feu Follet, Abri |
| Scovilain | 27 | Baie Oran | Chlorophylle | Modeste | 100 Att Spé / 100 Vit | Lance-Flammes, Giga-Sangsue, Poudre Fureur, Abri |
| Ponyta | 25 | - | Torche | Jovial | 100 Att / 100 Vit | Roue de Feu, Écrasement, Hypnose, Abri |
| Camérupt | 27 | Baie Pocpoc | Solide Roc | Discret | 100 Att Spé / 100 PV | Ébullilave, Telluriforce, Bâillement, Abri |
| Scolocendre *(Gigamax)* | 28 | Baie Sitrus | Torche | Rigide | 100 Att / 100 PV | Roue de Feu, Piqûre, Centrifugifle, Abri |
| Chartor | 29 | Charbon | Sécheresse | Discret | 100 Att Spé / 100 PV | Ébullilave, Lance-Soleil, Bâillement, Abri |

### 5 · Norman (Normal)

**Mécaniques : Téra.** IV 21.

**Stratégie :** Porygon2 ou Gouroutan installent Distorsion : les lents jouent en premier. Spinda utilise Échange sur Monaflèmit pour lui retirer Absentéisme.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Porygon2 | 29 | Évoluroc | Télécharge | Malpoli | 128 PV / 124 Déf Spé | Distorsion, Triplattaque, Vent Glace, Soin |
| Gouroutan | 29 | Herbe Mental | Attention | Relax | 128 PV / 124 Déf | Distorsion, Sommation, Rafale Psy, Abri |
| Spinda | 27 | Ceinture Force | Tempo Perso | Brave | 128 PV / 124 Att | Échange, Bluff, Coup d'Main, Abri |
| Linéon | 29 | Baie Sitrus | Gloutonnerie | Rigide | 128 Att / 124 PV | Cognobidon, Vitesse Extrême, Griffe Ombre, Abri |
| Deusolourdo | 30 | Restes | Sérénité | Discret | 128 PV / 124 Att Spé | Hyperceuse, Plaquage, Regard Médusant, Abri |
| Monaflèmit *(Téra Normal)* | 31 | Mouchoir Soie | Absentéisme | Brave | 128 Att / 124 PV | Damoclès, Marto-Poing, Griffe Ombre, Coup Bas |

### 6 · Alizée (Vol)

**Mécaniques : Z, Méga.** IV 24.

**Stratégie :** Cornèbre (Farceur) lance Vent Arrière en priorité. Bekipan amène la pluie pour sa capacité Z Eau et un Vent Violent infaillible. Brutalibré double sa vitesse une fois sa baie mangée.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Cornèbre | 30 | Évoluroc | Farceur | Calme | 180 PV / 180 Déf Spé | Vent Arrière, Buée Noire, Aboiement, Abri |
| Bekipan | 31 | Aquazélite | Crachin | Modeste | 180 Att Spé / 180 PV | Vibraqua, Lame d'Air, Vent Violent, Abri |
| Brutalibré | 31 | Baie Sitrus | Délestage | Jovial | 180 Att / 180 Vit | Casse-Brique, Acrobatie, Tomberoche, Abri |
| Tropius | 30 | Restes | Récolte | Modeste | 180 PV / 180 Att Spé | Lame d'Air, Giga-Sangsue, Garde Large, Abri |
| Corvaillus | 32 | Casque Brut | Armure Miroir | Malin | 180 PV / 180 Déf | Tête de Fer, Big Splash, Bec Vrille, Atterrissage |
| Altaria | 33 | Altarite | Médic Nature | Modeste | 180 Att Spé / 180 PV | Mégaphone, Draco-Choc, Canicule, Abri |

### 7 · Lévy & Tatia (Psy)

**Mécaniques : Z, Méga, Dynamax.** IV 27.

**Stratégie :** Kaorine et Métalosse lancent Séisme : les quatre autres volent ou lévitent et ne sont pas touchés.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Cryptéro | 41 | Orbe Vie | Garde Magik | Timide | 220 Att Spé / 220 Vit | Psyko, Lame d'Air, Vent Arrière, Abri |
| Archéodong *(Dynamax)* | 41 | Baie Sitrus | Lévitation | Malpoli | 220 PV / 220 Déf Spé | Distorsion, Gyroballe, Hypnose, Psyko |
| Séléroc | 42 | Lumargile | Lévitation | Modeste | 220 Att Spé / 220 PV | Pouvoir Lunaire, Rayon Gemme, Mur Lumière, Protection |
| Solaroc | 42 | Pyrozélite | Lévitation | Rigide | 220 Att / 220 PV | Boutefeu, Éboulement, Psykoud'Boul, Abri |
| Kaorine | 41 | Herbe Mental | Lévitation | Relax | 220 PV / 220 Att | Séisme, Interversion, Laser Glace, Abri |
| Métalosse | 42 | Métalossite | Corps Sain | Jovial | 220 Att / 220 Vit | Séisme, Poing Météore, Psykoud'Boul, Abri |

### 8 · Juan (Eau)

**Mécaniques : tout.** IV 31.

**Stratégie :** Tarpaud amène la pluie : Hyporoi double sa vitesse. Suicune lance Vent Arrière et baisse ton Att Spé avec Aboiement.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Tarpaud | 42 | Roche Humide | Crachin | Assuré | 252 PV / 252 Déf | Ocroupi, Coup d'Main, Requiem, Abri |
| Amphinobi | 43 | Ténébrozélite | Protéen | Timide | 252 Att Spé / 252 Vit | Vibrobscur, Laser Glace, Surf, Abri |
| Lokhlass *(Gigamax)* | 44 | Baie Sitrus | Absorbe-Eau | Modeste | 252 Att Spé / 252 PV | Surf, Lyophilisation, Tonnerre, Abri |
| Hyporoi *(Téra Eau)* | 46 | Orbe Vie | Glissade | Modeste | 252 Att Spé / 252 Vit | Ocroupi, Draco-Météore, Laser Glace, Abri |
| Léviator | 44 | Léviatorite | Intimidation | Rigide | 252 Att / 252 Vit | Cascade, Mâchouille, Danse Draco, Abri |
| Suicune | 45 | Restes | Attention | Calme | 252 PV / 252 Déf Spé | Vent Arrière, Ébullition, Aboiement, Abri |

### Conseil 4 · Damien (Ténèbres)

**Mécaniques : tout.** IV 31.

**Stratégie :** Dimoret utilise Baston sur Absol (Cœur Noble) : son Attaque explose dès le premier tour.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Dimoret | 46 | Ceinture Force | Pression | Jovial | 252 Att / 252 Vit | Baston, Bluff, Chute Glace, Abri |
| Tyranocif | 48 | Tyranocivite | Sable Volant | Rigide | 252 Att / 252 PV | Éboulement, Mâchouille, Balayage, Abri |
| Tengalice | 47 | Florazélite | Chlorophylle | Naïf | 252 Att Spé / 252 Vit | Tempête Verte, Vibrobscur, Bluff, Abri |
| Angoliath *(Gigamax)* | 47 | Lumargile | Farceur | Prudent | 252 PV / 252 Déf Spé | Choc Émotionnel, Protection, Mur Lumière, Cage Éclair |
| Absol *(Téra Ténèbres)* | 48 | Lentilscope | Cœur Noble | Jovial | 252 Att / 252 Vit | Coup Bas, Coupe Psycho, Danse Lames, Abri |
| Yveltal | 49 | Baie Sitrus | Aura Ténébreuse | Timide | 252 Att Spé / 252 Vit | Mort'Ailes, Vibrobscur, Vent Arrière, Abri |

### Conseil 4 · Spectra (Spectre)

**Mécaniques : tout.** IV 31.

**Stratégie :** Méga-Ectoplasma (Marque Ombre) t'empêche de fuir et lance Requiem : tes Pokémon tombent au bout de trois tours, pendant que Spectra change les siens.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Ténéfix | 49 | Herbe Mental | Farceur | Calme | 252 PV / 252 Déf Spé | Bluff, Feu Follet, À la Queue, Soin |
| Ectoplasma | 50 | Ectoplasmite | Corps Maudit | Timide | 252 Att Spé / 252 Vit | Requiem, Ball'Ombre, Bombe Beurk, Abri |
| Mimiqui | 49 | Spectrozélite | Fantômasque | Rigide | 252 Att / 252 Vit | Griffe Ombre, Câlinerie, Ombre Portée, Abri |
| Téraclope *(Téra Ténèbres)* | 50 | Évoluroc | Pression | Malpoli | 252 PV / 252 Déf Spé | Distorsion, Ombre Nocturne, Balance, Coup d'Main |
| Lanssorien | 50 | Orbe Vie | Corps Sain | Naïf | 252 Att Spé / 252 Vit | Draco-Météore, Ball'Ombre, Lance-Flammes, Abri |
| Giratina *(Dynamax)* | 51 | Restes | Pression | Assuré | 252 PV / 252 Déf | Ball'Ombre, Draco-Choc, Vent Glace, Abri |

### Conseil 4 · Glacia (Glace)

**Mécaniques : tout.** IV 31.

**Stratégie :** Feunard d'Alola amène la neige et pose Voile Aurore (dégâts réduits de moitié). Blizzard ne rate plus.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Feunard d'Alola | 51 | Lumargile | Alerte Neige | Timide | 252 Att Spé / 252 Vit | Voile Aurore, Blizzard, Pouvoir Lunaire, Abri |
| Oniglali | 52 | Ceinture Force | Attention | Jovial | 252 Att / 252 Vit | Crocs Givre, Séisme, Éclats Glace, Abri |
| Mammochon | 52 | Terrazélite | Isograisse | Jovial | 252 Att / 252 Vit | Séisme, Chute Glace, Éclats Glace, Abri |
| Kaimorse *(Téra Eau)* | 52 | Baie Sitrus | Isograisse | Modeste | 252 PV / 252 Att Spé | Blizzard, Surf, Encore, Abri |
| Momartik | 51 | Momartikite | Rideau Neige | Timide | 252 Att Spé / 252 Vit | Ball'Ombre, Blizzard, Lien du Destin, Abri |
| Kyurem *(Dynamax)* | 53 | Orbe Vie | Pression | Modeste | 252 Att Spé / 252 Vit | Blizzard, Draco-Météore, Telluriforce, Abri |

### Conseil 4 · Aragon (Dragon)

**Mécaniques : tout.** IV 31.

**Stratégie :** Dracolosse lance Vent Arrière, les autres montent avec Danse Draco. Altaria (Ciel Gris) annule ta météo.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Altaria | 53 | Baie Sitrus | Ciel Gris | Calme | 252 PV / 252 Déf Spé | Vent Arrière, Coup d'Main, Draco-Choc, Atterrissage |
| Drattak | 55 | Drattakite | Intimidation | Naïf | 252 Att / 252 Vit | Damoclès, Danse Draco, Déflagration, Abri |
| Libégon | 53 | Dracozélite | Lévitation | Jovial | 252 Att / 252 Vit | Draco-Griffe, Séisme, Danse Draco, Abri |
| Hyporoi *(Téra Dragon)* | 53 | Lentilscope | Sniper | Modeste | 252 Att Spé / 252 Vit | Draco-Météore, Hydrocanon, Puissance, Abri |
| Dracolosse | 54 | Baie Prine | Multiécaille | Rigide | 252 Att / 252 PV | Vitesse Extrême, Draco-Griffe, Vent Arrière, Abri |
| Rayquaza *(Dynamax)* | 55 | Orbe Vie | Air Lock | Naïf | 252 Att / 252 Vit | Draco-Ascension, Vitesse Extrême, Telluriforce, Abri |

### Maître · Marc (libre)

**Mécaniques : tout.** IV 31.

**Stratégie :** Équipe méta. Boréas lance Vent Arrière en priorité, Félinferno fait Bluff et Intimidation, Jirachi détourne les coups : Kyogre (Giclédo sous la pluie) et Sylveroy (Éclat Spectral) frappent sans être dérangés.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Félinferno | 56 | Baie Sitrus | Intimidation | Prudent | 252 PV / 252 Déf Spé | Bluff, Boutefeu, Dernier Mot, Sabotage |
| Kangourex | 57 | Kangourexite | Querelleur | Rigide | 252 Att / 252 PV | Damoclès, Coup Bas, Balayage, Abri |
| Boréas *(Dynamax)* | 56 | Ceinture Force | Farceur | Timide | 252 Att Spé / 252 Vit | Vent Arrière, Typhon Hivernal, Provoc, Abri |
| Kyogre | 58 | Aquazélite | Crachin | Modeste | 252 Att Spé / 252 Vit | Giclédo, Onde Originelle, Laser Glace, Abri |
| Sylveroy Effroi *(Téra Spectre)* | 58 | Orbe Vie | Osmose Équine | Timide | 252 Att Spé / 252 Vit | Éclat Spectral, Psyko, Machination, Abri |
| Jirachi | 57 | Restes | Sérénité | Prudent | 252 PV / 252 Déf Spé | Par Ici, Tête de Fer, Vent Glace, Coup d'Main |

### Timmy · Lavandia (premier duel)

**Mécaniques : aucune.** IV 10.

**Stratégie :** Équipe de départ de Timmy : Floette Éternelle entourée de Pokémon non évolués. IA faible.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Florges | 17 | Baie Oran | Flora-Voile | Modeste | 0 | Vent Féérique, Feuille Magik, Vœu, Abri |
| Rocabot | 16 | - | Regard Vif | Jovial | 0 | Jet-Pierres, Morsure, Grondement, Charge |
| Froussardine | 16 | - | Banc | Discret | 0 | Pistolet à O, Rugissement, Coup d'Main, Abri |
| Wushours | 15 | - | Attention | Rigide | 0 | Éclate-Roc, Groz'Yeux, Puissance, Ténacité |
| Munna | 15 | - | Synchro | Modeste | 0 | Rafale Psy, Hypnose, Boul'Armure, Abri |
| Chrysacier | 15 | - | Mue | Hardi | 0 | Armure |

### Timmy · Route Victoire (combat final) (légendaires)

**Mécaniques : tout.** IV 31.

**Stratégie :** Ogerpon lance Par Ici et protège Floette, qui monte avec Plénitude. Pêchaminus affaiblit avec Dernier Mot, Froussardine fait Coup d'Main, Shifours ignore Abri et Lougaroc achève avec sa capacité Z.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Florges | 48 | Floettite | Flora-Voile | Timide | 252 Att Spé / 252 Vit / 4 PV | Lumière Néant, Éclat Magique, Plénitude, Abri |
| Shifours *(Gigamax)* | 47 | Ceinture Force | Poing Invisible | Jovial | 252 Att / 252 Vit / 4 PV | Poing Obscur, Close Combat, Coup Bas, Abri |
| Ogerpon *(Téra Feu)* | 47 | Masque Fourneau | Brise Moule | Rigide | 252 Att / 252 Vit / 4 PV | Massue Liane, Par Ici, Encornebois, Pico-Défense |
| Lougaroc | 46 | Lougarozélite | Griffe Dure | Jovial | 252 Att / 252 Vit / 4 PV | Lame de Roc, Vif Roc, Close Combat, Abri |
| Froussardine | 46 | Baie Sitrus | Banc | Discret | 252 PV / 252 Att Spé / 4 Déf | Ocroupi, Coup d'Main, Laser Glace, Abri |
| Pêchaminus | 46 | Restes | Emprise Toxique | Assuré | 252 PV / 252 Déf / 4 Déf Spé | Chaîne Malsaine, Dernier Mot, Ball'Ombre, Abri |

## Annexe D : tous les dresseurs modifiés

Dresseurs dont l'équipe (espèces ou niveaux) diffère de la base, commits et modifications en cours compris.

| Identifiant | Nom | Équipe (niveau) |
|---|---|---|
| `GRUNT_PETALBURG_WOODS` | SBIRE | Garmissile (8), Carvanha (8) |
| `GROUPE_OMBRE_SBIRE` | SBIRE | Soporifik Obscur (22), Miaouss (18), Miaouss d'Alola (18), Miaouss de Galar (18), Pitrouille (19), Brocelôme (20) |
| `DAISY_OMBRE` | NINA | Ceribou Obscur (22), Rozbouton (18), Rozelia (20), Flabébé (19) |
| `AMY_AND_LIV_1` | EVE & AWA | Pachirisu (15), Emolga (15), Posipi (15) |
| `ANDREW` | ALI | Ptitard (5), Rémoraid (10), Loupio (15), Geneau Obscur (22) |
| `MIGUEL_1` | MICHEL | Skitty (15), Chaglam (15), Psystigri (15) |
| `MARCOS` | JÉRÉMIA | Toxizap (15), Lixy (15), Statitik (15), Miaouss de Galar Obscur (22) |
| `RHETT` | YORICK | Férosinge (15), Charpenti (15), Méditikka (15), Canarticho de Galar Obscur (22) |
| `PETE` | LASZLO | Mustébouée (15), Viskuse (15), Kokiyas (15) |
| `ISABELLE` | ISABEAU | Stari (15), Vorastérie (15), Coquiperl (15) |
| `EDWARD` | ÉDOUARD | Munna (15), Lewsor (15), Spoink (15) |
| `JACLYN` | JACQUELINE | Natu (16), Chovsourir (16), Scrutella (16) |
| `EDWIN_1` | MARTIN | Larveyette (14), Mimantis (14), Lépidonille (14), Acéteau Obscur (22) |
| `JACOB` | JACOB | Zébibron (6), Minisange (6), Charibari (14) |
| `ANTHONY` | ANTHONY | Charibari (14), Têtampoule (14), Picassaut (14) |
| `BENJAMIN_1` | BENJAMIN | Scalpion (16), Zapétrel (16), Tic (16) |
| `JASMINE` | YASMINA | Statitik (14), Minisange (14), Picassaut (6) |
| `ABIGAIL_1` | GAËLLE | Zébibron (16), Étourmi (16), Ponyta (16) |
| `ALYSSA` | ALYSSA | Zapétrel (15), Pohm (15), Wattouat (15) |
| `ISABEL_1` | ISABELLE | Mélo (14), Pichu (14), Posipi (14) |
| `KALEB` | KALEB | Togedemaru (14), Négapi (14), Bombydou (14) |
| `TIMMY` | TIM | Minisange (13), Galekid (15), Keunotor (13), Rattatac d'Alola Obscur (22) |
| `JOSEPH` | JOSEPH | Chuchmur (14), Sonistrelle (14), Pohm (14), Fectre Obscur (22) |
| `DAVID` | DAVID | Babimanta (25), Hypocéan (25), Carvanha (25) |
| `ALICE` | ALICE | Loupio (24), Lovdisc (24), Flingouste (24) |
| `HUEY` | HENRI | Férosinge (12), Picassaut (12), Machoc (12) |
| `EDMOND` | EDMOND | Krabby (13), Ramoloss (13), Goélise (13) |
| `RICKY_1` | RACHID | Psykokwak (13), Keunotor (13), Magicarpe (13) |
| `LOLA_1` | LÉA | Axoloto (12), Hypotrempe (12), Carapuce (12) |
| `AUSTINA` | AURÉLIA | Otaria (26), Khélocrok (26), Corayon (26) |
| `GWEN` | GWENAËLLE | Têtarte (26), Coquiperl (26), Kokiyas (26) |
| `CARTER` | FRANCIS | Poissoroy (25), Bargantua (25), Barloche (25) |
| `MEL_AND_PAUL` | MEL & PAUL | Papilusion (27), Prismillon (27), Muciole (27) |
| `CHANDLER` | JEANNOT | Tritonde (12), Sancoki (12), Ptitard (12) |
| `HAILEY` | VÉRO | Azurill (13), Écayon (13), Otaquin (13) |
| `ELIJAH` | ELLIAH | Airmure (25), Colombeau (25), Hélédelle (25) |
| `AMY_AND_LIV_2` à `_6` | EVE & AWA | Rematchs à 6 : Pachirisu, Emolga, Posipi, Dedenne, Pikachu, Togedemaru. Dernier : Pikachu Gigamax |
| `MIGUEL_2` à `_5` | MICHEL | Rematchs à 6 : Delcatty, Chaffreux, Mistigrix, Léopardus, Miaouss, Matoufeu. Dernier : Miaouss Gigamax |
| `EDWIN_2` à `_5` | MARTIN | Rematchs à 6 : Manternel, Floramantis, Prismillon, Papilusion, Scarhino, Scarabrute. Dernier : Papilusion Gigamax |
| `BENJAMIN_2` à `_5` | BENJAMIN | Rematchs à 6 : Scalproie, Fulgulairo, Cliticlic, Cizayox, Melmetal, Lucario. Dernier : Cizayox Méga |
| `ABIGAIL_2` à `_5` | GAËLLE | Rematchs à 6 : Zéblitz, Étouraptor, Galopa, Roucarnage, Arcanin, Dodrio. Dernier : Roucarnage Méga |
| `ISABEL_2` à `_5` | ISABELLE | Rematchs à 6 : Mélodelfe, Raichu, Posipi, Togekiss, Nanméouïe, Granbull. Dernier : Nanméouïe Méga |
| `RICKY_2` à `_5` | RACHID | Rematchs à 6 : Akwakwak, Castorno, Léviator, Lokhlass, Flagadoss, Lamantine. Dernier : Lokhlass Gigamax |
| `LOLA_2` à `_5` | LÉA | Rematchs à 6 : Maraiste, Hyporoi, Krabboss, Tentacruel, Tortank, Aquali. Dernier : Krabboss Gigamax |
| `CINDY_1` | SANDY | Crèmy (7), Croquine (7) |
| `WINSTON_1` | JEAN-MARIE | Miaouss (8), Miaouss d'Alola (10), Miaouss de Galar (7), Mordudor (9) |
| `SIDNEY` | DAMIEN | Dimoret (46), Tyranocif (48), Tengalice (47), Angoliath (47), Absol (48), Yveltal (49) |
| `PHOEBE` | SPECTRA | Ténéfix (49), Ectoplasma (50), Mimiqui (49), Téraclope (50), Lanssorien (50), Giratina (51) |
| `GLACIA` | GLACIA | Feunard d'Alola (51), Oniglali (52), Mammochon (52), Kaimorse (52), Momartik (51), Kyurem (53) |
| `DRAKE` | ARAGON | Altaria (53), Drattak (55), Libégon (53), Hyporoi (53), Dracolosse (54), Rayquaza (55) |
| `ROXANNE_1` | ROXANNE | Selutin (12), Nodulithe (12), Rocabot (13), Charbi (12), Anorith (13), Tarinor (15) |
| `BRAWLY_1` | BASTIEN | Kungfouine (17), Pandespiègle (16), Charpenti (16), Méditikka (17), Machoc (17), Makuhita (19) |
| `WATTSON_1` | VOLTERE | Emolga (21), Pachirisu (21), Posipi (21), Négapi (21), Magnéton (22), Élecsprint (24) |
| `FLANNERY_1` | ADRIANE | Goupix (25), Scovilain (27), Ponyta (25), Camérupt (27), Scolocendre (28), Chartor (29) |
| `NORMAN_1` | NORMAN | Porygon2 (29), Gouroutan (29), Spinda (27), Linéon (29), Deusolourdo (30), Monaflèmit (31) |
| `WINONA_1` | ALIZEE | Cornèbre (30), Bekipan (31), Brutalibré (31), Tropius (30), Corvaillus (32), Altaria (33) |
| `TATE_AND_LIZA_1` | LEVY&TATIA | Cryptéro (41), Archéodong (41), Séléroc (42), Solaroc (42), Kaorine (41), Métalosse (42) |
| `JUAN_1` | JUAN | Tarpaud (42), Amphinobi (43), Lokhlass (44), Hyporoi (46), Léviator (44), Suicune (45) |
| `CALVIN_1` | CALVIN | Zigzaton (5), Zigzaton de Galar (5) |
| `BILLY` | WILLY | Rongourmand (6), Pâtachiot (6) |
| `ALLEN` | ALAIN | Pichu (4), Évoli (4) |
| `WALLACE` | MARC | Félinferno (56), Kangourex (57), Boréas (56), Kyogre (58), Sylveroy (58), Jirachi (57) |
| `IVAN` | YVAN | Magicarpe (7), Krabby (7) |
| `GINA_AND_MIA_1` | GINA & MIA | Mordudor (7), Guérilande (7) |
| `WALLY_VR_1` | TIMMY | Florges (48), Shifours (47), Ogerpon Hearthflame (47), Lougaroc (46), Froussardine (46), Pêchaminus (46) |
| `BRENDAN_ROUTE_103_MUDKIP` | BRICE | Germignon (5), Fectre (5) |
| `BRENDAN_ROUTE_103_TREECKO` | BRICE | Feunnec (5), Geneau (5) |
| `BRENDAN_ROUTE_103_TORCHIC` | BRICE | Gobou (5), Acéteau (5) |
| `MAY_ROUTE_103_MUDKIP` | FLORA | Chétiflor (5), Fectre (5) |
| `MAY_ROUTE_103_TREECKO` | FLORA | Salamèche (5), Geneau (5) |
| `MAY_ROUTE_103_TORCHIC` | FLORA | Kaiminus (5), Acéteau (5) |
| `TIANA` | MARIANNE | Riolu (4), Castform (4), Anchwatt (4) |
| `HALEY_1` | AUDE | Flamajou (10), Flotajou (10), Feuillajou (10) |
| `RICK` | OMAR | Chenipan (4), Aspicot (4) |
| `LYLE` | FELIX | Coxy (5), Apitrini (5) |
| `JAMES_1` | JAMES | Ningale (6), Larvibule (6) |
| `WALLY_MAUVILLE` | TIMMY | Florges (17), Rocabot (16), Froussardine (16), Wushours (15), Munna (15), Chrysacier (15) |
| `WALLY_VR_2` | TIMMY | Florges (50), Shifours (49), Ogerpon Hearthflame (49), Lougaroc (48), Froussardine (48), Pêchaminus (48) |
| `WALLY_VR_3` | TIMMY | Florges (53), Shifours (52), Ogerpon Hearthflame (52), Lougaroc (51), Froussardine (51), Pêchaminus (51) |
| `WALLY_VR_4` | TIMMY | Florges (56), Shifours (55), Ogerpon Hearthflame (55), Lougaroc (54), Froussardine (54), Pêchaminus (54) |
| `WALLY_VR_5` | TIMMY | Florges (60), Shifours (59), Ogerpon Hearthflame (59), Lougaroc (58), Froussardine (58), Pêchaminus (58) |
| `DARIAN` | REMY | Magicarpe (9), Mustébouée (7) |
| `FACTEUR` | FACTEUR | Souriverte (20), Souriverte (20), Escarchaud (20), Meltan (20), Type:0 (20), Draïeul (20) |

## Annexe E : Pokémon Obscurs

Inspirés de Pokémon XD. Tous les réglages sont dans `include/config/shadow.h`.

### Parcours

1. Le Sbire du Bois Clémenti a un Carvanha obscur.
2. Un PNJ **provisoire** au Bois Clémenti (case 12, 34) donne le **Snatcheur**, puis purifie.

### Sbire du Groupe Ombre (Routes 110 et 103)

- **Route 110** : un sbire (sprite et thème de rencontre de la Team Rocket de RFVF, musique de combat RFVF, classe « GROUPE OMBRE ») est là tant que la Team Aqua barre la route. Il est interrompu à la défaite par « Rah ouais ! » puis « Tsssss », et part. Il a un Soporifik Obscur (n°6).
- **Route 103** : si la Team Aqua est partie et que le sbire n'a pas été battu, on le retrouve devant Nina, même combat et mêmes dialogues de défaite.
- **Nina** : une fois la Team Aqua partie (dans tous les cas), elle a un nouveau dialogue et une nouvelle équipe avec un Ceribou Obscur (n°7).
- Flags : `FLAG_HIDE_ROUTE_110_SBIRE_OMBRE` (0x3C) et `FLAG_HIDE_ROUTE_103_SBIRE_OMBRE` (0x3D). Le sbire battu est le flag de dresseur `TRAINER_GROUPE_OMBRE_SBIRE`.
3. Avec le Snatcheur, une Ball lancée contre un Dresseur capture son Pokémon Obscur. En duo, elle vise l'Obscur toute seule. Il n'y a ni page de Pokédex ni surnom.
4. La jauge du cœur baisse au combat, avec l'Appel et en marchant.
5. Jauge vide : le Pokémon peut être purifié. Il récupère 80 % de l'EXP en réserve, ses EV, de nouvelles attaques et le Ruban National.

### Obscurs ratés, Obscurs Dex, parfums et labo

- **Ratés** : à la fin d'un combat de Dresseur, tout Obscur non capturé (sauf le Riolu du rival) passe « Raté » dans l'Obscurs Dex. Le **Prof. If** (élève du Prof. Seko) les affronte avec son équipe, reconstruite à chaque fois, aura toujours visible.
- **Obscurs Dex** (menu Start, avec le Snatcheur) : 130 entrées, numéro du CSV (Mordudor = 1, Sylveroy = 130). États : ?, Vu, Raté, Obscur, Purifié. Le lieu est la zone de première rencontre. Haut/Bas : une entrée, Gauche/Droite : dix.
- **Parfums** : Parfum (−500), Parfum Sombre (−1000), Parfum Pur (jauge vide). Objets d'équipe, sortent du mode Retour. 3 Parfums donnés au labo.
- **Célébi** (labo) : purifie un Obscur de l'équipe ou du PC, jauge vide obligatoire ; Rayquaza et Sylveroy demandent un Kraknoix doré dans l'équipe. Le Prof. If appelle après le premier Obscur autre que Mordudor.
- **Purification** : Ruban National (comme Pokémon XD) et attaque spéciale du CSV. **Rythme Noir** existe (Voix Cassée ne le change pas en Combat).
- Régénérer le tableau de données : `python3 dev_scripts/gen_obscurs_dex.py`.

### Détection : les yeux dorés

Un Pokémon Obscur de Dresseur n'est reconnu que si un membre de la lignée dorée (Kraknoix, Vibraninf ou Libégon dorés) est **dans l'équipe**, même K.O.

| | Non détecté | Détecté |
|---|---|---|
| Aura à l'entrée au combat | Non | Oui, avec le message « … est un Pokémon Obscur ! » |
| Teinte violette | Non | Oui |
| Attaque Obscure | « … utilise une étrange attaque ! » | Son nom |
| Ball avec le Snatcheur | Refusée | Capture possible |

- Une détection est définitive, même si la lignée dorée quitte ensuite l'équipe.
- Tes propres Pokémon Obscurs sont toujours connus : teinte et aura, sans message.
- Le passage en mode Retour joue l'aura avec une secousse.

### Règles

| Sujet | Valeur |
|---|---|
| Jauge du cœur | 3000 points, affichée en 5 crans |
| Envoyé au combat (une fois par combat) | -100 |
| Appel en mode Retour | -300 |
| Tous les 256 pas (équipe) | -100 |
| Attaques normales débloquées | à 80 %, 60 % et 40 % de jauge restante |
| Nature et stats visibles / EXP visible | à 60 % / 20 % |
| Entrée en mode Retour après une attaque Obscure | 20 % |
| Dégâts en mode Retour | 1/16 des PV max par tour |
| Refus d'une attaque normale en mode Retour | 30 % |
| Vitesse en combat | x1,5 |

- **Appel** : bouton L dans le menu de combat (ou SELECT). Il prend le tour.
- **Mode Retour** : persiste après le combat, empêche d'utiliser un objet sur le Pokémon. Le Centre Pokémon l'enlève.
- **Interdits** : montée de niveau, évolution, bonbons, vitamines, CT, réapprentissage, oubli, surnom, échange, pension, concours, Pokéblocs.

### 18 attaques Obscures (type Obscur)

PP illimités. x2 contre les Pokémon normaux, x0,5 contre les Obscurs.

Charge Noire, Assaut Noir, Bélier Noir, Retour Noir, Aéro Noir, Ardeur Noire, Éclair Noir, Froid Noir, Onde Noire, Rage Noire, Typhon Noir, Blocage Noir, Brume Noire, Souffle Noir, Folie Noire, Percée Noire, Chute Noire, Ciel Noir.

### Ajouter un Pokémon Obscur à un Dresseur

Dans `src/data/trainers.party`, sous le Pokémon, ajouter `Shadow: N`, avec `N` unique de 1 à 130 (le numéro du tableau, Mordudor = 1), et lister ses attaques.

### À faire

- Dessiner le lieu de purification dans Porymap et y attacher `Purification_EventScript_Gardien` (PNJ) et `Purification_EventScript_Pierre` (purification), puis retirer le PNJ provisoire.

## Annexe F : météo Pleine Lune

### Déclenchement

- **Capacité Pleine Lune** (Fée, statut, 5 PP) : 5 tours.
- **Talent Astre Lunaire** (Séléroc, remplace Lévitation) : à l'entrée au combat, 5 tours. Voir « Astre Solaire, Astre Lunaire et Éclipse ».
- **Nuits de pleine lune** : 365,24 / 29,53 = 12,37 pleines lunes par an, doublées : 25 dates fixes (une tous les 14 à 15 jours). Ces nuits-là (`TIME_NIGHT`), les combats en extérieur commencent sous la Pleine Lune pour tout le combat, sauf si la carte a déjà sa météo (pluie, sable, neige…).

| Mois | Dates |
|---|---|
| Janvier | 8, 23 |
| Février | 6, 21 |
| Mars | 7, 22 |
| Avril | 6, 20 |
| Mai | 5, 19 |
| Juin | 3, 18 |
| Juillet | 2, 17, 31 |
| Août | 15, 30 |
| Septembre | 13, 28 |
| Octobre | 12, 27 |
| Novembre | 11, 25 |
| Décembre | 10, 24 |

Les dates sont dans `sFullMoonDates` (`src/battle_util.c`).

### Effets

| Sujet | Effet |
|---|---|
| Attaques Spectre et Ténèbres | x1,3 |
| Attaques Psy et Normal | x0,75 |
| Pouvoir Lunaire | x1,3 |
| Rayon Lune | soigne 2/3 des PV |
| Synthèse, Aurore | soignent 1/4 des PV |
| Lance-Soleil, Lame Solaire | puissance divisée par 2 |
| Puissance Cachée (y compris Zarbi) | échoue |
| Attaques de statut | ne ratent jamais, priorité -1 |
| Farceur | +1 et -1 s'annulent ; fonctionne sur les types Ténèbres |
| Morphéo | ne se transforme pas |

**Ball'Météo** : 100 de puissance, à la fois Spectre et Ténèbres (comme Flying Press). Les deux efficacités se multiplient : x4 sur Psy et Spectre, x0,25 sur Ténèbres, x0,5 sur Fée et Combat, aucun effet sur Normal. STAB si le lanceur est Spectre ou Ténèbres, compté une seule fois. Le x1,3 de la Pleine Lune compte aussi une seule fois.

### Astre Solaire, Astre Lunaire et Éclipse

| Talent | Porteur | Effets |
|---|---|---|
| Astre Solaire | Solaroc (remplace Lévitation) | Immunité Sol de Lévitation ; pose le soleil à l'entrée (5 tours, 8 avec Roche Chaude) |
| Astre Lunaire | Séléroc (remplace Lévitation) | Immunité Sol de Lévitation ; pose la Pleine Lune à l'entrée (5 tours) |

L'immunité Sol a les mêmes exceptions que Lévitation (Gravité, Brise Moule, Balle Fer…). Lévy et Tatia ont Solaroc Astre Solaire et Séléroc Astre Lunaire.

**Éclipse** (effet inclus dans les deux talents) :
- **En double** : si un porteur actif d'Astre Solaire et un porteur actif d'Astre Lunaire sont dans le même camp, leurs attaques Roche et Psy font x1,3. Le bonus s'arrête dès que l'un sort, est K.O. ou perd son talent.
- **En simple** : si un porteur de l'un des talents est remplacé directement par un porteur de l'autre (changement, Demi-Tour, changement forcé, mais pas après un K.O.), l'arrivant gagne +1 dans sa plus haute stat entre Attaque et Atq. Spé., sans les boosts. Égalité : Attaque.
- Air Lock et Ciel Gris n'annulent pas Éclipse. Suc Digestif et Gaz Inhibiteur suppriment l'immunité Sol et Éclipse.

### Capacités de Solaroc et Séléroc

| Pokémon | Capacités liées aux astres |
|---|---|
| Solaroc | Boutefeu et Aurore (niveau 1), Zénith (CT) |
| Séléroc | Pouvoir Lunaire, Rayon Lune, Pleine Lune et Lune Spectrale (niveau 1) |

**Lune Spectrale** : Rayon Spectral (signature de Lunala) à 80 de puissance. Spectre, spéciale, précision 100, 5 PP, ignore le talent de la cible.

### Admiration et Cœur Tendre (Lovdisc)

| Talent | Emplacement | Effets |
|---|---|---|
| Admiration | 2e talent de Lovdisc | Effet de Régé-Force (1/3 des PV max en quittant le terrain) ; en combat, Lovdisc utilise la stat de base de Mamanbo quand elle est plus haute que la sienne |
| Cœur Tendre | Talent caché de Lovdisc (remplace Hydratation) | Quand le porteur quitte le terrain vivant, son remplaçant direct récupère 25 % de ses PV max |

Glissade reste le 1er talent. Les stats de base de Lovdisc ne changent pas et il n'évolue pas.

**Admiration** :
- Attaque, Défense, Atq. Spé., Déf. Spé. et Vitesse : stat de base de Mamanbo lue dans ses données, si elle est plus haute. En pratique : Attaque 75 et Défense 80, le reste ne bouge pas. Les PV ne changent jamais. IV, EV, nature et niveau s'appliquent normalement.
- La partie stats ne marche que pour Lovdisc (pas s'il est transformé). Un autre Pokémon avec ce talent n'a que l'effet de Régé-Force.
- Si le talent est perdu ou supprimé (Suc Digestif, Échange, Gaz Inhibiteur…), les deux effets s'arrêtent.
- Les stats sont appliquées au calcul des dégâts et de la vitesse (`GetBattlerStatValue`). Les autres lectures de `gBattleMons` (Force Partage, Astuce Force, plus haute stat de Paléosynthèse…) voient encore les stats de Lovdisc.

**Cœur Tendre** :
- Marche avec un changement normal, Demi-Tour et un changement forcé (Hurlement, Projection). Pas si le porteur est K.O., ni à la fin du combat.
- Le soin a lieu à l'entrée, avant les dégâts des pièges (et après Vœu Soin). Si le remplaçant a tous ses PV, l'effet est perdu.
- En double, seul le remplaçant direct est soigné.

L'IA compte le soin d'Admiration comme celui de Régé-Force quand elle décide de changer, et pivote avec Cœur Tendre si le remplaçant a perdu au moins 25 % de ses PV.
