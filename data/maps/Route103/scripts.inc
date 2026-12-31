Route103_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route103_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, Route103_OnLoad
	.byte 0

Route103_OnTransition:
	call Common_EventScript_SetupRivalGfxId
	call ProfBirch_EventScript_UpdateLocation
	call Route103_EventScript_UpdateSbireOmbre
	end

@ Le sbire du Groupe Ombre est là une fois la Team Aqua partie, s'il n'a pas été battu
Route103_EventScript_UpdateSbireOmbre::
	setflag FLAG_HIDE_ROUTE_103_SBIRE_OMBRE
	goto_if_unset FLAG_HIDE_ROUTE_110_TEAM_AQUA, Common_EventScript_NopReturn
	goto_if_defeated TRAINER_GROUPE_OMBRE_SBIRE, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_ROUTE_103_SBIRE_OMBRE
	return

Route103_EventScript_SbireOmbre::
	lock
	faceplayer
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	msgbox Route103_Text_SbireOmbreIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_GROUPE_OMBRE_SBIRE, Route103_Text_SbireOmbreDefeated
	msgbox Route103_Text_SbireOmbreTsss, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE103_SBIRE_OMBRE, Route103_Movement_SbireOmbreLeave
	waitmovement 0
	removeobject LOCALID_ROUTE103_SBIRE_OMBRE
	setflag FLAG_HIDE_ROUTE_103_SBIRE_OMBRE
	release
	end

Route103_Movement_SbireOmbreLeave:
	walk_down
	walk_down
	walk_down
	step_end

Route103_OnLoad:
	call_if_set FLAG_SYS_GAME_CLEAR, Route103_EventScript_OpenAlteringCave
	end

Route103_EventScript_OpenAlteringCave::
	setmetatile 45, 5, METATILE_General_CaveEntrance_Top, TRUE
	setmetatile 45, 6, METATILE_General_CaveEntrance_Bottom, FALSE
	return

Route103_EventScript_Rival::
	lockall
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, Route103_EventScript_RivalMay
	goto_if_eq VAR_RESULT, FEMALE, Route103_EventScript_RivalBrendan
	end

Route103_EventScript_RivalMay::
	msgbox Route103_Text_MayRoute103Pokemon, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_MAY, TRUE
	applymovement LOCALID_ROUTE103_RIVAL, Common_Movement_FacePlayer
	waitmovement 0
	applymovement LOCALID_ROUTE103_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_ROUTE103_RIVAL, Common_Movement_Delay48
	waitmovement 0
	msgbox Route103_Text_MayLetsBattle, MSGBOX_DEFAULT
	call_if_unset FLAG_RECEIVED_RIVAL_FAKEMON, Route103_EventScript_MayGivesFakemon
	switch VAR_STARTER_MON
	case 0, Route103_EventScript_StartMayBattleTreecko
	case 1, Route103_EventScript_StartMayBattleTorchic
	case 2, Route103_EventScript_StartMayBattleMudkip
	end

Route103_EventScript_RivalBrendan::
	msgbox Route103_Text_BrendanRoute103Pokemon, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	applymovement LOCALID_ROUTE103_RIVAL, Common_Movement_FacePlayer
	waitmovement 0
	applymovement LOCALID_ROUTE103_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_ROUTE103_RIVAL, Common_Movement_Delay48
	waitmovement 0
	msgbox Route103_Text_BrendanLetsBattle, MSGBOX_DEFAULT
	call_if_unset FLAG_RECEIVED_RIVAL_FAKEMON, Route103_EventScript_BrendanGivesFakemon
	switch VAR_STARTER_MON
	case 0, Route103_EventScript_StartBrendanBattleTreecko
	case 1, Route103_EventScript_StartBrendanBattleTorchic
	case 2, Route103_EventScript_StartBrendanBattleMudkip
	end

Route103_EventScript_MayGivesFakemon::
	msgbox Route103_Text_MayGift, MSGBOX_DEFAULT
	goto Route103_EventScript_GiveFakemon
	end

