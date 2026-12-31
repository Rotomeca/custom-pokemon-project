# Pokémon Émeraude, Libégon Édition : document de conception

Base : pokeemerald-expansion, jeu en français.
Mécaniques présentes : Méga-Évolution, capacités Z, Dynamax/Gigamax, Téracristal.

## Sommaire

1. Règles de conception
2. Légendaires et fabuleux
3. Pokémon de Hoenn
4. Pokémon des autres régions
5. Attaques nouvelles ou modifiées
6. Objets
7. Stats modifiées
8. Le Voyageur
9. Quêtes et rencontres
10. Pokémon laissés d'origine
11. Plus tard
12. Écarts avec le code actuel
13. Champions et Ligue : corrections
14. **Liste des tâches**

---

## 1. Règles de conception

- Le **lore** passe en premier, l'équilibrage s'adapte à lui.
- **Dialogues : écrits par Tommy.** Les répliques de ce document sont seulement des pistes.
- **Un talent existant d'abord.** On n'en crée un nouveau que si rien ne colle.
- **Quêtes à étapes** : seulement pour des Pokémon qu'on n'a pas naturellement dans Émeraude, et cinq ou six au maximum.
- Les Pokémon ordinaires absents d'Émeraude apparaissent **dans les premières zones** ou dans le **labo secret** (voir « Pokémon Obscurs », section 9). Ailleurs, les Pokémon sauvages restent ceux d'Émeraude, sans Relicanth, Wailmer ni Wailord.

---

## 2. Légendaires et fabuleux

### Dialga Origine : Temporalité (nouveau)

- Aucun tour de charge ni de recharge, pour **tout le terrain** (alliés et adversaires).
- Hurle-Temps passe de 150 à 130, quel que soit le lanceur.
- L'effet s'arrête si Dialga quitte le terrain, tombe K.O. ou perd son talent.
- Vol, Tunnel et Revenant frappent tout de suite, sans tour d'invulnérabilité. Revenant perce toujours Abri.
- À l'arrivée de Dialga : une charge en cours part au tour du Pokémon, une recharge due est annulée.
- Herbe Pouvoir n'est pas consommée.
- L'IA doit savoir que ces attaques n'ont plus de contrepartie.
- Message : « Le temps se dérègle ! »

### Palkia Origine : Spatialité (nouveau)

- Lance Gravité à l'entrée, 5 tours.
- Message : « L'espace se comprime ! »

### Giratina Origine : Dimension X (nouveau)

- Lance Distorsion à l'entrée, 5 tours.
- Si Distorsion est déjà active, sa durée est **relancée**, pas annulée.
- Message : « Le monde se renverse ! »

### Necrozma (forme de base) : Vole-Lumière (nouveau)

- À l'entrée, supprime le soleil et se soigne de 25 % s'il était actif.
- Les deux fusions et Ultra-Necrozma gardent leurs talents.

### Kyurem (forme de base) : Coquille Vide (nouveau)

- À l'entrée, **une seule fois par combat** : l'adversaire perd 1 cran dans sa meilleure stat offensive, et Kyurem gagne x1,2 dans la même stat tant qu'il reste sur le terrain.
- En cas d'égalité : Attaque. En double : l'adversaire qui a la stat la plus haute.
- Si la baisse est bloquée (Corps Sain, par exemple), Kyurem ne gagne rien.
- Messages : « Kyurem cherche un idéal ! » (Attaque) ou « Kyurem cherche une vérité ! » (Atq. Spé).
- Kyurem Noir et Kyurem Blanc gardent leurs talents.

### Regigigas : Éveil du Colosse (nouveau, remplace Début Calme)

- Attaque et Vitesse divisées par 2 pendant 5 tours, moins 1 par Regi différent encore debout dans l'équipe.

| Regi debout | Tours nécessaires |
|---|---|
| 0 | 5 |
| 1 | 4 |
| 2 | 3 |
| 3 | 2 |
| 4 | 1 |
| 5 | 0 |

- On mémorise les **tours passés sur le terrain**, conservés entre les switchs.
- Le nombre de tours nécessaires est recalculé à chaque entrée.
- Une fois éveillé, il le reste tout le combat, même après un switch ou un Rappel.
- À l'éveil, il guérit son statut. Message : « Le colosse s'éveille ! »
- Les Regi en double ne comptent pas.

### Deoxys Normal : Mutation (nouveau)

Vérifier dans cet ordre :

| Priorité | Action | Forme | Moment |
|---|---|---|---|
| 1 | Abri et équivalents | Normale | Avant l'effet |
| 2 | Attaque prioritaire | Vitesse | Après avoir frappé |
| 3 | Statut sur l'ennemi | Vitesse | Après l'effet |
| 4 | Statut sur soi | Défense | Avant l'effet |
| 5 | Tout le reste | Attaque | Avant de frapper |

- Camp adverse (Picots, Piège de Roc) : Vitesse.
- Son propre camp (Mur Lumière, Protection) : Défense.
- Tout le terrain (météo, champs, Distorsion) : Défense.
- Garde sa forme d'un tour à l'autre, redevient Normal en sortant.
- S'il perd son talent, il reste bloqué dans sa forme actuelle.
- Les formes Attaque, Défense et Vitesse choisies hors combat gardent Pression.

### Meloetta

**Forme normale**

- Normal : Sérénité.
- Caché : **Virtuose** (nouveau). Attaque physique → Forme Danse. Attaque spéciale → Forme Chant. Statut → pas de changement.
- Avec Virtuose, Chant Antique met en Forme Chant et ne rebascule pas ensuite.
- Redevient Forme Chant en sortant du terrain.

**Forme « Gloire Passée »** (nouvelle)

- Type **Normal/Spectre** : immunisée à Normal, Combat et Spectre, faible seulement à Ténèbres.
- Stats : la plus basse de ses deux formes à chaque fois.

| PV | Atq | Déf | Atq. Spé | Déf. Spé | Vit | Total |
|---|---|---|---|---|---|---|
| 100 | 77 | 77 | 77 | 77 | 90 | 498 |

- Son **apparence dépend de son talent**.

| Emplacement | Talent | Apparence | Effet |
|---|---|---|---|
| Normal | Jambes Cassées (nouveau) | Danseuse blessée | En simple : sa propre Vitesse baisse de 2 crans à l'entrée. En double : -1 cran, et +1 Défense pour l'allié |
| Caché | Voix Cassée (nouveau) | Chanteuse muette | Toutes ses attaques sonores deviennent de type Combat, sans bonus de puissance |

- Le talent suit son emplacement au changement de forme : Jambes Cassées ↔ Sérénité, Voix Cassée ↔ Virtuose.
- Partenaire idéal : Giratina Origine, dont la Distorsion rend la baisse de Vitesse utile.

**Elle est donnée Obscure**

- La Meloetta reçue à Poivressel est en Gloire Passée **et** Obscure.
- La **Partition Oubliée ne fonctionne pas** sur une Meloetta Obscure : il faut d'abord la purifier.
- Elle suit toutes les règles des Obscurs, dont +50 % de Vitesse en combat, ce qui compense en partie Jambes Cassées.
- Attaque Obscure : **Rythme Noir**, un Brouhaha Obscur (section 9).
- Proposition : à la purification, elle retrouve **Chant Antique**.

### Darkrai

- Talent inchangé (Mauvais Rêve).
- Trou Noir passe à 80 de précision.

### Type:0

- Normal : Armurbaston.
- Caché : **Prototype** (nouveau). Sans type : ni STAB Normal, ni immunité Spectre, ni faiblesse Combat.
- À tester avec la Téracristallisation et les attaques qui changent le type (Détrempage).

### Silvallié

- Normal : Système Alpha.
- Caché : **Système Alpha+** (nouveau). Type selon la ROM, et -25 % de dégâts des Ultra-Chimères.
- Apprend Anti-Chimère à l'évolution.
- Un Type:0 Prototype donne un Silvallié Système Alpha+.

---

## 3. Pokémon de Hoenn

### Libégon classique

- **Rien ne change** : stats et talent d'origine (Lévitation, 80 en Atq. Spé). Vaut pour toute la lignée sauvage.
- N'apprend pas Esprit Dragon.

### Le Kraknoix aux yeux dorés

- Donné par le père du joueur au **niveau 5**. Il vient du **grand-père**, et le père le dit.
- **DO : « Pépé »**, avec un numéro d'identification différent de celui du joueur.
- **+50 % d'expérience** et surnom non modifiable, comme un Pokémon échangé.
- **Désobéissance activée** : il obéit jusqu'au niveau 10 sans badge, 30 avec 2 badges, 50 avec 4, 70 avec 6, et toujours avec 8. Le père doit prévenir le joueur en le donnant.
- **Forme à part**, gardée à chaque évolution. Ses petits sont des Kraknoix classiques.
- Les yeux dorés (autre palette) restent à chaque évolution : Vibraninf au niveau 35, Libégon au niveau 45.

- **Stats d'origine** pour les trois formes, sans aucun changement.

| Emplacement | Talent | Effet |
|---|---|---|
| Normal | **Yeux Dorés** (nouveau) | Attaque avec sa stat offensive la plus faible, dégâts x1,2. Ignore les boosts défensifs et les murs adverses |
| Caché | **Esprit du Désert** (nouveau) | Lévitation, tempête de sable à l'entrée et immunité à ses dégâts, conservée même après transformation |
| Par Esprit Dragon seulement | **Mystique** (nouveau) | Attaques physiques converties en spéciales, x1,25 sur les attaques converties seulement |

- **Mystique va toujours avec le type Dragon pur.** Ce n'est jamais un talent de départ, même pour Libégon.
- Yeux Dorés compare Attaque et Atq. Spé **sans les boosts**, mais les boosts de la stat utilisée comptent. L'attaque garde sa catégorie : Myria-Vagues vise toujours la Défense.
- Yeux Dorés ignore les **hausses** de Défense et de Déf. Spé de la cible. Les baisses comptent toujours.
- Yeux Dorés ignore les **murs** : Protection, Mur Lumière et Voile Aurore. Il ne les détruit pas : ils protègent encore des autres attaquants.
- Il n'ignore ni Abri, ni Clonage, ni l'esquive.
- Mystique n'a pas cet effet : Esprit Dragon fait donc gagner en puissance, mais perdre la vision des failles.
- Donné avec Yeux Dorés. Esprit du Désert demande un Patch Talent.

| Attaque | Type | Puissance | Rôle |
|---|---|---|---|
| Myria-Vagues | Sol | 90 | Touche les deux adversaires et les empêche de fuir |
| Esprit Dragon | Dragon | - | Montée en puissance |
| Toile Élek | Électrik | 55 | Touche les deux adversaires, -1 Vitesse |
| Crocs Givre | Glace | 65 | Contre les Dragon, Vol et Plante |

- La stat la plus faible est toujours l'Atq. Spé (45, 50 puis 80), celle qu'utilise aussi Mystique. Le gain d'Esprit Dragon est donc le même pour les trois formes :

| Par rapport à Yeux Dorés | 1re utilisation | 2e utilisation |
|---|---|---|
| Myria-Vagues | x1,04 (perd le STAB Sol) | x1,39 |
| Toile Élek | x1,25 | x1,67 |
| Crocs Givre | x1,56 | x2,08 |
| Vitesse | x1,5 | x2 |

### Mangriff et Séviper : Ennemis Jurés (nouveau, normal 2)

- Dégâts x1,5 contre le rival.
- Après un K.O. : +1 dans la meilleure stat offensive, +2 si c'est le rival.
- Leurs autres talents ne changent pas.

### Solaroc : Astre Solaire / Séléroc : Astre Lunaire (nouveaux, remplacent Lévitation)

- Les deux gardent l'immunité Sol.
- Solaroc : pose le soleil à l'entrée, 5 tours. Apprend Boutefeu.
- Séléroc : pose la **Pleine Lune** à l'entrée, 5 tours. Apprend Pouvoir Lunaire et Rayon Lune.
- **Éclipse, en double** : si les deux sont sur le terrain, attaques Roche et Psy x1,3.
- **Éclipse, en simple** : si l'un remplace directement l'autre, l'arrivant gagne +1 dans sa meilleure stat offensive.

### Lovdisc (n'évolue pas)

| Emplacement | Talent | Effet |
|---|---|---|
| Normal 1 | Glissade | Inchangé |
| Normal 2 | Admiration (nouveau) | À l'entrée, prend les stats de Mamanbo quand elles sont meilleures (Attaque 75, Défense 80) et gagne l'effet de Régé-Force. PV inchangés |
| Caché | Cœur Tendre (nouveau, remplace Hydratation) | En sortant vivant, son remplaçant récupère 25 % de ses PV max |

- Total sous Admiration : 400. S'il perd son talent, il perd les deux effets.
- Cœur Tendre marche aussi avec Demi-Tour et quand l'adversaire le force à sortir.

### Spinda : Pas Titubant (nouveau, remplace Tempo Perso)

- 30 % de chances d'esquiver une attaque, jamais deux fois de suite.
- Garde ses **stats d'origine** : 60 partout (total 360).
- A un objet à lui, la **Toupie** (section 6).
- Contestation reste son talent caché.
- À éviter chez les boss, l'esquive aléatoire étant frustrante.

### Absol : Présage (nouveau, normal 2)

- À l'entrée, révèle l'attaque adverse la plus dangereuse et la subit à moitié la première fois.
- La réduction est perdue s'il méga-évolue avant de l'avoir utilisée.

### Delcatty : Farceur (existant)

### Branette : Rancune Tenace (nouveau, remplace Fouille)

- x1,5 contre le dernier Pokémon qui l'a blessée **avec une attaque** (pas le poison, la météo ni les pièges).
- Reste valable même si l'un des deux change de place.
- S'efface si la cible tombe K.O. ou si un autre Pokémon la blesse.
- Méga-Branette garde Farceur.

### Munja : Garde Mystik ou Auréole

| Emplacement | Talent | Effet |
|---|---|---|
| Normal | Garde Mystik | Inchangé : seules les attaques super efficaces le touchent |
| Caché | **Auréole** (nouveau) | Ignore la **première attaque** reçue, quel que soit son type, une fois par combat. Immunisé à **tous les dégâts indirects** : météo, poison, brûlure, pièges |

- Auréole **ne contient plus** Garde Mystik : une fois utilisée, n'importe quelle attaque le met K.O.
- Garde Mystik : un mur permanent, si l'adversaire n'a pas la bonne attaque.
- Auréole : un tour garanti pour lancer Danse Lames, même sous le sable ou avec Piège de Roc.
- Contres d'Auréole : attaques multi-coups (le premier coup l'use, le deuxième le touche) et attaques prioritaires.

### Milobellus : Grâce Apaisante (nouveau, caché, remplace Joli Sourire)

- À l'entrée, remet à zéro les boosts et baisses de stats de **tous** les Pokémon sur le terrain, alliés compris.
- N'annule que les stats : une transformation (Esprit Dragon) reste en place.
- Porté par le **rival** (Brice ou Flora), voir section 13.

### Relicanth et Wailord, forme « Gardien » : Gardiens du Sceau (nouveau)

- +1 Défense et +1 Déf. Spé à l'entrée si un Regi est dans l'équipe.
- Relicanth, Wailmer et Wailord **n'existent plus à l'état sauvage** : le vieux gardien de Pacifiville est le seul moyen de les avoir.
- Les dresseurs peuvent toujours en avoir, avec leurs talents normaux.
- Les deux exemplaires du gardien sont une **forme à part**, avec ce seul talent.
- **Reproduction** : leurs petits sont des Relicanth et Wailmer de **forme de base**, avec les talents normaux. Le talent ne se transmet donc jamais, et Wailmer reste disponible pour le Pokédex.

**Leurs attaques** : celles de leur espèce, plus celles-ci. Relicanth est le mur de pierre, Wailord est la voix du temple.

| Relicanth Gardien | Niveau | Rôle |
|---|---|---|
| **Sceau Ancien** | 1 | Voir section 5 |
| Garde Large | 1 | Protège l'équipe des attaques de zone |
| Vif Roc | 1 | Priorité, pour compenser sa lenteur |
| Par Ici | 50 | Prend les coups à la place de son allié |
| Soin | 55 | Lui permet de tenir |
| Bouclier Royal | 60 | Le gardien de la porte |

| Wailord Gardien | Niveau | Rôle |
|---|---|---|
| **Sceau Ancien** | 1 | Voir section 5 |
| Fontaine de Vie | 1 | Se soigne et soigne son allié |
| Aria de l'Écume | 1 | Attaque Eau stable quand Giclédo faiblit |
| Vibra Soin | 50 | Soigne un allié |
| Requiem | 55 | Le chant qui scelle |
| Onde Originelle | 60 | L'océan d'avant les Regi |

- **Quand on les reçoit** : les deux connaissent déjà **Sceau Ancien**. Relicanth a Sceau Ancien, Fracass'Tête, Vif Roc et Garde Large. Wailord a Sceau Ancien, Giclédo, Aria de l'Écume et Fontaine de Vie.
- Ils sont donnés aux niveaux 45 et 46 : les attaques de niveau 1 passent par le Maître des Capacités.
- **Combo** : Garde Large de Relicanth doit aussi bloquer l'Aria de l'Écume de Wailord, qui le touche en neutre.

### Morphéo

- Garde Météo.
- Reçoit un objet unique, le **Baromètre** (voir section 6).

### Méga-Éoko : Carillon (nouveau)

- Effet de Lévitation + attaques sonores x1,3.
- Stats officielles conservées. Éoko de base ne change pas.

---

