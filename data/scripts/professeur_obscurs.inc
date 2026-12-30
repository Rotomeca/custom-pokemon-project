@ Le PROF. IF (le Professeur des Obscurs, ancien élève du PROF. SEKO) : première rencontre (design §8, scène du « Pshit ! »).
@
@ VAR_PROFESSEUR_OBSCURS_STATE :
@   0 : rien ne s'est passé
@   1 : il a appelé le joueur à Rosyères (« Pshhhit ! »), on ne peut plus quitter la ville
@   2 : le joueur lui a parlé, il est parti devant : on ne peut aller qu'à Bourg-en-Vol
@   3 : à Bourg-en-Vol, il a ouvert l'escalier caché et il est descendu : on ne peut plus quitter la ville, mais l'escalier mène au labo secret
@   4 : le joueur est descendu au labo secret et a vu le discours du Professeur : plus de blocage
@
@ La scène démarre après la première arène (FLAG_BADGE01_GET).
@ À rattacher dans Porymap :
@   Rosyères        : l'objet du Professeur (case 2, 6, il regarde vers le bas), les déclencheurs sur sa colonne (2, 7 à 15) et les blocages de sortie
@   Bourg-en-Vol    : l'objet du Professeur (case 2, 14) et les blocages de sortie

@ ---------- Rosyères ----------

@ Au chargement de Rosyères : le Professeur est là tant qu'il n'est pas parti
Professeur_EventScript_OldaleTransition::
	goto_if_ge VAR_PROFESSEUR_OBSCURS_STATE, 2, Professeur_EventScript_Rien
	@ Déjà appelé : il doit rester visible, sinon le joueur est bloqué en ville
	goto_if_eq VAR_PROFESSEUR_OBSCURS_STATE, 1, Professeur_EventScript_Montrer
	goto_if_set FLAG_BADGE01_GET, Professeur_EventScript_Montrer
	setflag FLAG_HIDE_OLDALE_TOWN_PROFESSEUR
	return
Professeur_EventScript_Montrer::
	clearflag FLAG_HIDE_OLDALE_TOWN_PROFESSEUR
Professeur_EventScript_Rien::
	return

@ Le joueur entre dans le champ de vision du Professeur (sa colonne, vers le bas) : il l'appelle
Professeur_EventScript_Pshit::
	goto_if_unset FLAG_BADGE01_GET, Professeur_EventScript_PasEncore
	lockall
	playse SE_PIN
	applymovement LOCALID_OLDALE_PROFESSEUR, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox Professeur_Text_Pshit, MSGBOX_DEFAULT
	closemessage
	setvar VAR_PROFESSEUR_OBSCURS_STATE, 1
	releaseall
	end

@ Avant le premier badge, les déclencheurs ne font rien
Professeur_EventScript_PasEncore::
	end

@ Le joueur contourne sa colonne et passe sur la ligne 6 (vers la route 103) sans avoir été appelé :
@ le Professeur sort de sa cachette, vient directement le voir, puis part devant comme d'habitude.
Professeur_EventScript_Vient::
	goto_if_unset FLAG_BADGE01_GET, Professeur_EventScript_PasEncore
	lockall
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
	playse SE_PIN
	applymovement LOCALID_OLDALE_PROFESSEUR, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox Professeur_Text_PshitVient, MSGBOX_DEFAULT
	closemessage
	setvar VAR_PROFESSEUR_OBSCURS_STATE, 1
	@ Le joueur est juste à côté de lui (case 3) : il n'a pas à bouger
	goto_if_eq VAR_TEMP_2, 3, Professeur_EventScript_VientAdjacent
	switch VAR_TEMP_2
	case 8, Professeur_EventScript_Vient8
	case 9, Professeur_EventScript_Vient9
	case 10, Professeur_EventScript_Vient10
	case 11, Professeur_EventScript_Vient11
	case 12, Professeur_EventScript_Vient12
	end

Professeur_EventScript_Vient8::
	applymovement LOCALID_OLDALE_PROFESSEUR, Professeur_Movement_Vient8
	waitmovement 0
	applymovement LOCALID_PLAYER, Professeur_Movement_JoueurRegardeBas
	waitmovement 0
	goto Professeur_EventScript_VientParle