Route103_EventScript_BrendanGivesFakemon::
	msgbox Route103_Text_BrendanGift, MSGBOX_DEFAULT
	goto Route103_EventScript_GiveFakemon
	end

@ Starter Plante -> Fectre (Feu), Feu -> Geneau (Eau), Eau -> Acéteau (Plante)
Route103_EventScript_GiveFakemon::
	setvar VAR_0x8004, SPECIES_FECTRE
	call_if_eq VAR_STARTER_MON, 1, Route103_EventScript_FakemonGeneau
	call_if_eq VAR_STARTER_MON, 2, Route103_EventScript_FakemonAceteau
	setvar VAR_0x8005, 2 @ SHINY_MODE_NEVER
	random 2
	call_if_eq VAR_RESULT, 0, Route103_EventScript_FakemonShiny
	givemon VAR_0x8004, 5, ball=BALL_STRANGE, abilityNum=0, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, shinyMode=VAR_0x8005
	setflag FLAG_RECEIVED_RIVAL_FAKEMON
	bufferspeciesname STR_VAR_1, VAR_0x8004
	playfanfare MUS_OBTAIN_ITEM
	msgbox Route103_Text_ReceivedFakemon, MSGBOX_DEFAULT
	waitfanfare
	return

Route103_EventScript_FakemonGeneau::
	setvar VAR_0x8004, SPECIES_GENEAU
	return

Route103_EventScript_FakemonAceteau::
	setvar VAR_0x8004, SPECIES_ACETEAU
	return

Route103_EventScript_FakemonShiny::
	setvar VAR_0x8005, 0 @ SHINY_MODE_ALWAYS
	return

Route103_Text_MayGift:
	.string "FLORA: Attends! Tu n'as qu'un\n"
	.string "POKéMON?\p"
	.string "Les combats de DRESSEUR sont en\n"
	.string "2 contre 2!\p"
	.string "Tiens, prends celui-là!$"

Route103_Text_BrendanGift:
	.string "BRICE: Attends! Tu n'as qu'un\n"
	.string "POKéMON?\p"
	.string "Les combats de DRESSEUR sont en\n"
	.string "2 contre 2!\p"
	.string "Tiens, prends celui-là!$"

Route103_Text_ReceivedFakemon:
	.string "{PLAYER} reçoit {STR_VAR_1}!$"

Route103_EventScript_StartMayBattleTreecko::
	trainerbattle_no_intro TRAINER_MAY_ROUTE_103_TREECKO, Route103_Text_MayDefeated
	goto Route103_EventScript_AfterMayBattle
	end

Route103_EventScript_StartMayBattleTorchic::
	trainerbattle_no_intro TRAINER_MAY_ROUTE_103_TORCHIC, Route103_Text_MayDefeated
	goto Route103_EventScript_AfterMayBattle
	end

Route103_EventScript_StartMayBattleMudkip::
	trainerbattle_no_intro TRAINER_MAY_ROUTE_103_MUDKIP, Route103_Text_MayDefeated
	goto Route103_EventScript_AfterMayBattle
	end

Route103_EventScript_StartBrendanBattleTreecko::
	trainerbattle_no_intro TRAINER_BRENDAN_ROUTE_103_TREECKO, Route103_Text_BrendanDefeated
	goto Route103_EventScript_AfterBrendanBattle
	end

Route103_EventScript_StartBrendanBattleTorchic::
	trainerbattle_no_intro TRAINER_BRENDAN_ROUTE_103_TORCHIC, Route103_Text_BrendanDefeated
	goto Route103_EventScript_AfterBrendanBattle
	end

Route103_EventScript_StartBrendanBattleMudkip::
	trainerbattle_no_intro TRAINER_BRENDAN_ROUTE_103_MUDKIP, Route103_Text_BrendanDefeated
	goto Route103_EventScript_AfterBrendanBattle
	end

Route103_EventScript_AfterMayBattle::
	msgbox Route103_Text_MayTimeToHeadBack, MSGBOX_DEFAULT
	goto Route103_EventScript_RivalExit
	end