## 4. Pokémon des autres régions

| Pokémon | Talent | Emplacement | Détail |
|---|---|---|---|
| Zarbi | Alphabet Ancien (nouveau) | Caché, Lévitation en normal | Voir ci-dessous |
| Migalos | Filature (existant) | Remplace Insomnia | x2 sur un Pokémon qui vient d'entrer |
| Coxyclaque | Coloforce (existant) | Remplace Matinal | Coxy garde Matinal. Danse Lames à tester |
| Hexagel | Alerte Neige (existant) | Remplace Lévitation | Blizzard infaillible, Défense renforcée |
| Ceriflor | Don Floral (modifié) | Inchangé | Ajoute Atq. Spé x1,5 sous le soleil, pour lui et son allié, en plus des bonus d'origine |
| Ectoplasma | Lévitation (existant) | Normal 1, Corps Maudit en 2 | Méga-Ectoplasma garde Marque Ombre |
| Noctunoir | Passeur d'Âmes (nouveau) | Normal 2, en plus de Pression | Voir ci-dessous |
| Méga-Empiflor | Nectar Toxique (nouveau) | Talent de la méga | Voir ci-dessous |
| Osselait, Ossatueur | Souvenir d'une Mère (nouveau) | Caché, remplace Armurbaston | Voir ci-dessous |

**Alphabet Ancien** : Puissance Cachée passe de 60 à 120, a toujours le STAB et prend le type le plus efficace contre la cible. Ne regarde que les types, pas les talents adverses. En cas d'égalité : Psy.

**Passeur d'Âmes** : récupère 25 % de ses PV à chaque K.O. sur le terrain, allié ou ennemi, y compris quand il en est l'auteur. Plusieurs K.O. le même tour comptent chacun.

**Nectar Toxique** : les attaques Poison deviennent super efficaces (x2) sur l'Acier. Le second type compte toujours (x4 sur Katagami, x1 sur Exagide). Au contact, 10 % de chances d'empoisonner et 5 % d'empoisonner gravement.

**Souvenir d'une Mère** : une fois par combat, survit à une attaque fatale avec 1 PV et gagne +1 en Attaque. Marche quels que soient ses PV, mais pas contre les dégâts indirects, et une attaque multi-coups peut l'achever. L'Ossatueur d'Alola ne change pas.

### Queulorior du musée : Artiste (nouveau)

Forme à part, exemplaire unique, donné avec le **Ruban Artiste** et quatre Gribouille.
À **chaque entrée**, il reçoit un talent au hasard, qui agit aussitôt :

| Chance | Talent | Simple | Double | Message |
|---|---|---|---|---|
| 50 % | Tableau Neutre | +1 Déf **ou** Déf. Spé au hasard | +1 Déf **et** Déf. Spé | « Queulorior peint un joli tableau. » |
| 30 % | Tableau Raté | -1 Atq et Atq. Spé, +1 Vit | Pareil | « Oups… Queulorior a renversé sa peinture ! » |
| 10 % | Tableau Parfait | +1 Vit, Déf et Déf. Spé, sans malus | Pareil | « Un chef-d'œuvre ! » |
| 5 % | Défaitiste | Effet normal | Pareil | « Queulorior déchire sa toile… » |
| 5 % | Calque | Effet normal | Pareil | « Queulorior copie son voisin ! » |

Artiste ne peut être ni copié, ni échangé.

---

## 5. Attaques nouvelles ou modifiées

| Attaque | Pokémon | Type | Catégorie | Puissance | Précision | PP | Effet |
|---|---|---|---|---|---|---|---|
| **Anti-Chimère** (nouvelle) | Silvallié | Normal | Physique | 80 | 100 | 10 | Contre une Ultra-Chimère : puissance doublée, ignore résistances et immunités |
| **Esprit Dragon** (nouvelle) | Lignée aux yeux dorés | Dragon | Statut | - | - | 20 | +1 Atq. Spé et +1 Vitesse. Sans Mystique, transforme en plus le lanceur jusqu'à sa sortie : type Dragon pur et talent Mystique |
| **Sceau Ancien** (nouvelle) | Relicanth et Wailord Gardien | Roche | Statut | - | - | 5 (proposé) | +1 Déf et +1 Déf. Spé pour le lanceur et son allié. **Une seule fois par combat pour toute l'équipe**. Se cumule avec Gardiens du Sceau |
| **Coup du Voyageur** (nouvelle) | Les six cadeaux du combat 11 | Normal, devient le **premier type** du lanceur | Celle de sa meilleure stat offensive | Égale à celle de **la plus forte de ses autres attaques**, Coup Victoire compris (180) | 100 | 5 | Ignore les hausses de défenses et d'esquive de la cible, les murs, les abris et les clones |
| Ère Glaciaire | Kyurem | Glace | Spéciale | 65 → **80** | 95 | - | -1 Vitesse, et pose la **neige** 5 tours si elle touche |
| Hurle-Temps | Dialga | Dragon | Spéciale | 150 → **130** sous Temporalité | - | - | Sans recharge sous Temporalité |
| Trou Noir | Darkrai | Ténèbres | Statut | - | 50 → **80** | - | Inchangé |

### Nouvelle météo : Pleine Lune

- Dure 5 tours. Posée par **Séléroc** à l'entrée (Astre Lunaire) ou par l'attaque **Pleine Lune** (Fée, statut, 5 PP).
- 25 nuits par an, à dates fixes, les combats en extérieur se déroulent entièrement sous la Pleine Lune, sauf si la carte a déjà une météo.
- Puissance Cachée échoue, y compris celle de Zarbi.
- Attaques **Spectre et Ténèbres** : x1,3.
- Attaques **Psy et Normal** : x0,75.
- **Attaques lunaires** : Pouvoir Lunaire x1,3, Rayon Lune soigne 2/3 des PV.
- **Ball'Météo** : 100 de puissance, type **Spectre et Ténèbres à la fois**, sur le modèle de Flying Press (Combat et Vol).
  - Les deux efficacités se multiplient : x4 sur Psy et Spectre, x0,25 sur Ténèbres, x0,5 sur Fée et Combat, aucun effet sur Normal.
  - STAB si le lanceur a l'un des deux types, compté une seule fois. Le x1,3 de la Pleine Lune compte aussi une seule fois.
- **Attaques solaires** : Lance-Soleil affaibli, Synthèse et Aurore soignent 1/4 des PV.
- Farceur fonctionne sur les types Ténèbres.
- Attaques de **statut** : 100 % de précision, mais priorité baissée d'un cran. Avec Farceur, les deux effets s'annulent.
- Morphéo n'a pas de forme pour cette météo : il ne se transforme pas.

---

## 6. Objets

| Objet | Pour | Effet | Obtention |
|---|---|---|---|
| **Baromètre** | Morphéo | Transformé : Atq. Spé et Vitesse x1,5. La météo qu'il pose dure 8 tours. Aucune capacité ne peut le retirer (Sabotage, Larcin…) | Centre Météo, après la crise de Groudon et Kyogre, avec Morphéo dans l'équipe |
| **Lunettes de Pépé** | Lignée aux yeux dorés | Objet tenu. À sa première entrée, une fois par combat, le porteur lance Esprit Dragon tout seul : +1 Atq. Spé, +1 Vitesse, Dragon pur et Mystique | Battre le Voyageur au combat 10 (ou en revanche) avec Libégon doré encore debout |
| **Rotomeca Ball** (nouvelle) | Tous | Capture garantie, comme une Master Ball. Marche avec le Snatcheur | Tous les Pokémon donnés par le Voyageur sont dedans. **Une vide se trouve à Là-Bas**, posée par terre au fond de La Faille, près de Necrozma. Une deuxième est donnée après le combat 11 |
| **Shadow Ball** (nouvelle) | Pokémon Obscurs | Capture **x4** sur un Obscur, **x0,1** sur un Pokémon normal | Rare : 5 données par le professeur avec le Snatcheur, puis une par badge. Après la Ligue : **5000 Pokédollars l'unité**, vendue par un assistant du professeur, au labo |
| **Patch Talent** | Tous | Donne le talent caché | En jeu, lieu à choisir |
| **Toupie** | Spinda | Objet tenu. Attaque, Défense, Atq. Spé, Déf. Spé et Vitesse x1,5, **sauf une, tirée au hasard** à chaque entrée | Certains Spinda sauvages la portent (Route 113). Proposition : 5 % de chances |
| **Pierre Dimensionnelle** (affichée « Pierre Dimension ») | Pokémon à évolution impossible sur ce support | Fait évoluer à partir d'un certain niveau (règle ci-dessous) | Proposition : en vente à Nénucrique (le Voyageur n'en offre plus : Sepiatop évolue par niveau) |
| **999 pièces de Mordudor** | Mordudor | Le font évoluer en Gromago | **À chaque victoire contre la Ligue** : une Poké Ball par terre dans la chambre du joueur, avec une lettre la première fois |
| **Partition Oubliée** | Meloetta | Change entre Gloire Passée et Forme Chant. Réutilisable, hors combat. Sans effet sur une Meloetta Obscure | Ancien directeur de Poivressel, contre un Pokémon au Ruban Artiste |

**Pierre Dimensionnelle, règle de niveau**

| Cas | Niveau requis, avec la pierre | Exemples |
|---|---|---|
| L'évolution a déjà un niveau + une condition impossible | Ce niveau | Sepiatop 30, Dofin 38 |
| Aucun niveau, Pokémon de base | 30 | Onix, Insécateur, Porygon, Carabing, Escargaume, Brocélôme, Pitrouille |
| Aucun niveau, Pokémon déjà évolué une fois | 45 | Kadabra, Machopeur, Gravalanch, Spectrum, Têtarte, Hypocéan, Rhinoféros, Magmar, Élektek, Téraclope, Porygon2 |

- Un bébé compte comme Pokémon de base : Magmar et Élektek sont donc déjà évolués une fois.
- **La pierre seule suffit**, même quand l'évolution d'origine demandait un objet tenu (Onix, Insécateur, Porygon, Téraclope…). Seule exception : Coquiperl.
- **Coquiperl** : niveau 30, doit **tenir son objet d'origine** quand on utilise la pierre. Dent Océan → Serpang, Écaille Océan → Rosabyss. L'objet tenu est consommé avec la pierre. Sans l'un des deux, la pierre n'a aucun effet et n'est pas consommée.
- La liste complète est à établir selon ce que gère le moteur.
- **Meltan** n'est pas concerné : c'est le Voyageur qui le fait évoluer.
- **Mordudor** n'est pas concerné : il évolue en Gromago avec les 999 pièces, données à chaque victoire contre la Ligue.

**Anciens objets d'évolution**

Ils ne servent plus à évoluer. Tenus, ils renforcent un type : **x1,2** pour n'importe qui, **x1,3** pour le Pokémon qu'ils faisaient évoluer.

| Objet | Type | x1,3 pour |
|---|---|---|
| Peau Métal | Acier | Steelix, Cizayox |
| Écaille Draco | Dragon | Hyporoi |
| Électiriseur | Électrik | Élekable |
| Magmariseur | Feu | Maganon |
| Tissu Fauche | Spectre | Noctunoir |
| Protecteur | Roche | Rhinastoc |
| Améliorator | Normal | Porygon2 |
| CD Douteux | Normal | Porygon-Z (à surveiller, avec Adaptabilité) |
| Sachet Senteur | Fée | Cocotine |
| Chantibonbon | Fée | Cupcanaille |
| Bel'Écaille | Eau | Milobellus |

- **Roche Royale** : garde son effet (peut apeurer).
- **Dent Océan** et **Écaille Océan** : gardent leur effet sur Coquiperl, plus x1,3 sur l'Eau pour Serpang (Dent) et Rosabyss (Écaille). Pas de bonus pour les autres.

---

## 7. Stats modifiées

| Pokémon | Changement | Total |
|---|---|---|
| Mangriff | Atq 115 → 125, Vit 90 → 110, Atq. Spé 60 → 40 | 458 → 468 |
| Séviper | Atq et Atq. Spé 100 → 110, Déf et Déf. Spé 60 → 63, Vit 65 → 70 | 458 → 489 |
| Kecleon | Atq 90 → 95, Vit 40 → 35 | 440 |
| Morphéo, Soleil | 70 / 60 / 65 / 75 / 75 / 75 | 420 |
| Morphéo, Pluie | 70 / 60 / 75 / 75 / 65 / 75 | 420 |
| Morphéo, Neige | 70 / 50 / 75 / 70 / 75 / 75 | 415 |
| Solaroc | Atq 95 → 115, Vit 70 → 80 | 460 → 490 |
| Séléroc | Atq. Spé 95 → 115, Vit 70 → 80 | 460 → 490 |
| Lovdisc | Aucun changement hors Admiration | 330 (400 avec le talent) |
| Méga-Empiflor (déjà dans le code) | 80 / 97 / 95 / 160 / 85 / 71 | 588 |

Méga-Empiflor : ordre PV / Atq / Déf / Atq. Spé / Déf. Spé / Vit.

---

## 8. Le Voyageur

### Principe

- **11 combats** : un après chaque arène (8), un devant la Ligue, un super-boss après la Ligue, et un dernier à Là-Bas, une fois **tous les Obscurs purifiés**.
- **Toujours en double**, toujours **6 Pokémon**, toujours un peu plus relevé que l'arène.
- À chaque combat, il joue le Pokémon qu'il va donner. Exception au combat 9 : Manaphy prend cette place, puisque Terapagos fait déjà partie de l'équipe.
- Il se trouve à la sortie de la ville, soigne l'équipe avant le combat, et une défaite ne bloque pas l'histoire.

### Composition

- **Quatre fidèles** : lignée de Monorpale, Terapagos, Meltan, lignée de Chétiflor.
- **Exception, le combat 11** : une équipe entièrement différente, sans les fidèles.
- **Un invité** : semi-légendaire, Ultra-Chimère ou Paradoxe.
- **Le cadeau** du combat.

### Cadeaux et invités

Tous les Pokémon donnés sont dans une **Rotomeca Ball** et portent le **Ruban Voyageur**.

**Ruban Voyageur**

- Porté **seulement** par les Pokémon que le Voyageur a donnés. Impossible à obtenir autrement.
- Ces Pokémon **brillent à leur entrée en combat**, comme ceux de N : un peu comme un chromatique, mais avec un éclat différent, et sans changer de couleurs.
- Le ruban reste après l'évolution. Les petits ne l'ont pas.
- **Couleur : doré**, comme les yeux du Kraknoix de Pépé.
- **L'équipe du Voyageur** a le même éclat pendant ses combats.
- Le Meltan chromatique du combat 10 a les deux éclats : **chromatique d'abord**, puis celui du ruban.

| Combat | Après | As du champion | Cadeau | Invité |
|---|---|---|---|---|
| 1 | Roxanne | 15 | Sepiatop | Wushours |
| 2 | Bastien | 19 | Zarbi (Alphabet Ancien) | Vémini |
| 3 | Voltère | 24 | Phione | Hurle-Queue |
| 4 | Adriane | 29 | Hexagel | Créhelf |
| 5 | Norman | 31 | Type:0 (Armurbaston) | Zéroïd |
| 6 | Alizée | 33 | Zorua de Hisui | Fort-Ivoire |
| 7 | Lévy et Tatia | 42 | Cosmog | Pierroteknik |
| 8 | Juan | 46 | Type:0 (Prototype) | Katagami |
| 9 | Devant la Ligue | - | **Terapagos** (il joue Manaphy) | Rugit-Lune |
| 10 | Après la Ligue | - | **Meltan shiny** | Garde-de-Fer |
| 11 | À Là-Bas, tous les Obscurs purifiés | - | **Six Pokémon et une Rotomeca Ball** | - |

### Évolution des fidèles

| | 1-2 | 3-4 | 5-6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|
| Épée | Monorpale | Monorpale | Monorpale | Dimoclès | Exagide | Exagide | Exagide |
| Terapagos | Normale | Normale | Téracristal | Téracristal | Téracristal | Stellaire | Parti |
| Meltan | Meltan | Meltan | Meltan | Meltan | Meltan | Melmetal | Melmetal |
| Plante | Chétiflor | Boustiflor | Empiflor | Empiflor | Empiflor | Empiflor | Empiflor |

### Mécaniques

- **Empiflor méga-évolue** à chaque combat dès qu'il est Empiflor (combats 5 à 10).
- **Melmetal est toujours Gigamax** (combats 9 et 10).
- Aux combats 9, 10 et 11, il utilise **toutes les mécaniques**, une par Pokémon :

| Mécanique | Combat 9 | Combat 10 | Combat 11 |
|---|---|---|---|
| Méga | Empiflor | Empiflor | Nigirigon, après le K.O. d'Oyacata |
| Gigamax | Melmetal | Melmetal | Charmilly |
| Téracristal | Terapagos Stellaire | Hoopa Déchaîné, Téra Poison | Météno, Téra Dragon |
| Capacité Z | Exagide, cristal Combat (Lame Sainte, 175) | Exagide, cristal Combat (Lame Sainte, 175) | Deusolourdo, cristal Normal (Hyperceuse) |

Ordre, aux combats 9 et 10 : Méga dès l'entrée, Z au premier K.O. possible, Gigamax en milieu de combat, Téracristal en dernier.

### Équipes

Les Pokémon sont listés dans leur ordre d'entrée : les deux premiers ouvrent le combat. Les EV suivent la progression des champions, avec des IV un peu plus hauts.

**Combat 1, après Roxanne** (IV 10)