Professeur_EventScript_Vient9::
	applymovement LOCALID_OLDALE_PROFESSEUR, Professeur_Movement_Vient9
	waitmovement 0
	applymovement LOCALID_PLAYER, Professeur_Movement_JoueurRegardeBas
	waitmovement 0
	goto Professeur_EventScript_VientParle

Professeur_EventScript_Vient10::
	applymovement LOCALID_OLDALE_PROFESSEUR, Professeur_Movement_Vient10
	waitmovement 0
	applymovement LOCALID_PLAYER, Professeur_Movement_JoueurRegardeBas
	waitmovement 0
	goto Professeur_EventScript_VientParle

Professeur_EventScript_Vient11::
	applymovement LOCALID_OLDALE_PROFESSEUR, Professeur_Movement_Vient11
	waitmovement 0
	applymovement LOCALID_PLAYER, Professeur_Movement_JoueurRegardeBas
	waitmovement 0
	goto Professeur_EventScript_VientParle

Professeur_EventScript_Vient12::
	applymovement LOCALID_OLDALE_PROFESSEUR, Professeur_Movement_Vient12
	waitmovement 0
	applymovement LOCALID_PLAYER, Professeur_Movement_JoueurRegardeBas
	waitmovement 0
	goto Professeur_EventScript_VientParle

Professeur_EventScript_VientAdjacent::
	applymovement LOCALID_OLDALE_PROFESSEUR, Common_Movement_FacePlayer
	waitmovement 0
	goto Professeur_EventScript_VientParle

Professeur_EventScript_VientParle::
	msgbox Professeur_Text_SuisMoi, MSGBOX_DEFAULT
	closemessage
	setvar VAR_PROFESSEUR_OBSCURS_STATE, 2
	goto_if_eq VAR_TEMP_2, 3, Professeur_EventScript_Part3
	switch VAR_TEMP_2
	case 8, Professeur_EventScript_Part8
	case 9, Professeur_EventScript_Part9
	case 10, Professeur_EventScript_Part10
	case 11, Professeur_EventScript_Part11
	case 12, Professeur_EventScript_Part12
	end

Professeur_EventScript_Part3::
	applymovement LOCALID_OLDALE_PROFESSEUR, Professeur_Movement_VersBourgEnVol
	waitmovement 0
	goto Professeur_EventScript_VientFin

Professeur_EventScript_Part8::
	applymovement LOCALID_OLDALE_PROFESSEUR, Professeur_Movement_Part8
	waitmovement 0
	goto Professeur_EventScript_VientFin

Professeur_EventScript_Part9::
	applymovement LOCALID_OLDALE_PROFESSEUR, Professeur_Movement_Part9
	waitmovement 0
	goto Professeur_EventScript_VientFin

Professeur_EventScript_Part10::
	applymovement LOCALID_OLDALE_PROFESSEUR, Professeur_Movement_Part10
	waitmovement 0
	goto Professeur_EventScript_VientFin

Professeur_EventScript_Part11::
	applymovement LOCALID_OLDALE_PROFESSEUR, Professeur_Movement_Part11
	waitmovement 0
	goto Professeur_EventScript_VientFin

Professeur_EventScript_Part12::
	applymovement LOCALID_OLDALE_PROFESSEUR, Professeur_Movement_Part12
	waitmovement 0
	goto Professeur_EventScript_VientFin

Professeur_EventScript_VientFin::
	removeobject LOCALID_OLDALE_PROFESSEUR
	setflag FLAG_HIDE_OLDALE_TOWN_PROFESSEUR
	releaseall
	end

@ On lui parle : il part devant, vers Bourg-en-Vol
Professeur_EventScript_OldaleParle::
	lock
	faceplayer
	msgbox Professeur_Text_SuisMoi, MSGBOX_DEFAULT
	closemessage
	@ Il descend le long de la colonne 2 : si le joueur est juste en dessous, on le pousse sur le côté
	call_if_eq VAR_FACING, DIR_NORTH, Professeur_EventScript_JoueurACoteDroite
	setvar VAR_PROFESSEUR_OBSCURS_STATE, 2
	applymovement LOCALID_OLDALE_PROFESSEUR, Professeur_Movement_VersBourgEnVol
	waitmovement 0
	removeobject LOCALID_OLDALE_PROFESSEUR
	setflag FLAG_HIDE_OLDALE_TOWN_PROFESSEUR
	release
	end

