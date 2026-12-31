@ Les 2 voyous de Poigne-Ville (quête de la vieille dame, voir slateport_granny.inc).
@ Chacun possède un Pokémon Obscur donné par « un gars » : Coxy (n°4) et Osselait (n°5).
@
@ Après le combat, le voyou parle puis s'enfuit : son flag « battu » le cache à chaque chargement de la map.
@ À rattacher dans Porymap : évènements 37 (5, 52) et 38 (10, 37) de Poigne-Ville

SlateportCity_EventScript_Thug1::
	trainerbattle_single TRAINER_SLATEPORT_THUG_1, SlateportCity_Text_Thug1Intro, SlateportCity_Text_Thug1Defeat, SlateportCity_EventScript_Thug1Flee
	msgbox SlateportCity_Text_Thug1Flee, MSGBOX_AUTOCLOSE
	end

SlateportCity_EventScript_Thug1Flee::
	msgbox SlateportCity_Text_Thug1Flee, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, LOCALID_SLATEPORT_THUG_1
	special SetObjectIgnoreCollision
	applymovement LOCALID_SLATEPORT_THUG_1, SlateportCity_Movement_Thug1Flee
	waitmovement 0
	removeobject LOCALID_SLATEPORT_THUG_1
	setflag FLAG_DEFEATED_SLATEPORT_THUG_1
	releaseall
	end

SlateportCity_Movement_Thug1Flee:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

SlateportCity_EventScript_Thug2::
	trainerbattle_single TRAINER_SLATEPORT_THUG_2, SlateportCity_Text_Thug2Intro, SlateportCity_Text_Thug2Defeat, SlateportCity_EventScript_Thug2Flee
	msgbox SlateportCity_Text_Thug2Flee, MSGBOX_AUTOCLOSE
	end

SlateportCity_EventScript_Thug2Flee::
	msgbox SlateportCity_Text_Thug2Flee, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, LOCALID_SLATEPORT_THUG_2
	special SetObjectIgnoreCollision
	applymovement LOCALID_SLATEPORT_THUG_2, SlateportCity_Movement_Thug2Flee
	waitmovement 0
	removeobject LOCALID_SLATEPORT_THUG_2
	setflag FLAG_DEFEATED_SLATEPORT_THUG_2
	releaseall
	end

SlateportCity_Movement_Thug2Flee:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

SlateportCity_Text_Thug1Intro:
	.string "Quoi, tu veux quoi toi?\p"
	.string "Un gars nous a donné un\n"
	.string "Pokémon super balèze!$"

SlateportCity_Text_Thug1Defeat:
	.string "Mince! On m'a eu!$"

SlateportCity_Text_Thug1Flee:
	.string "Raaaaaah!\p"
	.string "Je savais que ce Coxy\n"
	.string "était nul!$"

SlateportCity_Text_Thug2Intro:
	.string "Wesh wesh!\n"
	.string "Ici on fait la loi!\p"
	.string "Un gars nous a donné un Pokémon\n"
	.string "super fort!\p"
	.string "On va te mettre la “zermi”!$"

SlateportCity_Text_Thug2Defeat:
	.string "Wesh wesh...\n"
	.string "Comment ça!?$"

SlateportCity_Text_Thug2Flee:
	.string "Mais d'où?\p"
	.string "On va retrouver le gars et lui\n"
	.string "mettre la tête au carré!$"