**Stratégie :** Chétiflor et Sepiatop endorment, Wushours frappe. Contestation protège Sepiatop des baisses de stats.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Chétiflor | 14 | Baie Oran | Chlorophylle | Modeste | 0 | Fouet Lianes, Acide, Poudre Dodo, Ligotage |
| Sepiatop | 14 | - | Contestation | Rigide | 0 | Rafale Psy, Picpic, Hypnose, Abri |
| Wushours | 14 | - | Attention | Rigide | 0 | Éclate-Roc, Aéropique, Puissance, Grimace |
| Monorpale | 14 | - | Annule Garde | Rigide | 0 | Taillade, Ombre Portée, Charge, Strido-Son |
| Meltan | 14 | - | Magnépiège | Modeste | 0 | Éclair, Coup d'Boule, Armure, Cage Éclair |
| Terapagos | 16 | Baie Sitrus | Début simple | Modeste | 0 | Tour Rapide, Pouvoir Antique, Repli, Abri |

**Combat 2, après Bastien** (IV 14)

**Stratégie :** Vémini fait Coup d'Main sur la Puissance Cachée de Zarbi, qui prend toujours le bon type.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Vémini | 18 | Baie Oran | Boost Chimère | Timide | 40 Vit / 40 Att Spé | Choc Venin, Picpic, Toxik, Coup d'Main |
| Zarbi | 18 | Ceinture Force | Alphabet Ancien | Modeste | 40 Att Spé / 40 Vit | Puissance Cachée |
| Chétiflor | 18 | - | Chlorophylle | Modeste | 40 Att Spé / 40 PV | Tranch'Herbe, Acide, Poudre Dodo, Para-Spore |
| Monorpale | 18 | - | Annule Garde | Rigide | 40 Att / 40 PV | Aéropique, Ombre Portée, Taillade, Danse Lames |
| Meltan | 18 | - | Magnépiège | Modeste | 40 Att Spé / 40 PV | Éclair, Coup d'Boule, Acidarmure, Cage Éclair |
| Terapagos | 20 | Baie Sitrus | Début simple | Modeste | 40 Att Spé / 40 PV | Tour Rapide, Pouvoir Antique, Coup d'Boule, Abri |

**Combat 3, après Voltère** (IV 17)

**Stratégie :** Phione amène la pluie : Hydratation le réveille après chaque Repos. Hurle-Queue soigne et paralyse.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Phione | 24 | Roche Humide | Hydratation | Calme | 64 PV / 64 Déf Spé | Danse Pluie, Vibraqua, Repos, Abri |
| Hurle-Queue | 24 | Énergie Booster | Paléosynthèse | Calme | 64 PV / 64 Déf Spé | Voix Enjôleuse, Cage Éclair, Vœu, Abri |
| Boustiflor | 24 | Évoluroc | Chlorophylle | Modeste | 64 PV / 64 Att Spé | Tranch'Herbe, Acide, Poudre Dodo, Coup Bas |
| Monorpale | 24 | - | Annule Garde | Rigide | 64 Att / 64 PV | Tête de Fer, Ombre Portée, Aéropique, Danse Lames |
| Meltan | 24 | - | Magnépiège | Modeste | 64 Att Spé / 64 PV | Luminocanon, Cage Éclair, Acidarmure, Abri |
| Terapagos | 26 | Baie Sitrus | Début simple | Modeste | 64 Att Spé / 64 PV | Triplattaque, Pouvoir Antique, Tour Rapide, Abri |

**Combat 4, après Adriane** (IV 20)

**Stratégie :** Hexagel pose la neige : Blizzard ne rate plus et touche les deux adversaires. Créhelf monte les murs et fait bâiller.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Hexagel | 29 | Baie Sitrus | Alerte Neige | Timide | 100 Att Spé / 100 Vit | Blizzard, Lyophilisation, Soin, Abri |
| Créhelf | 29 | Lumargile | Lévitation | Assuré | 100 PV / 100 Déf | Psyko, Bâillement, Protection, Mur Lumière |
| Boustiflor | 29 | Évoluroc | Chlorophylle | Modeste | 100 PV / 100 Att Spé | Giga-Sangsue, Bomb-Beurk, Poudre Dodo, Abri |
| Monorpale | 29 | Évoluroc | Annule Garde | Rigide | 100 Att / 100 PV | Tête de Fer, Ombre Portée, Lame Sainte, Danse Lames |
| Meltan | 29 | - | Magnépiège | Modeste | 100 Att Spé / 100 PV | Luminocanon, Cage Éclair, Acidarmure, Abri |
| Terapagos | 31 | Restes | Début simple | Modeste | 100 Att Spé / 100 PV | Triplattaque, Telluriforce, Plénitude, Abri |

**Combat 5, après Norman** (IV 23)

**Stratégie :** Bombe Acide baisse la Déf. Spé, Méga-Empiflor achève, même les types Acier. Terapagos passe en Téracristal dès son entrée.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Zéroïd | 31 | Ceinture Force | Boost Chimère | Timide | 128 Att Spé / 124 Vit | Rayon Gemme, Choc Venin, Bombe Acide, Abri |
| Empiflor *(Méga)* | 31 | Empiflorite | Chlorophylle | Modeste | 128 Att Spé / 124 Vit | Bomb-Beurk, Éco-Sphère, Poudre Dodo, Abri |
| Type:0 | 31 | Évoluroc | Armurbaston | Rigide | 128 PV / 124 Att | Éclate Griffe, Tête de Fer, Éboulement, Abri |
| Monorpale | 31 | - | Annule Garde | Rigide | 128 Att / 124 PV | Tête de Fer, Ombre Portée, Lame Sainte, Danse Lames |
| Meltan | 31 | - | Magnépiège | Modeste | 128 PV / 124 Att Spé | Luminocanon, Cage Éclair, Acidarmure, Abri |
| Terapagos | 33 | Restes | Tera Shift | Modeste | 128 Att Spé / 124 PV | Triplattaque, Telluriforce, Plénitude, Abri |

**Combat 6, après Alizée** (IV 26)

**Stratégie :** Terapagos est placé en dernier, donc Zorua entre déguisé en Terapagos. Provoc et Aboiement cassent les plans adverses.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Zorua de Hisui | 33 | Ceinture Force | Illusion | Timide | 180 Att Spé / 180 Vit | Cœur de Rancœur, Aboiement, Provoc, Abri |
| Fort-Ivoire | 33 | Énergie Booster | Paléosynthèse | Rigide | 180 Att / 180 PV | Trépignement, Casse-Brique, Éboulement, Abri |
| Empiflor *(Méga)* | 33 | Empiflorite | Chlorophylle | Modeste | 180 Att Spé / 180 Vit | Bomb-Beurk, Éco-Sphère, Poudre Dodo, Abri |
| Monorpale | 33 | Évoluroc | Annule Garde | Rigide | 180 Att / 180 PV | Tête de Fer, Ombre Portée, Lame Sainte, Danse Lames |
| Meltan | 33 | - | Magnépiège | Modeste | 180 PV / 180 Att Spé | Luminocanon, Cage Éclair, Acidarmure, Abri |
| Terapagos | 35 | Restes | Tera Shift | Modeste | 180 Att Spé / 180 PV | Triplattaque, Telluriforce, Vibrobscur, Abri |

**Combat 7, après Lévy et Tatia** (IV 29)

**Stratégie :** Cosmog ne sert à rien, et c'est voulu. Pierroteknik doit compenser et monte à chaque K.O.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Cosmog | 40 | - | Inconscient | Assuré | 0 | Trempette, Téléport |
| Pierroteknik | 42 | Ceinture Force | Boost Chimère | Timide | 220 Att Spé / 220 Vit | Lance-Flammes, Ball'Ombre, Plénitude, Abri |
| Empiflor *(Méga)* | 42 | Empiflorite | Chlorophylle | Modeste | 220 Att Spé / 220 Vit | Bomb-Beurk, Éco-Sphère, Poudre Dodo, Abri |
| Dimoclès | 42 | Évoluroc | Annule Garde | Rigide | 220 Att / 220 PV | Tête de Fer, Griffe Ombre, Lame Sainte, Danse Lames |
| Meltan | 42 | Baie Sitrus | Magnépiège | Modeste | 220 PV / 220 Att Spé | Luminocanon, Cage Éclair, Acidarmure, Abri |
| Terapagos | 44 | Restes | Tera Shift | Modeste | 220 Att Spé / 220 PV | Triplattaque, Telluriforce, Vibrobscur, Abri |

**Combat 8, après Juan** (IV 31)

**Stratégie :** Cage Éclair ralentit, Katagami passe devant tout le monde et monte en Attaque à chaque K.O.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Meltan | 46 | Baie Sitrus | Magnépiège | Calme | 252 PV / 252 Déf Spé | Luminocanon, Cage Éclair, Acidarmure, Abri |
| Katagami | 46 | Ceinture Force | Boost Chimère | Jovial | 252 Att / 252 Vit | Lame Feuille, Lame Sainte, Estocorne, Détection |
| Empiflor *(Méga)* | 46 | Empiflorite | Chlorophylle | Modeste | 252 Att Spé / 252 Vit | Bomb-Beurk, Éco-Sphère, Poudre Dodo, Abri |
| Exagide | 46 | Restes | Déclic Tactique | Brave | 252 PV / 252 Att | Tête de Fer, Ombre Portée, Lame Sainte, Bouclier Royal |
| Type:0 | 46 | Évoluroc | Prototype | Rigide | 252 PV / 252 Att | Griffe Ombre, Plaie-Croix, Éboulement, Abri |
| Terapagos | 48 | Orbe Vie | Tera Shift | Modeste | 252 Att Spé / 252 PV | Triplattaque, Telluriforce, Vibrobscur, Abri |

**Combat 9, devant la Ligue** (IV 31)

**Stratégie, en deux temps :**

1. **Table normale** : Manaphy amène la pluie, qui affaiblit le Feu et passe Ball'Météo en Eau (100). Exagide et Melmetal tiennent.
2. **Table inversée** : Rugit-Lune lance Vent Arrière, puis Terapagos passe en forme Stellaire et **Teratype** retourne la table des types.

- Rugit-Lune est le partenaire idéal : la Fée et l'Acier, qui le bloquent d'habitude, deviennent faibles à ses attaques Dragon, et la Fée ne lui fait presque plus rien (x0,25).
- Exagide et Melmetal doivent sortir **avant** : sous Teratype, l'Acier devient très fragile (attaque Normal x4 sur Exagide).
- **Contre** : garder pour la fin un Pokémon dont le type est d'habitude mauvais en défense. La Glace, par exemple, n'a plus qu'une seule faiblesse : elle-même.
- Terapagos sort toujours en dernier.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Manaphy | 48 | Roche Humide | Hydratation | Calme | 252 PV / 252 Att Spé | Danse Pluie, Ébullition, Laser Glace, Abri |
| Empiflor *(Méga)* | 48 | Empiflorite | Chlorophylle | Modeste | 252 Att Spé / 252 Vit | Bomb-Beurk, Éco-Sphère, Ball'Météo, Abri |
| Exagide *(Z)* | 48 | Combazélite | Déclic Tactique | Brave | 252 PV / 252 Att | Tête de Fer, Ombre Portée, Lame Sainte, Bouclier Royal |
| Melmetal *(Gigamax)* | 48 | Restes | Poing de Fer | Brave | 252 PV / 252 Att | Écrous d'Poing, Poing Éclair, Éboulement, Abri |
| Rugit-Lune | 48 | Énergie Booster | Paléosynthèse | Jovial | 252 Att / 252 Vit | Sabotage, Draco-Griffe, Vent Arrière, Abri |
| Terapagos *(Téra Stellaire)* | 50 | Orbe Vie | Tera Shift | Modeste | 252 Att Spé / 252 PV | Pluie Térast, Telluriforce, Vibrobscur, Abri |

**Combat 10, super-boss après la Ligue** (IV 31)

**Stratégie :** Garde Large d'Exagide bloque les attaques de zone pendant que Manaphy lance Lumiqueue. La pluie protège du Feu. Hoopa sort toujours en dernier et passe en Téra Poison dès son entrée.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Exagide *(Z)* | 100 | Combazélite | Déclic Tactique | Brave | 252 PV / 252 Att / 4 Déf Spé | Tête de Fer, Garde Large, Lame Sainte, Bouclier Royal |
| Manaphy | 100 | Baie Sitrus | Hydratation | Timide | 252 Att Spé / 252 Vit / 4 PV | Lumiqueue, Ébullition, Danse Pluie, Abri |
| Empiflor *(Méga)* | 100 | Empiflorite | Chlorophylle | Modeste | 252 Att Spé / 252 Vit / 4 PV | Bomb-Beurk, Éco-Sphère, Ball'Météo, Abri |
| Garde-de-Fer | 100 | Énergie Booster | Charge Quantique | Naïf | 252 Att / 252 Vit / 4 Att Spé | Close Combat, Pouvoir Lunaire, Sabotage, Abri |
| Melmetal *(Gigamax)* | 100 | Restes | Poing de Fer | Brave | 252 PV / 252 Att / 4 Déf Spé | Écrous d'Poing, Éboulement, Poing Glace, Abri |
| Hoopa Déchaîné *(Téra Poison)* | 100 | Orbe Vie | Magicien | Naïf | 252 Att / 252 Vit / 4 Att Spé | Furie Dimension, Psyko, Détricanon, Abri |

**Combat 11, à Là-Bas, une fois tous les Pokémon Obscurs purifiés** (IV 31)

**Stratégie (proposée) :** Théffroyable attire les coups avec Poudre Fureur pendant que Météno lance Exuviation. Charmilly renforce un allié avec Nappage, qui donne +2 Att et +2 Atq. Spé. **Oyacata et Nigirigon sortent ensemble, en dernier** : Nigirigon entre dans sa bouche (Commandant), et Oyacata gagne +2 dans toutes ses stats.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Théffroyable Forme Exceptionnelle | 100 | Herbe Mental | Aux Petits Soins | Calme | 252 PV / 252 Déf / 4 Déf Spé | Mortier Matcha, Poudre Fureur, Fontaine de Vie, Abri |
| Météno *(Téra Dragon)* | 100 | Herbe Blanche | Bouclier-Carcan | Rigide | 252 Att / 252 Vit / 4 PV | Exuviation, Acrobatie, Téra Explosion, Abri |
| Charmilly *(Gigamax)* | 100 | Baie Sitrus | Gluco-Voile | Modeste | 252 PV / 252 Att Spé / 4 Déf Spé | Éclat Magique, Nappage, Feu Ensorcelé, Abri |
| Deusolourdo Forme Triple *(Z)* | 100 | Normazélite | Sérénité | Rigide | 252 PV / 252 Att / 4 Déf Spé | Hyperceuse, Éboulement, Regard Médusant, Abri |
| Oyacata | 100 | Restes | Inconscient | Rigide | 252 PV / 252 Att / 4 Déf Spé | Aquatacle, Tacle Lourd, Séisme, Abri |
| Nigirigon *(Méga)* | 100 | Nigirigonite | Commandant | Modeste | 252 Att Spé / 252 Vit / 4 PV | Ocroupi, Draco-Choc, Vent Glace, Abri |

- **Méga-Nigirigon seulement quand Oyacata est K.O.** : il ressort de sa bouche, puis méga-évolue. Son talent devient Lavabo.
- L'équipe, les mécaniques et les niveaux sont de Tommy. Objets, talents, natures, EV et attaques sont proposés, comme la capacité Z de Deusolourdo.

**Récompenses, une seule fois** (dans des Rotomeca Balls, avec le Ruban Voyageur)

- Une **Rotomeca Ball** vide
- **Poltchageist Forme Onéreuse**, niv. 5, qui tient un **Bol Exceptionnel** pour évoluer
- **Deusolourdo Forme Triple**, niv. 5
- **Nigirigon**, niv. 5, une de ses trois formes au hasard, avec la **Nigirigonite**
- **Oyacata**, niv. 5
- **Crèmy**, niv. 5, avec le **gène Gigamax**
- **Météno**, niv. 5, Téra **Dragon**

Tous les autres ont le type Téra **Stellaire**.

Les six connaissent **Coup Victoire** et **Coup du Voyageur** (section 5). C'est voulu très fort : c'est la récompense ultime. Le Voyageur, lui, n'utilise **pas** Coup du Voyageur. Météno téracristallisé le lance en type Dragon.

### Le rival du grand-père (fil rouge de la Libégon Édition)

Le grand-père du joueur a défié le Voyageur toute sa vie, sans jamais gagner. Le joueur reprend ce duel avec le même Kraknoix. L'histoire d'Émeraude ne change pas : ce sont seulement des répliques.

| Combat | Réplique |
|---|---|
| 1 | « Ces yeux dorés… Je connais ce Kraknoix. » Il donne aussi le premier indice sur les Pokémon Obscurs (section 13, Rival) |
| 5 | « Ton grand-père m'a défié toute sa vie. Il n'a jamais gagné. » |
| 8 | « Esprit Dragon… C'est lui qui lui a appris. Il n'a jamais pu le voir déployer ses ailes. » |
| 9 | « Terapagos, je ne le lui avais jamais confié. » |
| 10 | « Voilà. Il peut être fier de vous deux. » |

- Le Voyageur **n'a pas vieilli** depuis l'époque du grand-père. Hoopa l'explique au combat 10.
- Prévoir une variante de chaque réplique si ce Pokémon n'est pas dans l'équipe.
- Écran titre : Libégon à la place de Rayquaza.

### Mise en scène

