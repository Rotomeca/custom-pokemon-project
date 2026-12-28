@ Purification des Pokémon obscurs.
@ À attacher dans Porymap :
@   Purification_EventScript_Gardien : donne le Snatcheur (PNJ)
@   Purification_EventScript_Pierre  : purifie un Pokémon (panneau ou objet)
@   Purification_EventScript_Provisoire : les deux à la fois (PNJ de test)

Purification_EventScript_Gardien::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, Purification_EventScript_GardienDonne
	release
	end

Purification_EventScript_GardienDonne::
	checkitem ITEM_SNAG_MACHINE
	goto_if_eq VAR_RESULT, TRUE, Purification_EventScript_GardienDejaDonne
	msgbox Purification_Text_Gardien, MSGBOX_DEFAULT
	giveitem ITEM_SNAG_MACHINE
	msgbox Purification_Text_GardienExplication, MSGBOX_DEFAULT
	release
	end

Purification_EventScript_GardienDejaDonne::
	msgbox Purification_Text_GardienExplication, MSGBOX_DEFAULT
	release
	end

Purification_EventScript_Pierre::
	lock
	goto Purification_EventScript_Choisir

Purification_EventScript_Provisoire::
	lock
	faceplayer
	checkitem ITEM_SNAG_MACHINE
	goto_if_eq VAR_RESULT, TRUE, Purification_EventScript_Choisir
	goto Purification_EventScript_GardienDonne

Purification_EventScript_Choisir::
	msgbox Purification_Text_Purifier, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Purification_EventScript_Fin
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, Purification_EventScript_Fin
	special CanPurifyChosenMon
	goto_if_eq VAR_RESULT, FALSE, Purification_EventScript_Impossible
	bufferpartymonnick STR_VAR_1, VAR_0x8004
	msgbox Purification_Text_Commence, MSGBOX_DEFAULT
	fadescreen FADE_TO_WHITE
	playse SE_SHINY
	delay 60
	special PurifyChosenMon
	fadescreen FADE_FROM_WHITE
	playfanfare MUS_EVOLVED
	message Purification_Text_Purifie
	waitmessage
	waitfanfare
	waitbuttonpress
Purification_EventScript_Fin::
	release
	end

Purification_EventScript_Impossible::
	msgbox Purification_Text_Impossible, MSGBOX_DEFAULT
	release
	end

Purification_Text_Gardien:
	.string "Des POKéMON au cœur fermé rôdent\n"
	.string "dans la région.\p"
	.string "Prends ceci. Il permet de capturer\n"
	.string "un POKéMON OBSCUR à son DRESSEUR.$"

Purification_Text_GardienExplication:
	.string "Le SNATCHEUR ne fonctionne que sur\n"
	.string "les POKéMON OBSCURS.\p"
	.string "Quand son cœur s'ouvre, ramène-le\n"
	.string "pour le purifier.$"

Purification_Text_Purifier:
	.string "Veux-tu purifier un POKéMON?$"

Purification_Text_Commence:
	.string "Une douce lumière entoure\n"
	.string "{STR_VAR_1}…$"

Purification_Text_Purifie:
	.string "Le cœur de {STR_VAR_1}\n"
	.string "s'est rouvert!$"

Purification_Text_Impossible:
	.string "Ce POKéMON ne peut pas être purifié.\p"
	.string "Seul un POKéMON OBSCUR dont le cœur\n"
	.string "s'est ouvert peut l'être.$"