Route103_EventScript_AfterBrendanBattle::
	msgbox Route103_Text_BrendanTimeToHeadBack, MSGBOX_DEFAULT
	goto Route103_EventScript_RivalExit
	end

Route103_EventScript_RivalExit::
	closemessage
	switch VAR_FACING
	case DIR_SOUTH, Route103_EventScript_RivalExitFacingSouth
	case DIR_NORTH, Route103_EventScript_RivalExitFacingNorth
	case DIR_WEST, Route103_EventScript_RivalExitFacingEastOrWest
	case DIR_EAST, Route103_EventScript_RivalExitFacingEastOrWest
	end

Route103_EventScript_RivalExitFacingNorth::
	applymovement LOCALID_PLAYER, Route103_Movement_WatchRivalExitFacingNorth
	applymovement LOCALID_ROUTE103_RIVAL, Route103_Movement_RivalExitFacingNorth1
	waitmovement 0
	playse SE_LEDGE
	applymovement LOCALID_ROUTE103_RIVAL, Route103_Movement_RivalExitFacingNorth2
	waitmovement 0
	goto Route103_EventScript_RivalEnd
	end

Route103_EventScript_RivalExitFacingEastOrWest::
	applymovement LOCALID_PLAYER, Route103_Movement_WatchRivalExitFacingEastOrWest
	applymovement LOCALID_ROUTE103_RIVAL, Route103_Movement_RivalExit1
	waitmovement 0
	playse SE_LEDGE
	applymovement LOCALID_ROUTE103_RIVAL, Route103_Movement_RivalExit2
	waitmovement 0
	goto Route103_EventScript_RivalEnd
	end

Route103_EventScript_RivalExitFacingSouth::
	applymovement LOCALID_ROUTE103_RIVAL, Route103_Movement_RivalExit1
	waitmovement 0
	playse SE_LEDGE
	applymovement LOCALID_ROUTE103_RIVAL, Route103_Movement_RivalExit2
	waitmovement 0
	goto Route103_EventScript_RivalEnd
	end

Route103_EventScript_RivalEnd::
	removeobject LOCALID_ROUTE103_RIVAL
	setvar VAR_BIRCH_LAB_STATE, 4
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	setflag FLAG_DEFEATED_RIVAL_ROUTE103
	setvar VAR_OLDALE_RIVAL_STATE, 1
	clearflag FLAG_HIDE_OLDALE_TOWN_RIVAL
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

Route103_Movement_RivalExitFacingNorth1:
	walk_left
	walk_down
	step_end

Route103_Movement_RivalExitFacingNorth2:
	jump_2_down
	delay_16
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

Route103_Movement_WatchRivalExitFacingNorth:
	delay_16
	delay_4
	walk_in_place_faster_left
	delay_16
	walk_in_place_faster_down
	step_end

Route103_Movement_RivalExit1:
	walk_down
	step_end

Route103_Movement_RivalExit2:
	jump_2_down
	delay_16
	walk_down
	walk_down
	walk_down
	step_end

Route103_Movement_WatchRivalExitFacingEastOrWest:
	delay_16
	walk_in_place_faster_down
	step_end

Route103_EventScript_Boy::
	msgbox Route103_Text_ShouldHaveBroughtPotion, MSGBOX_NPC
	end

Route103_EventScript_Man::
	msgbox Route103_Text_ShortcutToOldale, MSGBOX_NPC
	end

Route103_EventScript_RouteSign::
	msgbox Route103_Text_RouteSign, MSGBOX_SIGN
	end

Route103_EventScript_Daisy::
	goto_if_set FLAG_HIDE_ROUTE_110_TEAM_AQUA, Route103_EventScript_DaisyShadow
	trainerbattle_single TRAINER_DAISY, Route103_Text_DaisyIntro, Route103_Text_DaisyDefeated
	msgbox Route103_Text_DaisyPostBattle, MSGBOX_AUTOCLOSE
	end