- Il a donné Terapagos avant la Ligue : son absence au combat 10 doit se sentir.
- Avant le combat 10 : « Reviens quand tu seras prêt. Vraiment prêt. »
- À l'arrivée de Hoopa, un anneau s'ouvre : « Tu voulais savoir comment je voyage ? » On comprend d'où venaient tous ses invités.
- Hoopa n'est **pas** donné au joueur.

### Après le super-boss

- Il donne un **Meltan shiny**, une seule fois. En cas de défaite, on peut réessayer sans limite.
- Si on revient avec un **Meltan** dans l'équipe, c'est **lui qui le fait évoluer** en Melmetal. Condition proposée : bonheur élevé. « Il te fait confiance, maintenant. Regarde bien. »
- Une revanche par jour, avec un invité différent.

**Les Lunettes de Pépé** (récompense spéciale)

- Condition : Libégon doré dans l'équipe **et encore debout** à la fin du combat 10. Obtenues une seule fois.
- « Il m'avait dit : garde-les, je les reprendrai le jour où je gagnerai. Alors… elles sont à toi. »
- Condition non remplie : seulement le Meltan shiny, avec un indice : « Dommage. J'aurais aimé que ce soit lui qui gagne. » On peut retenter lors des revanches.

- Lieu : Éternara, devant la Ligue.

### Équilibrage

- Faiblesse principale de l'équipe : le **Feu**, sauf sous la pluie.
- Meilleurs contres à Méga-Empiflor : le type **Poison** (Nostenfer, Tentacruel), puis Feu, Vol, Glace et Psy.
- Empiflor ne doit **jamais** avoir Cradovague : elle touche l'allié et serait super efficace sur ses propres types Acier.
- Melmetal ne doit pas avoir Séisme, pour la même raison (Exagide à côté).
- Poudre Dodo revient souvent : la remplacer par Para-Spore dans certains combats si c'est frustrant.

---

## 9. Quêtes et rencontres

### Meloetta, Gloire Passée

1. **Poivressel.** L'ancienne salle de concours a fermé, remplacée par la Tente de Combat. L'ancien directeur confie Meloetta en Gloire Passée, talent Jambes Cassées, vers le niveau 20 à 25. Elle ne remontera sur scène que devant un vrai artiste.
   - Si le joueur n'est **pas encore allé au labo**, on lui indique explicitement d'aller y voir le nouveau professeur, à **Bourg-en-Vol**. S'il y est déjà allé, pas d'indication. (Il a toujours le Snatcheur à ce moment-là.)
2. **Nénucrique, voie normale.** Gagner les concours jusqu'au rang Master et obtenir le Ruban Artiste.
3. **Nénucrique, raccourci caché.** Trouver le Queulorior du musée, qui a déjà le ruban. Indices : un tableau à la peinture fraîche, des traces de pas colorées, un visiteur qui se plaint qu'un tableau change chaque jour.
4. **Retour à Poivressel.** Avec Meloetta et un Pokémon au ruban, le directeur donne la Partition Oubliée.
5. **Purification.** Meloetta étant Obscure, il faut la faire purifier par Célébi, au labo, avant de pouvoir utiliser la Partition. Elle peut l'être avant ou après avoir obtenu la Partition.

Le jeu doit vérifier le **ruban**, pas l'espèce. Queulorior ne se donne qu'une fois.

### Regigigas (après la Ligue)

1. Capturer Regirock, Regice et Registeel, comme dans le jeu d'origine.
2. **Après la Ligue**, revenir dans la salle en braille avec les trois dans l'équipe : une porte s'ouvre.
3. Regigigas, niveau 70. Sans Regi avec lui, il met 5 tours à s'éveiller : un compte à rebours pour le joueur.

### Regieleki et Regidrago

- Une quatrième ruine, ouverte **après la Ligue**. Les deux sont capturables.

### Le vieux gardien de Pacifiville

- Il faut le **battre** pour recevoir Relicanth et Wailord. Combat **toujours en double**.
- Moment conseillé : après la 7e arène (Lévy et Tatia), quand Plongée ouvre l'accès à la salle scellée.
- Thème : des Pokémon anciens et lents, tous de Hoenn, sous **Distorsion**.

| Pokémon | Niv. | Objet | Attaques |
|---|---|---|---|
| Kaorine | 44 | Herbe Mental | Distorsion, Telluriforce, Psyko, Abri |
| Téraclope | 44 | Évoluroc | Distorsion, Coup d'Main, Feu Follet, Ténèbres |
| Vacilys (Lavabo) | 44 | Restes | Giga-Sangsue, Pouvoir Antique, Vampigraine, Soin |
| Armaldo | 44 | Baie Sitrus | Éboulement, Plaie-Croix, Aqua-Jet, Abri |
| **Relicanth** | 45 | Baie Ratam (réduit Plante) | Fracass'Tête, Cascade, Bâillement, Abri |
| **Wailord** | 46 | Eau Mystique | Giclédo, Ébullition, Laser Glace, Abri |

- **Entrée** : Kaorine et Téraclope. Wailord et Relicanth sortent en dernier.
- **Plan** : Distorsion, puis Coup d'Main sur Giclédo (150, soit 225), qui touche les deux adversaires.
- **Contres** : Provoc sur Téraclope (Herbe Mental en protège Kaorine une fois), type Plante, ses propres Pokémon lents, ou blesser Wailord, car Giclédo faiblit avec ses PV.
- **IA** : ne jamais relancer Distorsion si elle est active, la capacité l'annulerait.
- **Gardiens du Sceau** reste inactif pendant ce combat, faute de Regi dans son équipe. « Ils montent la garde depuis toujours, sans avoir jamais vu ce qu'ils protègent. »
- En cas de défaite, on peut réessayer. Relicanth et Wailord sont donnés une seule fois, dans leur forme Gardien.
- Il devient un **passage obligé** pour les Regi, puisque la salle scellée exige ces deux Pokémon.
- **Si le joueur les a relâchés** : retrouver le gardien, qui donne un **œuf de Relicanth et un œuf de Wailmer**, en forme de base. La forme Gardien, elle, est perdue pour de bon.
- La salle scellée vérifie l'**espèce**, pas la forme : les Pokémon issus des œufs l'ouvrent aussi, une fois Wailmer évolué en Wailord (niveau 40).
- Condition des œufs : n'avoir plus aucun exemplaire de l'espèce, ni dans l'équipe, ni dans les boîtes, ni à la pension.

### Répartition des légendaires

Tous les légendaires et fabuleux sont dans le jeu, **sauf Hoopa**. Une rencontre simple pour chacun : il est visible sur la carte, on lui parle, on combat. Les lieux sont des **propositions**.

**Règle de capture : il faut d'abord le battre**

- Pendant le combat, les Poké Balls sont **bloquées** : « Il ne se laissera pas faire tant que tu ne l'auras pas vaincu ! »
- Une fois à 0 PV, il se relève et reconnaît le joueur, qui choisit une Ball. Capture **garantie** (proposition).
- En cas de défaite ou de fuite, il reste à sa place et on peut réessayer.
- **Exception : les errants.** Raikou, Entei, Suicune, et celui de Latias ou Latios qui parcourt Hoenn, fuient et se capturent normalement. L'autre, sur l'Île du Sud, suit la règle.
- Vaut pour tous les autres légendaires et fabuleux, avant et après la Ligue. Ne concerne ni les Pokémon donnés, ni les Ultra-Chimères et Paradoxes sauvages de Là-Bas (sauf Koraidon, Miraidon et Necrozma).

**Avant la Ligue : quatre trios seulement**

| Trio | Dès | Niv. | Lieux |
|---|---|---|---|
| Regirock, Regice, Registeel | Badge 7 | 40 | Leurs ruines d'origine (vieux gardien battu, salle scellée ouverte) |
| Créhelf, Créfollet, Créfadet | Badge 6 | 40 | Trois points d'eau, un par Pokémon |
| Viridium, Terrakium, Cobaltium | Badge 7 | 45 | Bois Clémenti, Grotte Granite, Route Victoire |
| Félicanis, Fortusimia, Favianos | Badge 8 | 50 | Ensemble, Route 123 |

Exceptions : les cadeaux du Voyageur (Phione, Type:0, Cosmog, Terapagos) et Meloetta.

**Après la Ligue** (niveau 70)

| Pokémon | Lieu |
|---|---|
| Regieleki, Regidrago | Quatrième ruine |
| Regigigas | Salle en braille |
| Groudon, Kyogre, Latias, Latios | Comme dans Émeraude |
| Électhor, Sulfura, Artikodin | New Lavandia, Chemin Ardent, Grotte Tréfonds |
| Raikou, Entei, Suicune | Errants dans Hoenn |
| Lugia, Ho-Oh | Navel Rock, carte déjà présente dans Émeraude |
| Mewtwo | Épave |
| Heatran | Mont Chimnée |
| Cresselia | Route 120, la nuit |
| Boréas, Fulguris, Démétéros, Amovénus | Quatre routes, selon la météo |
| Xerneas, Yveltal, Zygarde | Bois Clémenti, Route 113, Route Victoire |
| Tokorico, Tokopiyon, Tokotoro, Tokopisco | Quatre routes maritimes |
| Zacian, Zamazenta | Route 120 |
| Éthernatos | Centre Spatial d'Algatia |
| Wushours | Dojo de Myokara |
| Blizzeval, Spectreval | Route 123 |
| Sylveroy | Obscur, base du Groupe Ombre (Route 123), dernier combat |
| Chongjian, Baojian, Dinglu, Yuyu | Quatre grottes scellées |
| Ogerpon | Route 123, une fois Félicanis, Fortusimia et Favianos capturés |

**Par les anneaux de Hoopa** (après le combat 10 du Voyageur)

« Je n'ai pas refermé toutes les portes. »

| Pokémon | Lieu | Détail |
|---|---|---|
| Dialga | Tour Mirage | Donné avec l'objet de sa forme Origine |
| Palkia | Île Mirage | Donné avec l'objet de sa forme Origine |
| Giratina | Mont Mémoria | Donné avec l'objet de sa forme Origine |
| Reshiram, Zekrom | Mont Chimnée, New Lavandia | Rendent possibles les fusions de Kyurem |
| Kyurem | Grotte Tréfonds, salle gelée | - |

**Nouvelle zone : Là-Bas**

- Ouverte par le Voyageur à Éternara, **dès la fin de la Ligue**, sans avoir à gagner le combat 10.
- Toutes les Ultra-Chimères et tous les Paradoxes s'y trouvent, **à l'état sauvage**, niveaux 65 à 80. Elle sert aussi d'entraînement avant le combat 10.
- Trois petites parties reliées par un carrefour :

| Partie | Pokémon | Au fond |
|---|---|---|
| **Le Passé** | Fort-Ivoire, Hurle-Queue, Fongus-Furie, Flotte-Mèche, Rampe-Ailes, Pelage-Sablé, Rugit-Lune, Serpente-Eau, Feu-Perçant, Ire-Foudre | Koraidon |
| **Le Futur** | Roue-de-Fer, Hotte-de-Fer, Paume-de-Fer, Têtes-de-Fer, Mite-de-Fer, Épine-de-Fer, Garde-de-Fer, Vert-de-Fer, Roc-de-Fer, Chef-de-Fer | Miraidon |
| **La Faille** | Zéroïd, Mouscoto, Cancrelove, Câblifère, Bamboiselle, Katagami, Engloutyran, Vémini, Ama-Ama, Pierroteknik | Necrozma |

- Mandrillon s'obtient en faisant évoluer Vémini.
- Necrozma : une fusion possible avec le Cosmog du Voyageur.
- C'est l'endroit où **Anti-Chimère** et **Système Alpha+** prennent tout leur intérêt.
- Taux de capture faible, un exemplaire à la fois.

**Fabuleux** (après la Ligue, petites rencontres cachées)

| Pokémon | Lieu |
|---|---|
| Mew | Faraway Island, carte déjà présente dans Émeraude |
| Célébi | Labo de Bourg-en-Vol, dès le premier Obscur autre que Mordudor. Il **rejoint le joueur** une fois tous les Obscurs purifiés |
| Jirachi | Site Météore |
| Deoxys | Île Aurore |
| Manaphy | Fonds marins, en Plongée |
| Darkrai | Nénucrique : un habitant ne se réveille plus, on entre dans son cauchemar |
| Shaymin | Route 123, dans les fleurs |
| Victini | Phare de Poivressel |
| Keldeo | Bois Clémenti, avec Viridium, Terrakium et Cobaltium dans l'équipe |
| Genesect | Devon SARL, Mérouville |
| Diancie | Grotte Granite |
| Volcanion | Chemin Ardent |
| Magearna | Musée de Poivressel |
| Marshadow | Mont Mémoria |
| Zeraora | Lavandia |
| Zarude | Route 119 |
| Pêchaminus | Route 123, avec Félicanis, Fortusimia et Favianos dans l'équipe |
| Meltan | Voyageur, combat 10 |
| Arceus | Pilier Céleste, le tout dernier |

### Rencontres simples

| Pokémon | Lieu | Détail |
|---|---|---|
| Deoxys | Île Aurore | Psycho-Boost, Vitesse Extrême, Soin, Abri : montre ses quatre formes |
| Mangriff ou Séviper | Route 114 | Les deux se battent, on choisit lequel affronter. L'autre s'ajoute aux hautes herbes |
| Solaroc / Séléroc | Site Météore | Solaroc le jour, Séléroc la nuit |
| Zarbi sauvage | Ruines Désert | Avec Lévitation |
| Relicanth et Wailord | Pacifiville | Donnés par le vieux gardien après l'avoir battu, servent à ouvrir les ruines des Regi |

### Pokémon Obscurs et labo secret

**Le principe**

- Les expériences ont été menées par le **Groupe Ombre**.
- **La source : Sylveroy Obscur.** C'est grâce à lui que le Groupe Ombre peut créer des Pokémon Obscurs (détails plus bas).
- Des expériences ont eu lieu près de **Bourg-en-Vol**, la première ville du jeu.
- **Premières zones** (Routes 101 à 104 et Bois Clémenti, déjà dans le code) : c'est le seul endroit où les Pokémon sauvages changent. On y trouve des Pokémon des autres générations.
- **Reste de Hoenn** : les Pokémon sauvages d'Émeraude, sans Relicanth, Wailmer ni Wailord.
- **Dresseurs aux Pokémon Obscurs** : des dresseurs déjà présents dans Émeraude et quelques nouveaux membres du Groupe Ombre, répartis dans Hoenn, en utilisent (voir le tableau). On les **capture pendant le combat**, comme dans Pokémon XD.
- **Obscurs ratés** : ceux qu'on n'a pas réussi à capturer. **Un nouveau professeur**, dans le labo secret de Bourg-en-Vol, propose de l'affronter avec ces Pokémon pour retenter la capture.
- **Rayquaza et Sylveroy** : il faut un Kraknoix **aux yeux dorés**, ou une de ses évolutions, pour les purifier.

**Déroulement**

1. Sur la **Route 110**, juste après le rival, le professeur donne le **Snatcheur** (scène ci-dessous), qui transforme n'importe quelle Ball en Snatch Ball.
2. Pendant un combat de dresseur, on lance une Snatch Ball sur l'Obscur. Les Pokémon normaux du dresseur restent impossibles à capturer.
3. Raté (mis K.O. ou combat terminé) : le Pokémon rejoint l'équipe du professeur.
4. On affronte le professeur au labo, autant de fois qu'il faut. Aucun Obscur n'est donc jamais perdu.

**La scène du « Pshit ! »** (Route 110, juste après le combat 3 du rival)

1. Le professeur est à moitié caché au bord de la route. Il fait « Pshit ! » quand le joueur passe.
2. On peut aller lui parler tout de suite : il donne le Snatcheur et invite au labo.
3. Si on s'éloigne, il recommence un peu plus loin.
4. Si on l'ignore une **deuxième fois**, il sort de sa cachette, vient vers le joueur et le dispute. Il donne ensuite le Snatcheur.

- Le Snatcheur est donc **impossible à rater**, et arrive avant tous les dresseurs Obscurs.
- Le professeur donne aussi **5 Shadow Balls**, puis une à chaque badge gagné ensuite (badges 3 à 8), soit **11** avant la Ligue.
- La scène ouvre aussi le **labo secret** de Bourg-en-Vol, où le professeur attend ensuite.
- Le dialogue change selon qu'on est venu au premier appel, au deuxième, ou jamais. Dialogues : Tommy.

- Exception à la règle des légendaires : un Obscur **de dresseur** se capture **pendant** le combat, sans être battu d'abord. Sylveroy, sauvage, suit la règle normale.

**Voir l'aura : le Kraknoix aux yeux dorés**

- L'aura des Pokémon Obscurs n'est visible que si Kraknoix, Vibraninf ou Libégon **aux yeux dorés** est dans l'équipe, même K.O. C'est voulu : ça pousse à le jouer.
- Sans lui, pas d'aura et pas de Snatch possible. L'Obscur battu compte alors comme raté et rejoint le professeur, donc rien n'est perdu.
- Face au professeur, l'aura est toujours visible : il prévient le joueur.

**État Obscur** (mécaniques de Pokémon XD)

Tant qu'il n'est pas purifié, un Pokémon Obscur :

