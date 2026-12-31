@ Le Voyageur (design §8). Combat 1 : après Roxanne, à Mérouville.
@ - Voyageur_EventScript_SortieArene : scène à la sortie de l'arène (OnFrame de RustboroCity, VAR_VOYAGEUR_STATE = 1)
@   Le Voyageur est déjà là à l'arrivée : Voyageur_EventScript_ShowAtGym efface son flag de masquage au chargement de la carte.
@ - Voyageur_EventScript_Centre1     : le Voyageur au Centre POKéMON (objet de RustboroCity_PokemonCenter_1F)
@   Après sa défaite et son cadeau : fondu au noir, il disparaît du Centre.

@ Appelé au chargement de Mérouville (OnTransition) : le Voyageur est déjà devant l'arène à l'arrivée du joueur
Voyageur_EventScript_ShowAtGym::
	clearflag FLAG_HIDE_RUSTBORO_CITY_VOYAGEUR
	return

Voyageur_EventScript_SortieArene::
	lockall
	delay 30
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_VOYAGEUR, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox Voyageur_Text_Presentation, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_RUSTBORO_VOYAGEUR, Voyageur_Movement_StepDown
	waitmovement 0
	msgbox Voyageur_Text_Oh, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_RUSTBORO_VOYAGEUR, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox Voyageur_Text_Scientifique, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_RUSTBORO_VOYAGEUR, Voyageur_Movement_WalkToPokemonCenter
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_RUSTBORO_VOYAGEUR
	setflag FLAG_HIDE_RUSTBORO_CITY_VOYAGEUR
	clearflag FLAG_HIDE_RUSTBORO_PKMN_CENTER_VOYAGEUR
	setvar VAR_VOYAGEUR_STATE, 2
	releaseall
	end

@ Un pas vers le bas : le Voyageur est à (27, 21) et le joueur sort de l'arène en (27, 20)
Voyageur_Movement_StepDown:
	walk_down
	step_end

@ De (27, 22) vers le Centre POKéMON : il sort de l'écran par le bas (case y = 26), puis fait 2 pas de plus avant la fin de la scène
Voyageur_Movement_WalkToPokemonCenter:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

Voyageur_EventScript_Centre1::
	lock
	faceplayer
	goto_if_defeated TRAINER_VOYAGEUR_1, Voyageur_EventScript_Centre1Apres
	msgbox Voyageur_Text_PretAffrontement, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Voyageur_EventScript_Centre1Refus
	special HealPlayerParty
	specialvar VAR_RESULT, GetGrandpaMonInParty
	call_if_eq VAR_RESULT, TRUE, Voyageur_EventScript_VoitKraknoix
	call_if_eq VAR_RESULT, FALSE, Voyageur_EventScript_SansKraknoix
	trainerbattle_no_intro TRAINER_VOYAGEUR_1, Voyageur_Text_Defaite
	goto Voyageur_EventScript_Cadeau1
	end

Voyageur_EventScript_VoitKraknoix::
	msgbox Voyageur_Text_VoitKraknoix, MSGBOX_DEFAULT
	closemessage
	return

Voyageur_EventScript_SansKraknoix::
	msgbox Voyageur_Text_SansKraknoix, MSGBOX_DEFAULT
	closemessage
	return

Voyageur_EventScript_Centre1Refus::
	msgbox Voyageur_Text_Refus, MSGBOX_DEFAULT
	release
	end

Voyageur_EventScript_Centre1Apres::
	goto Voyageur_EventScript_Cadeau1
	end

Voyageur_EventScript_Cadeau1::
	goto_if_set FLAG_VOYAGEUR_1_SPEECH_DONE, Voyageur_EventScript_Cadeau1Donner
	msgbox Voyageur_Text_Cadeau, MSGBOX_DEFAULT
	setflag FLAG_VOYAGEUR_1_SPEECH_DONE
Voyageur_EventScript_Cadeau1Donner::
	specialvar VAR_RESULT, GiveVoyageurSepiatop
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Voyageur_EventScript_PasDePlace
	setflag FLAG_RECEIVED_VOYAGEUR_1
	playfanfare MUS_OBTAIN_ITEM
	message Voyageur_Text_RecuSepiatop
	waitmessage
	waitfanfare
	closemessage
	call_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Voyageur_EventScript_EnvoyeAuPC
	msgbox Voyageur_Text_AProchaineArene, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_RUSTBORO_PKMN_CENTER_VOYAGEUR
	setflag FLAG_HIDE_RUSTBORO_PKMN_CENTER_VOYAGEUR
	delay 30
	fadescreen FADE_FROM_BLACK
	release
	end

Voyageur_EventScript_EnvoyeAuPC::
	msgbox Voyageur_Text_EnvoyeAuPC, MSGBOX_DEFAULT
	return

Voyageur_EventScript_PasDePlace::
	msgbox Voyageur_Text_PasDePlace, MSGBOX_DEFAULT
	release
	end

Voyageur_Text_Presentation:
	.string "Je t'attendais, {PLAYER}.\p"
	.string "Je suis le VOYAGEUR.\n"
	.string "Ton grand-père et moi étions amis.\p"
	.string "Je te propose de venir m'affronter\n"
	.string "après chaque ARÈNE.\p"
	.string "Tu auras droit à de superbes\n"
	.string "récompenses.\p"
	.string "Prépare-toi bien, par contre.\p"
	.string "Je t'attendrai au CENTRE POKéMON.$"

Voyageur_Text_Oh:
	.string "Oh!$"

Voyageur_Text_Scientifique:
	.string "À partir de là, il n'y a plus trop\n"
	.string "de POKéMON venant d'autres régions.\p"
	.string "Je me demande bien pourquoi…\p"
	.string "Je crois avoir vu un scientifique\n"
	.string "un peu louche à Rosière.$"

Voyageur_Text_PretAffrontement:
	.string "Tu es prêt pour l'affrontement?$"

Voyageur_Text_Refus:
	.string "Prends ton temps.\n"
	.string "Je ne bouge pas.$"

Voyageur_Text_VoitKraknoix:
	.string "Tiens! Tu utilises le {STR_VAR_1}\n"
	.string "de ton grand-père.\p"
	.string "Voyons s'il est assez fort!$"

@ Variante si la lignée dorée n'est pas dans l'équipe
Voyageur_Text_SansKraknoix:
	.string "Allons-y!\n"
	.string "Montre-moi ce que tu vaux.$"

Voyageur_Text_Defaite:
	.string "Ce fut un beau combat!$"

Voyageur_Text_Cadeau:
	.string "Tiens, prends ce POKéMON.\n"
	.string "J'espère qu'il t'aidera.\p"
	.string "Sa Méga-Évolution est particulière-\n"
	.string "ment puissante dans cette région.\p"
	.string "Je te donnerai sa gemme quand tu\n"
	.string "auras le Méga-Bracelet.$"

Voyageur_Text_RecuSepiatop:
	.string "{PLAYER} reçoit un SEPIATOP!$"

Voyageur_Text_EnvoyeAuPC:
	.string "Ton équipe est pleine.\n"
	.string "SEPIATOP a été envoyé au PC.$"

Voyageur_Text_PasDePlace:
	.string "Ton équipe et ton PC sont pleins.\p"
	.string "Fais de la place, puis reviens me\n"
	.string "voir.$"

Voyageur_Text_AProchaineArene:
	.string "On se reverra après ta prochaine\n"
	.string "ARÈNE, {PLAYER}.$"