@ Après le départ de la Team Aqua, Nina a reçu un Pokémon du sbire du Groupe Ombre
Route103_EventScript_DaisyShadow::
	trainerbattle_single TRAINER_DAISY_OMBRE, Route103_Text_DaisyShadowIntro, Route103_Text_DaisyDefeated
	msgbox Route103_Text_DaisyPostBattle, MSGBOX_AUTOCLOSE
	end

Route103_EventScript_Amy::
	trainerbattle_double TRAINER_AMY_AND_LIV_1, Route103_Text_AmyIntro, Route103_Text_AmyDefeated, Route103_Text_AmyNotEnoughPokemon, Route102_EventScript_AmyRegisterMatchCallAfterBattle
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route102_EventScript_AmyRematch
	msgbox Route103_Text_AmyPostBattle, MSGBOX_AUTOCLOSE
	end

Route102_EventScript_AmyRegisterMatchCallAfterBattle::
	msgbox Route103_Text_AmyLivRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_AMY_AND_LIV_1
	release
	end

Route102_EventScript_AmyRematch::
	trainerbattle_rematch_double TRAINER_AMY_AND_LIV_1, Route103_Text_AmyRematchIntro, Route103_Text_AmyRematchDefeated, Route103_Text_AmyRematchNotEnoughPokemon
	msgbox Route103_Text_AmyRematchPostBattle, MSGBOX_AUTOCLOSE
	end

Route103_EventScript_Liv::
	trainerbattle_double TRAINER_AMY_AND_LIV_1, Route103_Text_LivIntro, Route103_Text_LivDefeated, Route103_Text_LivNotEnoughPokemon, Route102_EventScript_LivRegisterMatchCallAfterBattle
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route102_EventScript_LivRematch
	msgbox Route103_Text_LivPostBattle, MSGBOX_AUTOCLOSE
	end

Route102_EventScript_LivRegisterMatchCallAfterBattle::
	msgbox Route103_Text_AmyLivRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_AMY_AND_LIV_1
	release
	end

Route102_EventScript_LivRematch::
	trainerbattle_rematch_double TRAINER_AMY_AND_LIV_1, Route103_Text_LivRematchIntro, Route103_Text_LivRematchDefeated, Route103_Text_LivRematchNotEnoughPokemon
	msgbox Route103_Text_LivRematchPostBattle, MSGBOX_AUTOCLOSE
	end

Route103_EventScript_Andrew::
	trainerbattle_single TRAINER_ANDREW, Route103_Text_AndrewIntro, Route103_Text_AndrewDefeated
	msgbox Route103_Text_AndrewPostBattle, MSGBOX_AUTOCLOSE
	end

Route103_EventScript_Miguel::
	trainerbattle_single TRAINER_MIGUEL_1, Route103_Text_MiguelIntro, Route103_Text_MiguelDefeated, Route102_EventScript_MiguelRegisterMatchCallAfterBattle
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route103_EventScript_MiguelRematch
	msgbox Route103_Text_MiguelPostBattle, MSGBOX_DEFAULT
	release
	end

Route102_EventScript_MiguelRegisterMatchCallAfterBattle::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route103_Text_MiguelRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_MIGUEL_1
	release
	end

Route103_EventScript_MiguelRematch::
	trainerbattle_rematch TRAINER_MIGUEL_1, Route103_Text_MiguelRematchIntro, Route103_Text_MiguelRematchDefeated
	msgbox Route103_Text_MiguelRematchPostBattle, MSGBOX_AUTOCLOSE
	end

Route103_EventScript_Marcos::
	trainerbattle_single TRAINER_MARCOS, Route103_Text_MarcosIntro, Route103_Text_MarcosDefeated
	msgbox Route103_Text_MarcosPostBattle, MSGBOX_AUTOCLOSE
	end

Route103_EventScript_Rhett::
	trainerbattle_single TRAINER_RHETT, Route103_Text_RhettIntro, Route103_Text_RhettDefeated
	msgbox Route103_Text_RhettPostBattle, MSGBOX_AUTOCLOSE
	end