- a une **jauge de conscience** à la place de la barre d'expérience ;
- ne gagne ni expérience ni EV : tout est mémorisé et rendu à la purification (4/5 de l'expérience) ;
- n'évolue pas, ne peut être ni surnommé, ni échangé, ni mis à la Pension ;
- n'accepte pas d'objets comme les Super Bonbons, et ses attaques ne peuvent être ni oubliées ni réordonnées ;
- a **+50 % de Vitesse** en combat ;
- retrouve ses attaques normales au fur et à mesure que la jauge baisse.

**Baisser la jauge**

- Participer aux combats.
- Marcher avec lui dans l'équipe (un cran tous les 256 pas).
- L'**appeler** quand il est en mode Retour.
- Utiliser des **parfums**.

**Mode Retour**

- Sous le coup de l'émotion, l'Obscur se blesse à chaque fin de tour et peut désobéir si on lui demande une attaque non Obscure.
- Il en sort quand on l'appelle, avec un parfum, ou tout seul.

**La purification par Célébi** (comme dans Pokémon Colosseum)

1. À la première visite au labo, le professeur donne Mordudor et **cherche encore un moyen de purifier** les Obscurs.
2. Le joueur obtient un **premier autre Obscur**, n'importe lequel **sauf Mordudor**.
3. Le professeur l'**appelle** : il a trouvé. C'est un **Célébi**, au labo, qui purifie les Pokémon Obscurs.
4. On lui parle, on choisit un Pokémon de l'**équipe** ou du **PC**, et il le purifie.

- **L'appel part même si le joueur n'est jamais allé au labo.** Il y découvre alors Mordudor et Célébi en même temps : prévoir un dialogue pour ce cas.
- La jauge doit être **vide**, comme dans Colosseum. Sinon, Célébi refuse, avec un message.
- À la purification, les attaques Obscures sont remplacées, et le Pokémon reçoit son attaque spéciale.
- **Pas de Purificateur à la Pokémon XD** : ni chambres, ni Tempo.
- **Célébi rejoint le joueur** une fois **tous les Pokémon Obscurs purifiés**.

**Rayquaza et Sylveroy : il faut Kraknoix aux yeux dorés**

- Célébi ne peut pas les purifier seul : un Kraknoix, Vibraninf ou Libégon **aux yeux dorés** doit être dans l'équipe.
- **S'il a été relâché**, un autre peut être trouvé à **Là-Bas**. Il n'apparaît que dans ce cas, et on n'en a donc jamais deux.

**L'Obscurs Dex** (comme le menu des Pokémon Obscurs de Colosseum)

- Une entrée par Pokémon Obscur : **130** en tout (tous dans le tableau, Mordudor = 1).
- Accessible depuis le **menu Start**, à tout moment.
- Un Pokémon Obscur **ne peut jamais être relâché**, même Mordudor ou Meloetta.

*Les états d'une entrée*

| État | Affichage |
|---|---|
| **?** | Silhouette et « ? » : on ne sait rien |
| **Vu** | Espèce, type et **lieu** où on l'a rencontré. Pas encore capturé |
| **Raté** | Comme « Vu », avec la mention « chez le professeur » : il est à retenter au labo |
| **Obscur** | Capturé et pas encore purifié : espèce, type, niveau, **lieu**, mention « Non purifié » |
| **Purifié** | Comme « Obscur », avec la mention « Purifié » et l'**attaque spéciale** révélée |

- Le **lieu** est un endroit (route, ville, bâtiment), jamais le nom d'un dresseur.
- L'attaque spéciale reste cachée tant que le Pokémon n'est pas purifié : c'est une récompense.
- Un compteur en haut de l'écran donne le **nombre de Pokémon purifiés sur 130**. C'est ce qui reste à faire avant le combat 11 et l'arrivée de Célébi.

*Comment une entrée se débloque*

- **Rencontre** : un Obscur croisé passe de « ? » à « Vu », **même sans l'aura** (sans Kraknoix aux yeux dorés, il devient alors « Raté » après le combat).
- **Capture** : l'entrée passe à « Obscur », puis à « Purifié » à la purification.
- **Le professeur** révèle les entrées manquantes (espèce et zone) par lots, **après chaque badge**. Ce sont les grosses révélations.
- **Les planques des équipes adverses** contiennent des indices **bonus** : trouver un document révèle une ou plusieurs entrées.
- **Mordudor** est débloqué à la première visite au labo, et **Meloetta** à sa réception à Poivressel.

*Les exceptions*

- **Rayquaza et Sylveroy** ne se débloquent **qu'à leur première apparition**, jamais par le professeur ni par les planques. Ça évite de spoiler l'intrigue.
- Ils n'ont pas de lieu fixé d'avance : le dex affiche l'endroit où on les rencontre réellement.

*Pour l'implémentation* (à vérifier)

- Cinq états, donc **3 bits** par entrée, plus **1 octet** pour le lieu : environ **180 octets** de sauvegarde pour 130 entrées.

**Type Obscur** : super efficace (x2) sur tout Pokémon non Obscur, peu efficace (x0,5) sur un Obscur.

| Attaque | Catégorie | Puissance | Précision | Effet |
|---|---|---|---|---|
| Assaut Noir | Physique | 40 | 100 | - |
| Charge Noire | Physique | 55 | 100 | - |
| Bélier Noir | Physique | 75 | 100 | - |
| Retour Noir | Physique | 120 | 60 | Le lanceur perd la moitié de ses PV restants |
| Onde Noire | Spéciale | 50 | 100 | Tous les adversaires |
| **Rythme Noir** (nouveau) | Spéciale | 60 (proposé) | 100 | Brouhaha Obscur : 3 tours d'affilée, empêche de dormir, attaque sonore. Pour Meloetta |
| **Pièces Noires** (nouveau) | Physique | 40 | 100 | Jackpot Obscur : des pièces après le combat. Pour Mordudor et les formes de Miaouss |
| Rage Noire | Spéciale | 70 | 100 | Tous les adversaires |
| Ardeur Noire | Spéciale | 75 | 100 | Peut brûler |
| Éclair Noir | Spéciale | 75 | 100 | Peut paralyser |
| Froid Noir | Spéciale | 75 | 100 | Peut geler |
| Aéro Noir | Spéciale | 80 | 100 | Coups critiques fréquents |
| Typhon Noir | Spéciale | 95 | 100 | Tous les adversaires |
| Ciel Noir | Statut | - | 100 | **Météo** : blesse les non Obscurs, 5 tours |
| Chute Noire | Statut | - | 100 | PV de tous divisés par 2, le lanceur se repose ensuite |
| Souffle Noir | Statut | - | 100 | -2 Défense à tous les adversaires |
| Brume Noire | Statut | - | 100 | Forte baisse d'esquive |
| Folie Noire | Statut | - | 100 | Confusion pour tous les adversaires |
| Percée Noire | Statut | - | 100 | Retire Protection, Mur Lumière et Rune Protect |
| Blocage Noir | Statut | - | 100 | Empêche la fuite |

Noms et valeurs de Pokémon XD, d'après Pokébip et Poképédia.

- **Rythme Noir** : proposé à 60 au lieu de 90, car le type Obscur fait déjà x2 sur tous les Pokémon normaux. Voix Cassée ne doit pas le changer en type Combat.

**L'attaque spéciale de la purification**

- Comme dans Pokémon XD : à la purification, **chaque Obscur reçoit au moins une attaque que son espèce ne peut pas apprendre** par niveau, CT ou reproduction.
- Elles sont dans le tableau « Les 130 Pokémon Obscurs », colonne « Attaque spéciale ».
- **Talents** : sauf ceux déjà notés dans le tableau, les Obscurs ont un talent normal. Les **Patchs Talent**, disponibles en jeu, donnent le talent caché une fois le Pokémon purifié.
- Elles s'apprennent **à la purification seulement**. Celles des Fakemon ont été vérifiées avec leurs listes d'attaques.

**Niveau des Obscurs de dresseurs (décidé)** : ceux du tableau, volontairement au-dessus du reste de l'équipe de leur dresseur.

**Combien d'attaques Obscures** (colonne « Attaques Obscures » du tableau)

| Palier | Nombre |
|---|---|
| Avant les badges 3 à 6 | 2 |
| Avant les badges 7 et 8, et avant la Ligue | 3 |
| Après la Ligue | 4 |

- Les autres places gardent des attaques normales, débloquées quand la jauge baisse.
- **Typhon Noir** et **Retour Noir**, les plus violentes, n'arrivent qu'à la fin du jeu.

**Mordudor Obscur, forme Coffre : le premier Obscur**

- Donné par le professeur à la **première visite au labo**, au **niveau 5**. C'est le **130e Obscur**.
- Son bas niveau le rend difficile à purifier : il est vite mis K.O. en combat.
- Trois attaques Obscures et une normale :

| Tant qu'il est Obscur | Une fois purifié |
|---|---|
| Pièces Noires | Jackpot |
| Blocage Noir (proposé) | Chaîne Malsaine |
| Onde Noire (proposé) | Cœur de Rancœur |
| Bloquée, puis Ruée d'Or à 40 % de jauge (proposé) | Ruée d'Or |

- Mordudor ne peut apprendre **aucune** de ces quatre attaques normalement.
- Jauge normale : **3000**, comme les autres.
- Il évolue en Gromago avec les 999 pièces, qu'on reçoit **à chaque victoire contre la Ligue**.

**Rayquaza Obscur**

- Volé par **Doria**, chef du Groupe Ombre, au Pilier Céleste, puis rendu Obscur.
- On le récupère **contre Doria**, après la Ligue, dans la base de la Route 123.

- Célébi ne peut le purifier que si Kraknoix, Vibraninf ou Libégon **aux yeux dorés** est dans l'équipe.

**Sylveroy Obscur, la source**

- C'est l'Obscur **n° 130**, et c'est grâce à lui que le Groupe Ombre peut en créer.
- **Forme à part**, avec de meilleures stats que Sylveroy.

- **Où** : base du Groupe Ombre, Route 123. Tout dernier combat, juste après Doria, après la Ligue (niv. 75). **Sauvage** : comme les autres légendaires, il faut d'abord le **battre**, puis on le capture. En cas de défaite, il reste là et on peut réessayer. Combat **séparé**, et l'équipe du joueur est **soignée** entre les deux.

| | Sylveroy | Sylveroy Obscur | À cheval |
|---|---|---|---|
| Types | Psy / Plante | Psy / Ténèbres | Psy / Glace ou Psy / Spectre |
| Talent | Tension | **Aura Obscure** (nouveau) | Osmose Équine |
| PV | 100 | 100 | 100 |
| Attaque | 80 | 80 | 165 ou 85 |
| Défense | 80 | 100 | 150 ou 80 |
| Atq. Spé | 80 | 110 | 85 ou 165 |
| Déf. Spé | 80 | 100 | 130 ou 100 |
| Vitesse | 80 | 90 | 50 ou 150 |
| Total | 500 | **580** | 680 |

- **Règle (Tommy)** : il ne doit pas concurrencer ses formes à cheval, sinon personne n'a envie de le purifier.

**Aura Obscure (nouveau)** : ses attaques Obscures font **x1,2**. Rien d'autre, et seulement pour lui.

**Le blocage des mécaniques devient une règle du combat de boss**, et plus un effet du talent : pendant ce combat, ni Méga, ni Z, ni Dynamax, ni Téracristal, pour les deux camps. Un message l'annonce au début. Le joueur ne récupère donc pas cet effet en le capturant.

**Boost de boss (décidé)** : à son entrée, Attaque, Défense, Atq. Spé, Déf. Spé et Vitesse montent toutes d'un cran (x1,5), avec un message. Seulement pendant ce combat : le joueur ne l'a pas après la capture. Buée Noire, Bain de Smog et Inconscient permettent de le contrer.

- **Explication** : Sylveroy crée des liens (il fait pousser les récoltes et s'unit à son destrier). Le Groupe Ombre a retourné ce pouvoir : il ferme les cœurs au lieu de les unir.
- **Purification** : par Célébi, avec Kraknoix aux yeux dorés ou une de ses évolutions dans l'équipe.
- **Après purification** : il redevient un Sylveroy normal et reçoit les **Rênes de l'Unité**, pour s'unir à Blizzeval ou Spectreval (680). Il remplace celui de la Route 123, où il ne reste que les deux chevaux.

Les décisions encore à prendre sont dans la liste des tâches (section 14, étape D).

### La trame du Groupe Ombre (validée)

**Leur but.** Pour Doria, leur chef, le lien entre un Pokémon et son dresseur est une faiblesse : un cœur fermé n'a pas peur et ne désobéit pas. Sylveroy leur sert à couper ce lien.

- **Des dresseurs ordinaires ont des Obscurs** parce que le groupe les leur **offre**, pour les tester. La plupart ne savent pas ce qu'ils ont.
- **Rayquaza** est leur preuve ultime : si le cœur du gardien du ciel se ferme, aucun autre ne résistera.
- **Kraknoix aux yeux dorés** est le seul Pokémon qui les menace : il voit l'aura et aide à purifier.

**Les membres**

| Membre | Rôle |
|---|---|
| **Doria**, chef | Un homme, ancien élève du Professeur Seko, en même temps que le Professeur If. Doria ferme les cœurs, If cherche à les rouvrir |
| **Arnauld**, admin 1 | Distribue les Obscurs aux dresseurs |
| **Athaïs**, admin 2 | Traque Kraknoix |
| **Léon**, scientifique | Fait les expériences : Nucléos, Ptéra ranimé, puis les fossiles mal assemblés |
| Les Sbires | Un ou deux par étape, pas plus |

**Quand et où**

| Moment | Lieu | Ce qui se passe | Obscurs |
|---|---|---|---|
| Badge 1 | Sortie de Mérouville | Allusion du Voyageur, après Roxanne | - |
| Avant le badge 3 | Poivressel, Routes 110 et 103 | Les voyous, le Riolu du rival, le « Pshit ! », le premier Sbire | Coxy, Osselait, Soporifik |
| Avant le badge 3 | Lavandia, devant l'arène | Un Sbire teste son Obscur contre les dresseurs qui sortent de l'arène | Debugant |
| Avant le badge 4 | Site Météore | Léon : on découvre les **expériences** | Nucléos |
| Avant le badge 5 | Désert, Route 111 | Un Sbire **offre** un Obscur « gratuit » au joueur. Le joueur refuse, il attaque | Grimalin, Escroco |
| Avant le badge 6 | Route 119 | Athaïs veut prendre Kraknoix au joueur | Brocélôme, Pitrouille, Tutafeh de Galar |
| Avant le badge 7 | Mont Mémoria | Ils volent les spectres des tombes | Funécire, Théffroi, Tomberro, Virovent, Bacabouh, Typhlosion de Hisui |
| Avant le badge 8 | Épave | Arnauld | Sinistrail, Dimoclès, Charbambin |
| Avant le badge 8 | Centre Spatial d'Algatia | Athaïs | Neitram, Scalpion, Frissonille |
| Après Groudon et Kyogre | Pilier Céleste | **Première apparition de Doria**, qui vole Rayquaza | - |
| Avant la Ligue | Route Victoire | Léon et son premier fossile ranimé | Ptéra, Duralugon |
| Après la Ligue | Leur base, Route 123 | Trois Sbires, Léon, Arnauld, Athaïs, Doria, le soin de l'équipe, puis Sylveroy | Voir « Les combats de la base » |

- **L'histoire d'Émeraude ne change pas.** Le groupe agit à côté de la Team Magma et de la Team Aqua, jamais à leur place.
- **Planques Magma et Aqua** : seulement les documents bonus de l'Obscurs Dex. Le Groupe Ombre espionnait les deux équipes.
- **Route 119** : prévoir une variante si aucun Kraknoix aux yeux dorés, ni évolution, n'est dans l'équipe. Le joueur ne perd jamais Kraknoix.
- **Mont Mémoria** : scène séparée de celle de la Team Aqua au sommet, donc dans les étages.

**La base, Route 123**

- Sylveroy est le roi des récoltes. Autour de sa prison, **les plantes fanent**. Le Maître des Baies s'en plaint **bien avant la fin** : l'indice est sous les yeux du joueur.
- Après la Ligue, **Blizzeval et Spectreval** sont sur cette route parce qu'ils **cherchent leur roi**.
- L'entrée reste fermée jusqu'à la victoire contre la Ligue.
- **Ordre** : trois Sbires, Léon (dernier combat), Arnauld et Athaïs, Doria, le soin de l'équipe, Sylveroy.
- Une fois Sylveroy purifié, les plantes de la route **refleurissent** (proposition).

**Les combats de la base** (équipes proposées, dans « Dresseurs par lieu.xlsx »)

Léon, Arnauld, Athaïs et Doria ont chacun **six Obscurs**, au niveau 70. Les trois Sbires en ont **deux** chacun.

| Membre | Équipe |
|---|---|
| Sbire 1 | Tauros combatif, Archéduc de Hisui |
| Sbire 2 | Tauros flamboyant, Fragilady de Hisui |
| Sbire 3 | Tauros aquatique, Clamiral de Hisui |
| Léon | Galvagon, Galvagla, Hydragon, Hydragla, Salarsen, Smogogo de Galar |
| Arnauld | Colimucus et Séracrawl de Hisui, Forgelina, Floréclat, Scolocendre, Ronflex |
| Athaïs | Miascarade, Flâmigator, Palmaval, Gorythmic, Pyrobut, Lézargus : six starters volés |
| Doria | Rayquaza, les trois oiseaux de Galar, Gueriaigle de Hisui, Draïeul |

- Vingt-cinq de ces Obscurs étaient prévus avant la Ligue, aux niveaux 33 à 48. Ils passent après la Ligue, au niveau 70 (D.22).

**La fin de Doria (décidée)** : voir Sylveroy guéri lui fait changer d'avis. Pas d'arrestation.

- **Où** : au labo de Bourg-en-Vol, puisque c'est là que Célébi purifie Sylveroy, une fois sa jauge vide. Après sa défaite, il quitte la base, puis revient au labo ce jour-là, face au Professeur If.

### Le vol de Rayquaza (Pilier Céleste)

- **Quand** : à l'endroit et au moment où on capture Rayquaza dans Émeraude, donc avant la Ligue. L'histoire de Groudon et Kyogre ne change pas.

1. Le joueur arrive au sommet. **Doria**, chef du Groupe Ombre, apparaît pour la première fois, capture Rayquaza devant lui et s'enfuit.
2. Aucun légendaire ne prend sa place : le sommet reste vide.
3. Si le joueur **sort puis revient**, il y trouve un **Mordudor, forme Marche**.

### Petites scènes

Un personnage, un dialogue, un Pokémon. Hors de la limite des grandes quêtes. Talents et stats d'origine.

| Pokémon | Lieu | Scène |
|---|---|---|
| Corayon de Galar | Fonds marins, après la crise de Groudon et Kyogre | Des coraux morts à cause du dérèglement du climat |
| Mimiqui | Fan Club Pokémon de Poivressel | Tout le monde admire un « Pikachu ». Personne n'ose dire qu'il est bizarre |
| Motisma | New Lavandia | Un vieil appareil se rallume tout seul |
| Spiritomb | Mont Mémoria | Apparaît après 108 combats de dresseurs gagnés. Une vieille dame compte : « Cent sept… il en manque un. » |
| Gringolem | Ruines Désert | Un gardien d'argile endormi, qui attend un ordre depuis des siècles |
| Porygon | Casino de Lavandia | Le gros lot |
| Métamorph | Labo secret de Bourg-en-Vol | Un assistant au drôle de sourire. On lui parle, il se trahit, et on l'affronte. Un vrai assistant prend ensuite sa place |

- **Métamorph** reste aussi au Souterrain Désert, après la Ligue, comme dans Émeraude.

### Arène d'Algatia

- Lévy et Tatia se battent déjà en double avec Solaroc et Séléroc : le combat tourne autour d'**Éclipse**.

---

## 10. Pokémon laissés d'origine

- **Légendaires** : Arceus, Latias, Latios, fusions de Necrozma et de Kyurem.
- **Hoenn** : Posipi, Négapi, Muciole, Lumivole, Monaflèmit, Éoko (base), Volcaropod, Cacturne.
- **Autres** : Parasect, Vortente, Clamiral, Corayon, Couafarel, Hypnomade, Grodoudou.

---

## 11. Plus tard

### Où trouver cristaux Z, Méga-Gemmes et Gigamax (propositions, à décider)

**Cristaux Z**

| Qui ou où | Cristaux |
|---|---|
| Les 8 champions | Roche, Combat, Électrik, Feu, Normal, Vol, Psy, Eau |
| Le Conseil 4 | Ténèbres, Spectre, Glace, Dragon |
| Pierre, à Algatia | Acier |
| Bois Clémenti | Insecte |
| Désert de la Route 111 | Sol |
| Route 123 | Plante |
| Repaire de la Team Aqua | Poison |
| Site Météore | Fée |

**Méga-Gemmes**

- Starters de Hoenn : Professeur Seko, après la 5e arène.
- **Lucario (décidé)** : Lucarite Z donnée par le rival à Nénucrique, Lucarite normale par un dresseur obligatoire de la Route Victoire.
- Pokémon de Hoenn : cachées dans un lieu lié à chacun (Absol Route 120, Branette Mont Mémoria, Ténéfix Grotte Granite…).
- Toutes les autres : Zone de Combat, contre des points, après la Ligue.

**Gigamax**

- **Obscurs (décidé)** : tous ceux qui ont une forme Gigamax, ou dont l'évolution en a une, ont le **gène Gigamax**. Douze dans la liste : Herbizarre, Carabaffe, Miamiasme, Grimalin, Salarsen, Verpom, Gorythmic, Pyrobut, Lézargus, Scolocendre, Duralugon, Ronflex.
- Pour les autres : Maxi Soupe contre des Maxichampis, trouvés à Là-Bas, donc après la Ligue.
- Melmetal l'a directement quand le Voyageur le fait évoluer.

---

## 12. Écarts avec le code actuel

Comparaison avec `changements.md` (commit `cc2dbe94f3`, 30/12/2026).

### Déjà fait

- Mécaniques données par les champions : Z (Bastien), Méga (Voltère), Dynamax (Adriane), Téracristal (Norman).
- Équipes des champions, du Conseil 4, de Marc et de Timmy, en double.
- Combat en double possible avec un seul Pokémon.
- Rencontres des premières zones, avec des Pokémon d'autres générations.
- Mystique, Esprit Dragon, Nectar Toxique, Kraknoix du grand-père.
- Tous les talents et attaques des étapes 3 et 4, sauf leurs tests.
- Les objets et évolutions de l'étape 6 (Pierre Dimensionnelle, anciens objets, Baromètre, Toupie, Obscur Ball, Rotomeca Ball), sauf leur distribution en jeu.
- **Souvenir d'une Mère** s'affiche « Souvenir Mère » en jeu : 16 caractères au maximum.

Le reste est dans la liste des tâches, en section 14.

---

## 13. Champions et Ligue : corrections

**Règles**

- Une vraie stratégie, adaptée au **niveau** de chaque combat.
- Chaque membre du **Conseil 4** a au moins un légendaire **restreint**. Le **Maître** en a deux, plus un **fabuleux**.

| Dresseur | Restreint(s) | Fabuleux |
|---|---|---|
| Damien | Yveltal | - |
| Spectra | Giratina | - |
| Glacia | Kyurem | - |
| Aragon | Rayquaza | - |
| Marc | Kyogre, Sylveroy | Jirachi |

La règle est donc déjà respectée partout. **Sans changement** : Bastien, Voltère, Adriane, Alizée, Juan, Damien, Aragon, Marc.

### Roxanne

- L'équipe ne change pas. La description de sa stratégie parle d'Éboulement, mais personne ne l'a : ils utilisent **Tomberoche**, plus adaptée au niveau 15. Corriger le texte.

### Norman

- **Spinda** passe de Tempo Perso (remplacé par Pas Titubant) à **Contestation**. Échange donne alors Contestation à Monaflèmit : il perd Absentéisme, sans gagner d'esquive.
- Marto-Poing, qui baisse la Vitesse, l'augmente alors. Le reste de l'équipe ne change pas.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Spinda | 27 | Ceinture Force | **Contestation** | Brave | 128 PV / 124 Att | Échange, Bluff, Coup d'Main, Abri |

### Lévy et Tatia

**Nouvelle stratégie, « Jour et Nuit » :** ils ouvrent avec Séléroc et Solaroc. Éclipse renforce leurs attaques Roche et Psy.

- **Nuit** : sous la Pleine Lune, Hypnose ne rate plus. Séléroc et Archéodong endorment.
- **Jour** : quand Solaroc revient, le soleil porte Boutefeu et sa capacité Z.
- Kaorine et Métalosse lancent toujours Séisme sans risque : Astre Solaire et Astre Lunaire gardent l'immunité Sol.
- **Contre** : la Pleine Lune renforce aussi les attaques Spectre et Ténèbres du joueur.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Séléroc | 42 | **Restes** | **Astre Lunaire** | **Discret** | 220 Att Spé / 220 PV | Pouvoir Lunaire, Rayon Gemme, **Hypnose**, **Abri** |
| Solaroc | 42 | Pyrozélite | **Astre Solaire** | Rigide | 220 Att / 220 PV | Boutefeu, Éboulement, Psykoud'Boul, Abri |
| Archéodong *(Dynamax)* | 41 | Baie Sitrus | Lévitation | Malpoli | 220 PV / 220 Déf Spé | **Mur Lumière**, Gyroballe, Hypnose, Psyko |

- Séléroc a une nature qui baisse sa Vitesse : son talent s'active après celui de Solaroc, donc le combat commence sous la Pleine Lune.
- Archéodong perd Distorsion, qui gênait Cryptéro et Métalosse, les plus rapides de l'équipe.
- Cryptéro, Kaorine et Métalosse ne changent pas.

### Spectra

**Nouvelle stratégie, en deux temps :**

1. **Le piège** : Méga-Ectoplasma empêche de fuir et lance Requiem.
2. **Le Monde Distorsion** : Giratina Origine installe Distorsion en entrant, et Noctunoir, très lent, frappe en premier. Chaque K.O. causé par Requiem le soigne de 25 %.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Ectoplasma | 50 | Ectoplasmite | **Lévitation** | Timide | 252 Att Spé / 252 Vit | Requiem, Ball'Ombre, Bombe Beurk, Abri |
| **Noctunoir** *(Téra Ténèbres)* | 50 | **Tissu Fauche** | **Passeur d'Âmes** | **Brave** | 252 PV / 252 Att | Poing Ombre, Ombre Portée, Feu Follet, Abri |
| **Giratina Origine** *(Dynamax)* | 51 | **Objet de sa forme Origine** | **Dimension X** | **Discret** | 252 PV / 252 Att Spé | Ball'Ombre, Draco-Choc, **Telluriforce**, Abri |

- Noctunoir remplace Téraclope. Ténéfix, Mimiqui et Lanssorien ne changent pas.
- L'IA doit garder Giratina et Noctunoir pour la fin.

### Glacia

- **Kyurem** prend **Coquille Vide** et **Ère Glaciaire** : si le joueur chasse la neige, il la remet, et Blizzard redevient infaillible.
- Il perd Abri, peu utile à un Pokémon qui passe en Dynamax. Le reste de l'équipe ne change pas.

| Pokémon | Niv. | Objet | Talent | Nature | EV | Attaques |
|---|---|---|---|---|---|---|
| Kyurem *(Dynamax)* | 53 | Orbe Vie | **Coquille Vide** | Modeste | 252 Att Spé / 252 Vit | Blizzard, Draco-Météore, Telluriforce, **Ère Glaciaire** |

### Revanches de la Ligue : version hardcore

- **Niveaux** : 75 à 80 à la première revanche, puis +5 à chaque victoire, jusqu'à 100.
- **6 Pokémon chacun**, toujours en double, avec objets, EV et natures complets.
- **Conseil 4** : deux restreints chacun. **Marc** : deux restreints et deux fabuleux.
- **Deux équipes par dresseur**, tirées au hasard.
- **Pas d'objets pendant les combats**, mais on peut se soigner entre deux dresseurs.
- **Toutes les mécaniques** dès le premier membre du Conseil 4.
- **Récompense** : les 999 pièces de Mordudor, à chaque victoire.

### Rival (Brice ou Flora)

- **6 Pokémon à partir du 2e combat**, toujours en double.
- **Son Obscur est un Riolu**, impossible à capturer aux combats 3, 4 et 5. Il le donne au joueur après le combat 5.
- Son starter et son Fakemon de la Route 103 évoluent au fil du jeu. Aujourd'hui, le code lui redonne les starters d'origine à partir du 2e combat : à corriger.

| Combat | Quand | Niveaux proposés |
|---|---|---|
| 1. Route 103 | Début | 5 (déjà fait) |
| 2. Mérouville ou Route 104 | Après le badge 1 | 14-16 |
| 3. Route 110 | Avant le badge 3 | 20-22 |
| 4. Route 119 | Avant le badge 6 | 30-32 |
| 5. Nénucrique | Avant le badge 7 | 37-39 |

**Équipes : à faire par Tommy.** Seuls éléments déjà décidés :

- 6 Pokémon aux combats 2 à 5, avec Riolu Obscur aux combats 3 à 5.
- **Milobellus** avec Grâce Apaisante.

**Le Riolu Obscur du rival**

| Moment | Ce qui se passe |
|---|---|
| Route 110 (combat 3) | Le rival trouve son Riolu bizarre, sans savoir pourquoi |
| Route 119 (combat 4) | Il l'a encore. Le joueur, lui, peut comprendre |
| Nénucrique (combat 5) | Après sa défaite, il confie Riolu au joueur (niv. 38 proposé) pour qu'il le purifie, **avec la Lucarite Z** |

- La Snatch Ball est refusée sur lui, avec un message, même avec le Snatcheur et l'aura visible.
- Il n'est jamais enregistré comme raté : le professeur ne l'a pas.
- **Pourquoi Riolu** : il évolue par amitié, donc il ne peut pas devenir Lucario tant que son cœur est fermé. Il ressent aussi les auras.
- **À la purification, son amitié passe au maximum** : il évolue dès son prochain niveau, en journée, comme si son cœur s'ouvrait enfin.
- Le joueur le garde après la purification.
- **Deux Méga-Gemmes pour Lucario** : la **Lucarite Z** vient du rival. La **Lucarite** normale vient d'un dresseur **obligatoire** de la Route Victoire, qui utilise lui-même un Méga-Lucario normal.

**Les indices sur les Pokémon Obscurs**

1. **Premier combat du Voyageur** (après Roxanne) : la première allusion.
2. **3e combat du rival** (Route 110) : le Riolu Obscur, incapturable, rappelle qu'il se passe des choses étranges.

---

## 14. Liste des tâches

**Comment s'en servir**

- Les étapes sont dans l'ordre : chacune s'appuie sur les précédentes.
- Remplacer `[ ]` par `[x]` quand c'est fait.
- Chaque étape finit par un **test** à passer avant de continuer.
- Les tâches renvoient à la section qui contient les chiffres et les règles complètes.
- Une tâche est rayée seulement si elle est faite côté dev : `changements.md` (commit `cc2dbe94f3`, 30/12/2026), puis le document coché par Tommy le 30/12/2026.

### Étape 0. Déjà fait

- [x] ~~0.1 Starters, Fakemons et leurs attaques, talents et évolutions~~
- [x] ~~0.2 Rencontres des Routes 101 à 104 et du Bois Clémenti~~
- [x] ~~0.3 Combats en double, même avec un seul Pokémon~~
- [x] ~~0.4 Équipes des champions, du Conseil 4, de Marc et de Timmy~~
- [x] ~~0.5 Bracelet Z (Bastien), Méga-Anneau (Voltère), Poignet Dynamax (Adriane), Orbe Téracristal (Norman)~~
- [x] ~~0.6 Méga-Empiflor : stats et Nectar Toxique~~
- [x] ~~0.7 Kraknoix du grand-père : cadeau, attaques, chromatique « dodo » et « dori »~~
- [x] ~~0.8 Mystique, et première version d'Esprit Dragon~~
- [x] ~~0.9 Terapagos : Début simple, Tera Shift, Teratype~~
- [x] ~~0.10 25 nuits de pleine lune par an : les combats en extérieur commencent sous la Pleine Lune~~
- [x] ~~0.11 Attaques Pleine Lune et Lune Spectrale, pour Séléroc~~
- [x] ~~0.12 Stats de Kecleon et des trois formes de Morphéo~~
- [x] ~~0.13 Un Pokémon capturé chez un Dresseur ne devient plus un mauvais œuf~~

### Étape D. Décisions à prendre

À trancher avant l'étape indiquée. Rien ici ne bloque les étapes 1 à 4.

- [x] ~~D.1 **Professeur des Obscurs** : nom **Professeur If** (affiché PROF. IF) ; passé : ancien **élève du Professeur Seko**.~~
- [x] ~~D.2 **Ouverture du labo** : après le 3e combat du rival, avec la scène du « Pshit ! » sur la Route 110.~~
- [ ] D.3 **Dresseurs Obscurs** : les 130 ont maintenant un dresseur et un lieu proposés, dans le tableau des Obscurs et « Dresseurs par lieu.xlsx ». Reste : relire et valider. *Avant l'étape 8*
- [ ] D.4 **Équipes du rival**, combats 2 à 5 : Tommy. *Avant l'étape 9*
- [ ] D.5 **Rencontres hors des premières zones** avec des Pokémon absents d'Émeraude (Mangriff, Séléroc, Zarbi, petites scènes) : proposition, les garder comme rencontres uniques. *Avant l'étape 10*
- [ ] D.6 **Aragon et son Rayquaza** : à remplacer, vu que Doria vient de voler celui du Pilier Céleste. Proposition : Zekrom. *Avant l'étape 11*
- [ ] D.7 **Cristaux Z, Méga-Gemmes, Gigamax** : où les trouver (section 11). Tenir compte de Bastien, qui donne déjà Combat, et de M. Rochard, qui donne celui du starter. *Avant l'étape 11*
- [x] ~~D.8 **Rayquaza Obscur** : récupéré contre Doria, après la Ligue, dans la base de la Route 123.~~
- [ ] D.9 **Lieux des légendaires** : confirmer ou changer les propositions de la section 9. *Avant l'étape 12*
- [ ] D.10 **Évolution de Meltan** chez le Voyageur : proposition, bonheur élevé. *Avant l'étape 12*
- [ ] D.11 **Lunettes de Pépé** : elles lancent Esprit Dragon à l'entrée, donc Libégon perd Yeux Dorés. Garder comme ça ? *Avant l'étape 12*
- [ ] D.12 **Facteur** : il a déjà un Type:0 et un Meltan, avant que le Voyageur ne les montre. Garder ? *Quand on veut*
- [ ] D.13 **Silvallié Système Alpha+** : un dresseur pour montrer Anti-Chimère, par exemple Route Victoire. *Quand on veut*
- [x] ~~D.14 **Sylveroy Obscur** (section 9) : types, talent, stats, lieu, purification, et celui de la Route 123.~~
- [x] ~~D.15 **Revanches de la Ligue, version hardcore** : base validée (section 13). Équipes à faire.~~
- [ ] D.16 **Patchs Talent** : où les trouver. Proposition : un vers le badge 5 ou 6, puis Zone de Combat et revanches de la Ligue. *Quand on veut*
- [ ] D.17 **Obscurs avant le badge 5** : 18 prévus, mais presque seulement le désert et l'arène de Clémentiville pour les placer. Les garder tous, ou en décaler 9 après Norman, avec le Surf. *Avant l'étape 8*
- [ ] D.18 **Marc et son Sylveroy** : à remplacer, vu que Sylveroy est la source captive du Groupe Ombre. Reste à choisir un autre restreint (proposition : Lugia). Reporté par Tommy. *Avant l'étape 11*
- [x] ~~D.19 **Fin de Doria** : change d'avis en voyant Sylveroy guéri.~~
- [x] ~~D.20 **Noms du Groupe Ombre** : Doria (chef), Arnauld (admin 1), Athaïs (admin 2), Léon (scientifique).~~
- [x] ~~D.21 **Debugant Obscur** : Sbire devant l'arène de Lavandia.~~
- [ ] D.22 **Vingt-cinq Obscurs déplacés après la Ligue**, au niveau 70, pour remplir les combats de la base. À valider. *Avant l'étape 8*

### Étape 1. Fondations

À faire tôt : ce qui touche à la sauvegarde casse les parties existantes si on le change plus tard.

- [x] ~~1.1 **Sauvegarde des Pokémon** : prévoir la place pour l'état Obscur (oui ou non), la jauge de conscience, l'expérience et les EV mémorisés.~~
- [ ] 1.2 **Sauvegarde de la partie** : prévoir la liste des Obscurs ratés, les Obscurs **déjà purifiés** (130 cases oui ou non), le nombre de combats de dresseurs gagnés, l'avancée du Voyageur (11 combats), l'arrivée de Célébi et son don, et si le Kraknoix aux yeux dorés a été relâché.
- [ ] 1.3 **Taille du sac** : vérifier qu'il accepte 999 exemplaires d'un objet. Sinon, prévoir un seul objet « Sac de 999 pièces ».
- [x] ~~1.4 **Formes à part**, à déclarer comme espèces ou formes :~~
  - ~~Kraknoix, Vibraninf et Libégon aux yeux dorés~~
  - ~~Meloetta Gloire Passée (deux apparences, selon le talent)~~
  - ~~Relicanth et Wailord, forme Gardien~~
  - ~~Queulorior du musée~~
- [ ] 1.5 **Points signalés dans `changements.md`** : `ITEM_BEAST_BALL` au Bois Clémenti, neige du premier combat liée à Heatran, `FLAG_DYNAMAX_BATTLE` activé dès le départ, descriptions d'Hydrotension, Trankiherb et Roussit.
- [x] ~~1.6 **Stats** (section 7) : Mangriff, Séviper, Solaroc, Séléroc. Spinda garde les siennes.~~
- [x] ~~1.7 **Attaques apprises** : Boutefeu pour Solaroc, Pouvoir Lunaire et Rayon Lune pour Séléroc.~~
- [ ] 1.8 **Test** : la compilation passe, une nouvelle partie se lance, se sauvegarde et se recharge.

### Étape 2. Le Kraknoix de Pépé

Le cœur du jeu : à tester avant tout le reste (section 3).

- [ ] 2.1 **Forme aux yeux dorés** : ~~gardée à chaque évolution~~. Reste : les **visuels** de Vibraninf et Libégon dorés, et vérifier que les petits sont des Kraknoix classiques.
- [x] ~~2.2 **DO** : « Grand-Père » devient « Pépé ».~~
- [ ] 2.3 **Désobéissance activée** : vérifier les paliers du moteur (10 sans badge, 30 avec 2, 50 avec 4, 70 avec 6).
- [x] ~~2.4 **Yeux Dorés** (talent normal) :~~
  - ~~attaque avec la plus faible des deux stats offensives, comparées sans les boosts, x1,2~~
  - ~~ignore les hausses de Défense et de Déf. Spé de la cible, mais pas les baisses~~
  - ~~ignore Protection, Mur Lumière et Voile Aurore, sans les détruire~~
  - ~~n'ignore ni Abri, ni Clonage, ni l'esquive~~
- [x] ~~2.5 **Esprit du Désert** (talent caché) : tempête de sable à l'entrée, immunité à ses dégâts, conservée après transformation.~~
- [x] ~~2.6 **Esprit Dragon** : toujours +1 Atq. Spé et +1 Vitesse. Sans Mystique, transforme en plus en Dragon pur avec Mystique, jusqu'à la sortie. Mettre l'IA à jour.~~
- [ ] 2.7 **Mystique** : vérifier qu'il n'est jamais un talent de départ.
- [ ] 2.8 **Maître des Capacités** : peut rendre Myria-Vagues et Esprit Dragon.
- [ ] 2.9 **Libégon classique** : vérifier qu'il n'a ni Esprit Dragon ni les nouveaux talents.
- [ ] 2.10 **Écran titre** avec Libégon.
- [ ] 2.11 **Test** : jouer du début à Roxanne. Kraknoix est-il utile sans tout écraser ? La désobéissance est-elle supportable ?

### Étape 3. Talents simples

Un seul effet chacun, sans gros changement du moteur.

- [x] ~~3.1 **Talents existants à attribuer** (section 4) : Farceur (Delcatty), Filature (Migalos), Coloforce (Coxyclaque), Alerte Neige (Hexagel), Lévitation et Corps Maudit (Ectoplasma).~~
- [x] ~~3.2 **Don Floral** (Ceriflor) : ajoute Atq. Spé x1,5 sous le soleil, pour lui et son allié.~~
- [x] ~~3.3 **Ennemis Jurés** (Mangriff, Séviper) : x1,5 contre le rival, +1 après un K.O., +2 si c'est le rival.~~
- [x] ~~3.4 **Pas Titubant** (Spinda) : 30 % d'esquive, jamais deux fois de suite.~~
- [x] ~~3.5 **Rancune Tenace** (Branette) : x1,5 contre le dernier Pokémon qui l'a blessée avec une attaque.~~
- [x] ~~3.6 **Passeur d'Âmes** (Noctunoir) : 25 % de PV à chaque K.O. sur le terrain.~~
- [x] ~~3.7 **Grâce Apaisante** (Milobellus, caché) : remet toutes les stats à zéro à l'entrée, alliés compris.~~
- [x] ~~3.8 **Souvenir d'une Mère** (Osselait et Ossatueur, caché) : survit une fois avec 1 PV, +1 Attaque.~~ *(nom affiché « Souvenir Mère » : limite de 16 caractères)*
- [x] ~~3.9 **Auréole** (Munja, caché) : bloque la première attaque, immunité aux dégâts indirects.~~
- [x] ~~3.10 **Admiration et Cœur Tendre** (Lovdisc).~~
- [x] ~~3.11 **Gardiens du Sceau** (Relicanth et Wailord, forme Gardien) : +1 dans les deux défenses avec un Regi dans l'équipe.~~
- [x] ~~3.12 **Carillon** (Méga-Éoko) : Lévitation et attaques sonores x1,3.~~
- [x] ~~3.13 **Trou Noir** : précision 80.~~
- [ ] 3.14 **Test** : un test automatique par talent, puis un combat en double avec chacun.

### Étape 4. Talents et attaques moyens

- [x] ~~4.1 **Prototype** (Type:0, caché) : sans type. Tester avec la Téracristallisation et Détrempage.~~
- [x] ~~4.2 **Système Alpha+** (Silvallié, caché) : type selon la ROM, -25 % de dégâts des Ultra-Chimères.~~
- [x] ~~4.3 **Anti-Chimère** : x2 contre une Ultra-Chimère, ignore résistances et immunités. Apprise à l'évolution en Silvallié.~~
- [x] ~~4.4 **Alphabet Ancien** (Zarbi, caché) : Puissance Cachée à 120, STAB, meilleur type contre la cible.~~
- [x] ~~4.5 **Présage** (Absol, normal 2) : révèle l'attaque la plus dangereuse, la subit à moitié la première fois.~~
- [x] ~~4.6 **Artiste** (Queulorior du musée) et ses trois Tableaux, avec les chances de la section 4.~~ *(don du musée non fait)*
- [x] ~~4.7 **Jambes Cassées et Voix Cassée** (Meloetta Gloire Passée), avec l'apparence qui suit le talent.~~
- [ ] 4.8 **Test** : Type:0 évolue bien en Silvallié avec le bon talent, et chaque Tableau peut sortir.

### Étape 5. Pleine Lune et duo céleste

- [x] ~~5.1 **Pleine Lune, base** : nouvelle météo, 5 tours, message, animation, affichage.~~
- [x] ~~5.2 **Pleine Lune, puissances** : Spectre et Ténèbres x1,3, Psy et Normal x0,75, Pouvoir Lunaire x1,3, Lance-Soleil affaibli.~~
- [x] ~~5.3 **Pleine Lune, soins** : Rayon Lune 2/3, Synthèse et Aurore 1/4.~~
- [x] ~~5.4 **Pleine Lune, statuts** : précision de 100 %, priorité -1, Farceur touche les types Ténèbres.~~
- [x] ~~5.5 **Pleine Lune, attaques spéciales** : Puissance Cachée échoue, Ball'Météo devient Spectre et Ténèbres.~~
- [x] ~~5.6 **Astre Solaire** (Solaroc) : immunité Sol, soleil à l'entrée.~~
- [x] ~~5.7 **Astre Lunaire** (Séléroc) : immunité Sol, Pleine Lune à l'entrée.~~
- [x] ~~5.8 **Éclipse** : x1,3 sur Roche et Psy en double, +1 en simple lors d'un échange direct.~~
- [ ] 5.9 **IA** : tenir compte de la nouvelle météo et de l'immunité Sol des deux talents.
- [ ] 5.10 **Test** : un combat en double avec Solaroc et Séléroc, puis avec une équipe Spectre sous la lune.

### Étape 6. Objets et évolutions

- [x] ~~6.1 **Pierre Dimensionnelle** (section 6) : niveau d'origine s'il existe, sinon 30 pour un Pokémon de base et 45 s'il a déjà évolué une fois.~~ *(nom affiché « Pierre Dimension » : limite de 20 caractères ; prix 5000 et icône provisoires ; nouvelle condition `IF_MIN_LEVEL`. Sepiatop et Dofin évoluent déjà par niveau dans le moteur, sans condition impossible : ils n'utilisent pas la pierre)*
- [x] ~~6.2 **Liste complète** des Pokémon concernés, d'après ce que gère le moteur.~~ *(tout ce qui évoluait par échange ; Barpau n'évolue plus que par beauté ; voir `changements.md`)*
- [x] ~~6.3 **Coquiperl** : doit tenir Dent Océan ou Écaille Océan.~~
- [x] ~~6.4 **Exceptions** : Meltan (Voyageur) et Mordudor (999 pièces) n'utilisent pas la pierre.~~
- [x] ~~6.5 **Anciens objets d'évolution** : x1,2 sur un type, x1,3 pour le Pokémon associé.~~
- [x] ~~6.6 **Baromètre** (Morphéo) : effet, objet impossible à retirer.~~ *(objet normal dans les menus ; seules les capacités adverses ne peuvent pas le retirer ; pas encore distribué ; icône provisoire)*
- [x] ~~6.7 **Toupie** (Spinda) : cinq stats x1,5 sauf une, tirée au hasard à chaque entrée. Le message d'entrée indique laquelle. Sans effet sur un autre Pokémon. Portée par certains Spinda sauvages.~~ *(5 % des Spinda sauvages ; icône provisoire)*
- [x] ~~6.8 **Test** : Sepiatop, Kadabra et Coquiperl évoluent au bon niveau, et pas avant.~~
- [x] ~~6.9 **Rotomeca Ball** : objet, visuel, animation, capture garantie. Tous les dons du Voyageur l'utilisent.~~ *(l'objet existait déjà ; les dons du Voyageur sont à l'étape 7)*
- [x] ~~6.10 **Shadow Ball** : x4 sur un Obscur, x0,1 sinon. Marche avec le Snatcheur en combat de dresseur, et chez le professeur. Don de 5, puis une par badge. Ne pas la confondre dans le code avec l'attaque Ball'Ombre (`MOVE_SHADOW_BALL`).~~ *(dans le code : `ITEM_OBSCUR_BALL`. Les dons du professeur et la vente sont à l'étape 8)*
- [x] ~~6.11 **Master Ball et Rotomeca Ball** avec le Snatcheur : capture garantie d'un Obscur de dresseur.~~

### Étape 7. Voyageur, combats 1 à 8

Équipes complètes en section 8. Dialogues : Tommy.

- [ ] 7.1 **Script du Voyageur** : à la sortie de chaque ville, soin avant le combat, une défaite ne bloque pas l'histoire.
- [ ] 7.2 **Combat 1** (Roxanne) : cadeau Sepiatop (Pilule Talent tenue, Rotomeca Ball, Ruban Voyageur, DO « Voyageur » n° 00001), sans Pierre Dimensionnelle. Premier indice sur les Obscurs.
- [ ] 7.3 **Combat 2** (Bastien) : cadeau Zarbi, Alphabet Ancien.
- [ ] 7.4 **Combat 3** (Voltère) : cadeau Phione.
- [ ] 7.5 **Combat 4** (Adriane) : cadeau Hexagel et méga gemme de sepiatroce.
- [ ] 7.6 **Combat 5** (Norman) : cadeau Type:0, Armurbaston. Premier combat avec Méga-Empiflor et Tera Shift.
- [ ] 7.7 **Combat 6** (Alizée) : cadeau Zorua de Hisui.
- [ ] 7.8 **Combat 7** (Lévy et Tatia) : cadeau Cosmog et des cristal z de lunala et solgaleo.
- [ ] 7.9 **Combat 8** (Juan) : cadeau Type:0, Prototype.
- [ ] 7.13 **Ruban Voyageur** : ruban (réutiliser un des trois jamais distribués, par exemple `marineRibbon`), texte, éclat doré à l'entrée en combat, après l'éclat chromatique s'il y en a un. Même éclat pour l'équipe du Voyageur. Donné avec chaque cadeau, gardé à l'évolution, pas transmis aux œufs.
- [ ] 7.10 **Attaques des Pokémon donnés** : vérifier qu'ils peuvent vraiment les apprendre.
- [ ] 7.11 **Champions à corriger** (section 13) : ~~talents de Solaroc et Séléroc~~. Reste : texte de Roxanne, Spinda de Norman, attaques et objets de Séléroc et Archéodong.
- [ ] 7.12 **Test** : chaque combat est un peu plus dur que l'arène qui le précède, sans être un mur.

### Étape 8. Pokémon Obscurs

Le plus gros chantier. À faire dans cet ordre (section 9). Décisions D.1 à D.3 à prendre avant.

- [x] ~~8.1 **Type Obscur** : x2 sur les non Obscurs, x0,5 sur les Obscurs.~~
- [x] ~~8.2 **Les 18 attaques Obscures**, avec leurs effets.~~
- [x] ~~8.3 **Ciel Noir** : météo qui blesse les non Obscurs pendant 5 tours.~~
- [x] ~~8.4 **État Obscur** : +50 % de Vitesse, pas d'expérience ni d'EV (mémorisés), pas d'évolution, de surnom, d'échange, de Pension ni d'objets.~~
- [x] ~~8.5 **Jauge de conscience** : affichage à la place de l'expérience, baisse en combattant et en marchant, attaques rendues peu à peu.~~
- [x] ~~8.6 **Aura** : visible seulement avec un Kraknoix, Vibraninf ou Libégon doré dans l'équipe, même K.O.~~
- [x] ~~8.7 **Snatcheur** : capture pendant un combat de dresseur, seulement sur un Obscur dont on voit l'aura.~~
- [x] ~~8.8 **Obscurs ratés** : enregistrés, puis utilisés par le professeur.~~ *(enregistrés à la fin d'un combat de Dresseur dans l'Obscurs Dex, état « Raté » ; Riolu du rival exclu)*
- [x] ~~8.9 **Mode Retour et Appel**.~~
- [x] ~~8.10 **Parfums**.~~ *(Parfum −500, Parfum Sombre −1000, Parfum Pur : jauge vide ; 3 Parfums donnés au labo, vente à voir)*
- [ ] 8.11 **Labo de Bourg-en-Vol** : carte, professeur. ~~Un PNJ provisoire le fait au Bois Clémenti (case 12, 34)~~ : le retirer ensuite.
- [x] ~~8.12 **Combat contre le professeur** : équipe créée à partir des ratés, aura toujours visible.~~ *(`TRAINER_PROF_IF`, équipe reconstruite depuis les `Shadow: N` des dresseurs ; vide tant que 8.15 n'est pas fait)*
- [x] ~~8.13 **Célébi au labo** : appel du professeur après le premier Obscur **autre que Mordudor** (capturé ou donné, Meloetta comprise), même sans être jamais allé au labo, choix d'un Pokémon de l'équipe ou du PC, purification si la jauge est vide. Rattacher le script de purification déjà écrit (`Purification_EventScript_Pierre`). Refus avec un message pour Rayquaza et Sylveroy sans Kraknoix aux yeux dorés.~~ *(appel au premier Obscur ≠ Mordudor, purification équipe et PC ; la réception de Meloetta passera par `NoteMonInObscursDex`)*
- [x] ~~8.14 **Purification** : expérience rendue, attaques remplacées, surnom possible.~~
- [ ] 8.15 **Dresseurs Obscurs** placés dans Hoenn (`Shadow: N` dans `trainers.party`), d'après le tableau « Les 130 Pokémon Obscurs » : N est le numéro du tableau (1 à 130, Mordudor = 1). Le Carvanha du Sbire, au Bois Clémenti, ne sert qu'aux tests : le retirer ensuite, avec le PNJ provisoire.
- [ ] 8.25 **Équipes des dresseurs** : reporter « Dresseurs par lieu.xlsx » dans `trainers.party` (équipes proposées, revanches et nouveaux dresseurs). **Test** : compiler, puis vérifier les attaques et talents refusés.
- [ ] 8.16 **Premières zones** : compléter avec des Pokémon qu'aucun dresseur Obscur ne possède. Pas besoin de les avoir tous.
- [ ] 8.17 **Test** : capturer un Obscur, en rater un autre, le récupérer chez le professeur, en purifier un du début à la fin avec Célébi, depuis l'équipe puis depuis le PC.
- [ ] 8.18 **Gène Gigamax** sur les douze Obscurs concernés (section 11). Attention : dans `trainers.party`, `Gigantamax: Yes` fait aussi Dynamaxer le Pokémon par le dresseur. Donner le gène sans déclencher le Dynamax, et vérifier qu'il reste après la capture, la purification et l'évolution.
- [x] ~~8.19 **130 Obscurs, 130 numéros** : Mordudor = 1, Meloetta = 2, Sylveroy = 130. `Shadow: N` accepte 1 à 130.~~
- [ ] 8.20 **Scène du « Pshit ! »** (Route 110) : professeur caché, deux appels, puis il vient vers le joueur. Don du Snatcheur et ouverture du labo. **Test** : répondre au 1er appel, au 2e, puis ignorer les deux ; vérifier aussi à vélo, et en faisant demi-tour vers Poivressel.
- [x] ~~8.21 **Rythme Noir et Pièces Noires** : deux nouvelles attaques Obscures.~~
- [ ] 8.22 **Mordudor Obscur** : don à la première visite au labo, jauge normale (3000), quatre attaques fixées à la purification.
- [x] ~~8.23 **Attaque spéciale à la purification** : une par Obscur, d'après le tableau, compatible avec la liste d'attaques de chaque Obscur.~~ *(colonne du CSV, via `src/data/obscurs_dex.h` généré par `dev_scripts/gen_obscurs_dex.py`)*
- [ ] 8.24 **Métamorph, faux assistant** du labo : scène, combat, puis le vrai assistant qui le remplace (il vend la Shadow Ball après la Ligue).

### Étape 9. Rival

- [ ] 9.1 **Starters et Fakemon** : le code redonne les starters d'origine à partir du 2e combat. À corriger.
- [ ] 9.2 **Six versions** de chaque équipe : trois starters, pour Brice et pour Flora.
- [ ] 9.3 **Combat 2** (Mérouville ou Route 104) : 6 Pokémon.
- [ ] 9.4 **Combat 3** (Route 110) : 6 Pokémon, dont Riolu Obscur (n° 3), impossible à capturer.
- [ ] 9.5 **Combat 4** (Route 119) : 6 Pokémon, dont Riolu Obscur, toujours incapturable.
- [ ] 9.6 **Combat 5** (Nénucrique) : 6 Pokémon, dont Riolu Obscur, encore incapturable. Après la victoire, le rival donne Riolu Obscur et la Lucarite Z (`ITEM_LUCARIONITE_Z`). Prévoir l'envoi au PC si l'équipe est pleine. À sa purification, mettre son amitié au maximum.
- [ ] 9.7 **Milobellus** avec Grâce Apaisante, dans l'un de ces combats.
- [ ] 9.8 **Test** : Riolu refuse la Snatch Ball aux combats 3, 4 et 5, et n'est jamais enregistré comme raté. Une fois donné, il se purifie (amitié au maximum), évolue au niveau suivant en journée, puis méga-évolue avec chaque gemme.

### Étape 10. Quêtes et rencontres avant la Ligue

**Meloetta** (section 9)

- [ ] 10.1 **Poivressel** : l'ancien directeur donne Meloetta, Gloire Passée, Jambes Cassées et Obscure.
- [ ] 10.2 **Indication** vers le professeur si le joueur n'est pas encore allé au labo.
- [ ] 10.3 **Ruban Artiste** : le jeu vérifie le ruban, pas l'espèce.
- [ ] 10.4 **Queulorior du musée** à Nénucrique : indices et don unique, avec le ruban et quatre Gribouille.
- [ ] 10.5 **Partition Oubliée** : change de forme dans les deux sens, sans effet si Meloetta est Obscure.

**Vieux gardien et Regi**

- [ ] 10.6 **Retirer** Relicanth, Wailmer et Wailord des rencontres sauvages, remplacer leurs places, mettre à jour les zones du Pokédex.
- [ ] 10.7 **Combat du gardien** à Pacifiville, puis don des deux formes Gardien, avec Sceau Ancien déjà appris.
- [ ] 10.8 **IA du gardien** : ne jamais relancer Distorsion, utiliser Coup d'Main sur Giclédo.
- [ ] 10.9 **Œufs de secours** : Relicanth et Wailmer de base, si le joueur n'en a plus aucun.
- [ ] 10.9 bis **Sceau Ancien** : l'attaque, sa limite d'une fois par combat pour l'équipe, et un message. **Test** : une deuxième utilisation par l'autre gardien échoue, et Garde Large bloque l'Aria de l'Écume de l'allié.
- [ ] 10.9 ter **Attaques propres des deux Gardiens** (section 3), au niveau 1 et aux niveaux 50 à 60. Leur talent est déjà fait (3.11).
- [ ] 10.10 **Salle scellée** : vérifie l'espèce, pas la forme.

**Légendaires avant la Ligue**

- [ ] 10.11 **Script commun** : Balls bloquées pendant le combat, puis capture garantie après la victoire.
- [ ] 10.12 **Regirock, Regice, Registeel** avec ce script.
- [ ] 10.13 **Créhelf, Créfollet, Créfadet**.
- [ ] 10.14 **Viridium, Terrakium, Cobaltium**.
- [ ] 10.15 **Félicanis, Fortusimia, Favianos**.

**Scènes et rencontres**

- [ ] 10.16 **Vol de Rayquaza** au Pilier Céleste par Doria, sa première apparition. Le sommet reste vide.
- [ ] 10.17 **Mordudor, forme Marche** : présent si le joueur sort puis revient.
- [ ] 10.18 **Baromètre** au Centre Météo, après Groudon et Kyogre, avec Morphéo dans l'équipe.
- [ ] 10.19 **Mangriff ou Séviper**, Route 114 : on choisit lequel affronter.
- [ ] 10.20 **Solaroc le jour, Séléroc la nuit**, Site Météore.
- [ ] 10.21 **Zarbi sauvage**, Ruines Désert, avec Lévitation.
- [ ] 10.22 **Corayon de Galar**, fonds marins, après la crise.
- [ ] 10.23 **Mimiqui**, Fan Club de Poivressel.
- [ ] 10.24 **Motisma**, New Lavandia.
- [ ] 10.25 **Spiritomb**, Mont Mémoria, après 108 combats de dresseurs gagnés.
- [ ] 10.26 **Gringolem**, Ruines Désert.
- [ ] 10.27 **Porygon**, Casino de Lavandia.
- [ ] 10.28 **Test** : faire la quête de Meloetta par les concours, puis une deuxième fois par Queulorior.

**Trame du Groupe Ombre** (section 9)

- [ ] 10.29 **Site Météore** : Léon, avec Nucléos.
- [ ] 10.30 **Désert, Route 111** : le Sbire qui offre un Obscur, puis attaque avec Grimalin.
- [ ] 10.31 **Route 119** : Athaïs veut Kraknoix. Brocélôme et Pitrouille. Variante sans Kraknoix dans l'équipe.
- [ ] 10.32 **Mont Mémoria**, dans les étages : le vol des spectres, avec cinq Obscurs à répartir entre les Sbires.
- [ ] 10.33 **Épave** : Arnauld, avec Sinistrail et Dimoclès.
- [ ] 10.34 **Centre Spatial d'Algatia** : Athaïs, avec Neitram et Scalpion.
- [ ] 10.35 **Route Victoire** : Léon, avec Ptéra et Duralugon. Son dernier combat est dans la base (12.38).
- [ ] 10.36 **Route 123** : plantes fanées, plaintes du Maître des Baies, entrée de la base fermée jusqu'à la Ligue.
- [ ] 10.37 **Test** : perdre chaque combat du Groupe Ombre, puis en gagner un sans capturer l'Obscur. L'histoire continue, et l'Obscur passe en « Raté ».
- [ ] 10.38 **Lavandia**, devant l'arène : un Sbire, avec Debugant. À faire avant le badge 3, sans bloquer l'entrée de l'arène.

### Étape 11. Ligue

- [ ] 11.1 **Dimension X** (Giratina Origine) : Distorsion à l'entrée, relancée si elle est déjà active.
- [ ] 11.2 **Coquille Vide** (Kyurem) : une fois par combat, -1 à la meilleure stat offensive adverse, x1,2 dans la même.
- [ ] 11.3 **Ère Glaciaire** : 80 de puissance, pose la neige.
- [ ] 11.4 **Spectra** (section 13) : Noctunoir et Giratina Origine, gardés pour la fin par l'IA.
- [ ] 11.5 **Glacia** (section 13) : nouveau Kyurem.
- [ ] 11.6 **Aragon** selon D.6, et **Marc** selon D.18.
- [ ] 11.7 **Quatre mécaniques dans un même combat** : vérifier qu'un dresseur peut les utiliser une fois chacune, et pas toutes au premier tour.
- [ ] 11.8 **Voyageur, combat 9** à Éternara : don de Terapagos. L'IA sort Exagide et Melmetal avant lui.
- [ ] 11.9 **Teratype et Nectar Toxique** : Poison contre Acier reste à x2, table inversée ou non.
- [ ] 11.10 **Cristaux Z et Méga-Gemmes** à placer, selon D.7.
- [ ] 11.11 **Dresseur obligatoire de la Route Victoire** : Méga-Lucario normal, donne la Lucarite (`ITEM_LUCARIONITE`) après le combat. Équipe et place à choisir.
- [ ] 11.12 **Test** : enchaîner le combat 9 et toute la Ligue. Spectra est à surveiller en premier.

### Étape 12. Après la Ligue

**Talents des légendaires**

- [ ] 12.1 **Spatialité** (Palkia Origine) : Gravité à l'entrée.
- [ ] 12.2 **Vole-Lumière** (Necrozma) : supprime le soleil, soin de 25 %.
- [ ] 12.3 **Éveil du Colosse** (Regigigas) : compteur gardé entre les switchs, réduit par les Regi debout.
- [ ] 12.4 **Mutation** (Deoxys Normal) : ordre de priorité de la section 2.
- [ ] 12.5 **Virtuose** (Meloetta, caché) : sur la base de Mutation.
- [ ] 12.6 **Temporalité** (Dialga Origine) : ni charge ni recharge pour tout le terrain, Hurle-Temps à 130, Herbe Pouvoir non consommée, IA. Le talent le plus complexe du jeu.

**Là-Bas**

- [ ] 12.7 **Cartes** : un carrefour et trois parties (Passé, Futur, Faille).
- [ ] 12.8 **Rencontres** : 10 Pokémon par partie, niveaux 65 à 80.
- [ ] 12.9 **Koraidon, Miraidon et Necrozma** au fond de chaque partie.
- [ ] 12.10 **Accès** : ouvert par le Voyageur dès la fin de la Ligue.

**Légendaires**

- [ ] 12.11 **Regieleki, Regidrago et Regigigas**.
- [ ] 12.12 **Errants** : Raikou, Entei, Suicune, et Latias ou Latios. Émeraude n'en gère qu'un à la fois : en gérer plusieurs, ou les faire se relayer.
- [ ] 12.13 **Les autres légendaires** du tableau « Après la Ligue », avec le script commun.
- [ ] 12.14 **Fabuleux** du tableau de la section 9.
- [ ] 12.15 **Fusions** : objets pour Kyurem et Necrozma.
- [ ] 12.16 **Rayquaza Obscur** : récupération selon D.8, puis purification par Célébi, seulement avec un Kraknoix aux yeux dorés ou une de ses évolutions dans l'équipe.
- [ ] 12.17 **Arceus**, en tout dernier.

**Fin du Voyageur**

- [ ] 12.18 **Combat 10**, niveau 100 : Hoopa sort en dernier.
- [ ] 12.19 **Meltan shiny**, donné une seule fois.
- [ ] 12.20 **Lunettes de Pépé** : données si Libégon doré est encore debout à la fin.
- [ ] 12.21 **Revanches** : une par jour, invité différent, lunettes encore obtenables.
- [ ] 12.22 **Évolution de Meltan** en Melmetal par le Voyageur, selon D.10.
- [ ] 12.23 **Anneaux de Hoopa** ouverts après la victoire : Dialga, Palkia, Giratina, Reshiram, Zekrom, Kyurem.

**Surprises**

- [ ] 12.24 **999 pièces de Mordudor** : une Poké Ball dans la chambre du joueur, qui revient **à chaque victoire contre la Ligue**, avec une lettre la première fois. Elle reste par terre si le sac est plein, donc aussi tant que le lot d'avant n'est pas utilisé.
- [ ] 12.25 **Gigamax** : Maxi Soupe ou autre méthode, selon D.7.
- [ ] 12.26 **Test** : gagner le combat 10 avec Libégon debout, puis avec Libégon K.O.
- [ ] 12.27 **Sylveroy Obscur** : nouvelle forme (visuel, stats, talent), combat **sauvage**, à battre avant de le capturer, puis purification (retour en Sylveroy normal, don des Rênes de l'Unité). Attention au nom : `SPECIES_CALYREX_SHADOW` existe déjà, c'est sa forme avec Spectreval.
- [ ] 12.28 **Aura Obscure** : x1,2 sur les attaques Obscures du porteur. **Règle du combat de boss** : Méga, Z, Dynamax et Téracristal bloqués pour le joueur et pour l'IA, seulement dans ce combat, avec un message au début. **Boost de boss** : +1 à toutes ses stats à l'entrée, une seule fois, avec `settotemboost` (Sylveroy envoyé en premier). Soigner l'équipe avant ce combat.
- [ ] 12.29 **Revanches hardcore de la Ligue** (section 13) : deux équipes par dresseur, niveaux qui montent de 5 à chaque victoire, objets interdits en combat.
- [ ] 12.30 **Rotomeca Ball** à placer à Là-Bas, au fond de La Faille, une seule. L'autre vient du combat 11 (12.34).
- [ ] 12.31 **Assistant du professeur** : vend la Shadow Ball 5000 Pokédollars, après la Ligue.
- [ ] 12.32 **Combat 11 du Voyageur** à Là-Bas. Condition : les 130 Obscurs purifiés **au moins une fois** (compter les purifications, pas les Pokémon possédés, au cas où l'un d'eux serait relâché).
- [ ] 12.33 **Nigirigon et Oyacata** : dernières places de l'équipe, sortis ensemble. Méga seulement après le K.O. d'Oyacata.
- [ ] 12.34 **Récompenses du combat 11** : six Pokémon et une Rotomeca Ball, une seule fois, Téra Dragon pour Météno et Téra Stellaire pour les cinq autres, avec envoi au PC si l'équipe est pleine.
- [ ] 12.35 **Coup du Voyageur** : puissance copiée sur la plus forte des autres attaques, type du lanceur, ignore hausses, murs, abris et clones. **Test** : avec Coup Victoire, sans lui, sans autre attaque offensive, et contre Abri, Protection, Clonage et Reflet.
- [ ] 12.36 **Célébi rejoint le joueur** quand les 130 Obscurs sont purifiés, une seule fois.
- [ ] 12.37 **Kraknoix aux yeux dorés de secours**, à Là-Bas : seulement si le premier a été relâché. **Test** : le relâcher, le retrouver, et vérifier qu'il n'apparaît pas quand on l'a encore dans l'équipe, au PC ou à la Pension.
- [ ] 12.38 **Base du Groupe Ombre**, Route 123 : nouvelle carte, ouverte après la Ligue. Trois Sbires, Léon, Arnauld, Athaïs, Doria, le soin, puis Sylveroy (12.27).
- [ ] 12.39 **Combat de Doria** : Rayquaza, les trois oiseaux de Galar, Gueriaigle et Draïeul, tous Obscurs. Prévoir ce qui se passe quand on en rate un.
- [ ] 12.40 **Fin de Doria** : scène au labo à la purification de Sylveroy, et plantes de la Route 123 qui refleurissent après la purification de Sylveroy.

### Étape 13. Finitions

- [ ] 13.1 **Dialogues** : Voyageur, professeur, Groupe Ombre, gardien, scènes. Écrits par Tommy. Prévoir une variante quand Kraknoix n'est pas dans l'équipe.
- [ ] 13.2 **Textes** : noms et descriptions de tous les talents, attaques et objets, sans dépassement.
- [ ] 13.3 **Sprites** : formes à part, objets, Voyageur, professeur, Groupe Ombre.
- [ ] 13.4 **IA** : revoir chaque nouveau talent et chaque nouvelle attaque.
- [ ] 13.5 **Pokédex** : décider s'il peut être complété, puisque tous les Pokémon ne seront pas obtenables.
- [ ] 13.6 **Équilibrage** : si le niveau d'un champion change, décaler le Voyageur d'autant.
- [ ] 13.7 **Test final** : une partie complète avec Brice, une autre avec Flora.