Professeur_EventScript_JoueurACoteDroite::
	applymovement LOCALID_PLAYER, Professeur_Movement_JoueurDroite
	waitmovement 0
	return

@ Blocages de sortie de Rosyères
@ Nord et ouest : toujours refusés. Sud : refusé tant qu'on ne lui a pas parlé,
@ puis autorisé (c'est la route de Bourg-en-Vol) mais pas dans l'autre sens.
Professeur_EventScript_BloqueNord::
	lockall
	call Professeur_EventScript_Gronde
	applymovement LOCALID_PLAYER, Professeur_Movement_JoueurBas
	waitmovement 0
	releaseall
	end

Professeur_EventScript_BloqueOuest::
	lockall
	call Professeur_EventScript_Gronde
	applymovement LOCALID_PLAYER, Professeur_Movement_JoueurDroite
	waitmovement 0
	releaseall
	end

Professeur_EventScript_BloqueSudAvantParole::
	lockall
	call Professeur_EventScript_Gronde
	applymovement LOCALID_PLAYER, Professeur_Movement_JoueurHaut
	waitmovement 0
	releaseall
	end

@ Après avoir parlé : le joueur qui arrive de la route 101 va dans le mauvais sens
Professeur_EventScript_BloqueSudRetour::
	specialvar VAR_RESULT, GetPlayerFacingDirection
	goto_if_ne VAR_RESULT, DIR_NORTH, Professeur_EventScript_Rien2
	lockall
	call Professeur_EventScript_Gronde
	applymovement LOCALID_PLAYER, Professeur_Movement_JoueurBas
	waitmovement 0
	releaseall
	end

Professeur_EventScript_Rien2::
	end

Professeur_EventScript_Gronde::
	goto_if_eq VAR_PROFESSEUR_OBSCURS_STATE, 1, Professeur_EventScript_GrondeViensMeVoir
	msgbox Professeur_Text_GrondeBourgEnVol, MSGBOX_DEFAULT
	closemessage
	return

Professeur_EventScript_GrondeViensMeVoir::
	msgbox Professeur_Text_GrondeViensMeVoir, MSGBOX_DEFAULT
	closemessage
	return

@ ---------- Bourg-en-Vol ----------

@ Au chargement de Bourg-en-Vol
@ - état 2 : le Professeur attend à gauche du labo
@ - état 3 : l'escalier est ouvert (les cases ne sont pas sauvegardées, on les redessine)
Professeur_EventScript_LittlerootTransition::
	goto_if_ge VAR_PROFESSEUR_OBSCURS_STATE, 3, Professeur_EventScript_LittlerootEscalier
	goto_if_eq VAR_PROFESSEUR_OBSCURS_STATE, 2, Professeur_EventScript_LittlerootAttend
	return

@ Au dessin de la carte (MAP_SCRIPT_ON_LOAD) : les cases ne sont pas sauvegardées, on les redessine.
@ Un setmetatile dans OnTransition serait écrasé par le chargement de la carte, et l'escalier
@ disparaîtrait après chaque sortie du labo.
Professeur_EventScript_LittlerootOnLoad::
	goto_if_ge VAR_PROFESSEUR_OBSCURS_STATE, 3, Professeur_EventScript_LittlerootOnLoadEscalier
	@ Escalier fermé : la case est de l'herbe infranchissable (le warp est dessous)
	setmetatile 2, 16, METATILE_General_Grass, TRUE
	end

Professeur_EventScript_LittlerootOnLoadEscalier::
	setmetatile 2, 16, METATILE_General_CaveEntrance_Bottom, FALSE
	end

Professeur_EventScript_LittlerootAttend::
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_PROFESSEUR
	return

Professeur_EventScript_LittlerootEscalier::
	setvar VAR_TEMP_1, 1
	return

@ Le joueur marche sur l'escalier ouvert (VAR_TEMP_1 = 1) : il descend au labo secret
Professeur_EventScript_Escalier::
	lockall
	playse SE_EXIT
	warp MAP_LITTLEROOT_INDOOR_SECRET_LAB, 0
	waitstate
	releaseall
	end

@ On lui parle devant le labo : il ouvre l'interrupteur caché et descend
Professeur_EventScript_LittlerootParle::
	lock
	faceplayer
	msgbox Professeur_Text_Escalier, MSGBOX_DEFAULT
	closemessage
	@ Il descend le long de la colonne 2 : si le joueur est juste en dessous, on le pousse sur le côté
	call_if_eq VAR_FACING, DIR_NORTH, Professeur_EventScript_JoueurACoteGauche
	@ L'interrupteur est dans le mur du labo, à sa droite
	applymovement LOCALID_LITTLEROOT_PROFESSEUR, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 20
	playse SE_CLICK
	delay 30
	setvar VAR_0x8004, 1  @ secousse verticale
	setvar VAR_0x8005, 1  @ secousse horizontale
	setvar VAR_0x8006, 8  @ nombre de secousses
	setvar VAR_0x8007, 5  @ délai entre deux secousses
	playse SE_M_STRENGTH
	special ShakeCamera
	waitstate
	setmetatile 2, 16, METATILE_General_CaveEntrance_Bottom, FALSE
	setvar VAR_TEMP_1, 1
	special DrawWholeMapView
	playse SE_BANG
	delay 30
	applymovement LOCALID_LITTLEROOT_PROFESSEUR, Professeur_Movement_DansEscalier
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_LITTLEROOT_PROFESSEUR
	setflag FLAG_HIDE_LITTLEROOT_TOWN_PROFESSEUR
	setvar VAR_PROFESSEUR_OBSCURS_STATE, 3
	release
	end

Professeur_EventScript_JoueurACoteGauche::
	applymovement LOCALID_PLAYER, Professeur_Movement_JoueurGauche
	waitmovement 0
	return

@ Blocage de sortie de Bourg-en-Vol (route 101, ligne 0)
Professeur_EventScript_BloqueLittleroot::
	lockall
	msgbox Professeur_Text_NePasPartir, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Professeur_Movement_JoueurBas
	waitmovement 0
	releaseall
	end

@ ---------- Mouvements ----------

Professeur_Movement_JoueurBas:
	walk_down
	step_end

Professeur_Movement_JoueurHaut:
	walk_up
	step_end

Professeur_Movement_JoueurDroite:
	walk_right
	step_end

Professeur_Movement_JoueurRegardeBas:
	walk_in_place_faster_down
	step_end

Professeur_Movement_JoueurGauche:
	walk_left
	step_end

@ De (2, 6) à la sortie sud de Rosyères (9, 19) : colonne 2 vers le bas, ligne 12 vers la droite, colonne 9 vers le bas
Professeur_Movement_VersBourgEnVol:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

@ De (2, 14) à l'escalier caché (2, 16)
Professeur_Movement_DansEscalier:
	walk_down
	walk_down
	step_end

@ Du point (2, 6) au joueur sur la ligne 6, puis du joueur à la sortie sud (9, 19)
Professeur_Movement_Vient8:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	step_end

Professeur_Movement_Part8:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

Professeur_Movement_Vient9:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	step_end

Professeur_Movement_Part9:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

Professeur_Movement_Vient10:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	step_end

Professeur_Movement_Part10:
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

Professeur_Movement_Vient11:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	step_end

Professeur_Movement_Part11:
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

Professeur_Movement_Vient12:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	step_end

Professeur_Movement_Part12:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

@ ---------- Textes ----------

Professeur_Text_Pshit:
	.string "Pshhhit, pshiiit!\p"
	.string "Toi, là! Viens me voir!$"

Professeur_Text_PshitVient:
	.string "Pshhhit, pshiiit!\p"
	.string "Toi, là! Tu ne m'as pas entendu?\n"
	.string "Bon, j'arrive!$"

Professeur_Text_SuisMoi:
	.string "Toi, là! Suis-moi!\p"
	.string "Direction BOURG-EN-VOL.\n"
	.string "Et ne traîne pas!$"

Professeur_Text_GrondeViensMeVoir:
	.string "PROF. IF: Eh! Où vas-tu comme ça?\p"
	.string "Je t'ai dit de venir me voir!$"

Professeur_Text_GrondeBourgEnVol:
	.string "PROF. IF: Eh! Pas par là!\p"
	.string "Je t'ai dit de me suivre à\n"
	.string "BOURG-EN-VOL!$"

Professeur_Text_Escalier:
	.string "Parfait, tu m'as suivi.\p"
	.string "Regarde bien, et n'en parle à\n"
	.string "personne…$"

Professeur_Text_NePasPartir:
	.string "Le PROF. IF vient de disparaître\n"
	.string "sous terre…\p"
	.string "Je ne peux pas partir comme ça!$"