Route103_EventScript_Pete::
	trainerbattle_single TRAINER_PETE, Route103_Text_PeteIntro, Route103_Text_PeteDefeated
	msgbox Route103_Text_PetePostBattle, MSGBOX_AUTOCLOSE
	end

Route103_EventScript_Isabelle::
	trainerbattle_single TRAINER_ISABELLE, Route103_Text_IsabelleIntro, Route103_Text_IsabelleDefeated
	msgbox Route103_Text_IsabellePostBattle, MSGBOX_AUTOCLOSE
	end

Route103_Text_MayRoute103Pokemon:
	.string "FLORA: Voyons… Les POKéMON trouvés\n"
	.string "sur la ROUTE 103 comprennent…$"

Route103_Text_MayLetsBattle:
	.string "Oh, salut {PLAYER}{KUN}!\p"
	.string "… Oh, je vois. Mon père t'a fait cadeau\n"
	.string "d'un POKéMON.\p"
	.string "Puisqu'on est là, on n'a qu'à se faire\n"
	.string "un petit combat!\p"
	.string "Je vais te montrer ce que c'est qu'être\n"
	.string "un DRESSEUR.$"

Route103_Text_MayDefeated:
	.string "Waouh! C'était génial!\n"
	.string "{PLAYER}{KUN}, tu as beaucoup de talent!$"

Route103_Text_MayTimeToHeadBack:
	.string "FLORA: Maintenant, je crois savoir\n"
	.string "pourquoi mon père garde un œil sur toi.\p"
	.string "C'est vrai, tu viens juste d'avoir ce\n"
	.string "POKéMON et il t'aime déjà.\p"
	.string "Tu peux peut-être nouer des liens avec\n"
	.string "n'importe quel type de POKéMON.\p"
	.string "Bon, il est temps de retourner au\n"
	.string "LABO.$"

Route103_Text_BrendanRoute103Pokemon:
	.string "BRICE: OK! Alors c'est celui-ci et\n"
	.string "celui-là qui vivent sur la ROUTE 103…$"

Route103_Text_BrendanLetsBattle:
	.string "Hé, c'est {PLAYER}!\p"
	.string "… Oh, super, papa t'a donné un POKéMON.\p"
	.string "Puisqu'on est là, pourquoi ne pas se\n"
	.string "faire un petit combat?\p"
	.string "Je vais t'apprendre ce que c'est que\n"
	.string "d'être DRESSEUR!$"

Route103_Text_BrendanDefeated:
	.string "Hum, {PLAYER}, t'es pas si minable que ça.$"

Route103_Text_BrendanTimeToHeadBack:
	.string "BRICE: Ça y est, je sais.\n"
	.string "Maintenant, je sais pourquoi mon père\l"
	.string "garde un œil sur toi.\p"
	.string "Regarde, ton POKéMON t'aime déjà, alors\n"
	.string "que tu viens juste de l'avoir.\p"
	.string "{PLAYER}, il me semble que tu peux nouer\n"
	.string "des liens avec n'importe quel POKéMON.\p"
	.string "On devrait retourner au LABO.$"

Route103_Text_ShouldHaveBroughtPotion:
	.string "Mon POKéMON est terriblement fatigué…\n"
	.string "J'aurais dû apporter une POTION…$"

Route103_Text_ShortcutToOldale:
	.string "Si tu traverses la mer ici, tu trouveras\n"
	.string "un raccourci pour ROSYERES.\p"
	.string "Hum, hum… Utile, hein?$"

Route103_Text_RouteSign:
	.string "ROUTE 103\n"
	.string "{DOWN_ARROW} ROSYERES$"

Route103_Text_SbireOmbreIntro:
	.string "Hé! Tu m'empêches de faire mon boulot!$"

Route103_Text_SbireOmbreDefeated:
	.string "Rah ouais!$"

Route103_Text_SbireOmbreTsss:
	.string "Tsssss…$"

Route103_Text_DaisyShadowIntro:
	.string "Ce type était louche, mais il m'a donné\n"
	.string "un nouveau POKéMON, on essaye?$"
