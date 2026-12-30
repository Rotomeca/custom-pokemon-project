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

@ Célébi purifie un Pokémon Obscur de l'équipe ou du PC. Il faut que sa jauge soit vide.
@ Rayquaza et Sylveroy demandent en plus un Kraknoix, Vibraninf ou Libégon aux yeux dorés dans l'équipe.
Purification_EventScript_Choisir::
	msgbox Purification_Text_Purifier, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Purification_EventScript_Fin
	chooseboxmon SELECT_PC_MON_PURIFY
	waitstate
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, Purification_EventScript_Fin
	special GetSelectedMonNicknameAndSpecies
	specialvar VAR_RESULT, GetPurifyBlockReason
	switch VAR_RESULT
	case 1, Purification_EventScript_Impossible @ PURIFY_NOT_SHADOW
	case 2, Purification_EventScript_JaugePleine @ PURIFY_GAUGE_NOT_EMPTY
	case 3, Purification_EventScript_YeuxDores @ PURIFY_NEEDS_GOLDEN_EYES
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

Purification_EventScript_JaugePleine::
	msgbox Purification_Text_JaugePleine, MSGBOX_DEFAULT
	release
	end

Purification_EventScript_YeuxDores::
	msgbox Purification_Text_YeuxDores, MSGBOX_DEFAULT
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

Purification_Text_JaugePleine:
	.string "Le cœur de {STR_VAR_1} ne s'est pas\n"
	.string "encore assez ouvert.\p"
	.string "Fais-le combattre, marche avec lui\n"
	.string "ou utilise des PARFUMS, puis reviens.$"

Purification_Text_YeuxDores:
	.string "Je ne peux pas purifier {STR_VAR_1}\n"
	.string "tout seul.\p"
	.string "Il me faut un KRAKNOIX, un VIBRANINF\n"
	.string "ou un LIBÉGON aux yeux dorés dans\l"
	.string "ton équipe.$"

@ Appel du Prof. If après le premier Obscur autre que Mordudor (même sans être jamais allé au labo).
Purification_EventScript_AppelCelebi::
	lockall
	setflag FLAG_CELEBI_CALL_DONE
	clearflag FLAG_CELEBI_CALL_PENDING
	clearflag FLAG_HIDE_SECRET_LAB_CELEBI
	playse SE_PIN
	msgbox Purification_Text_AppelDebut, MSGBOX_DEFAULT
	goto_if_set FLAG_RECEIVED_MORDUDOR_OBSCUR, Purification_EventScript_AppelDejaVenu
	msgbox Purification_Text_AppelJamaisVenu, MSGBOX_DEFAULT
	releaseall
	end

Purification_EventScript_AppelDejaVenu::
	msgbox Purification_Text_AppelDejaVenu, MSGBOX_DEFAULT
	releaseall
	end

Purification_Text_AppelDebut:
	.string "…Allô? C'est le PROF. IF!\p"
	.string "J'ai enfin trouvé! Un CÉLÉBI peut\n"
	.string "purifier les POKéMON OBSCURS.\p"
	.string "Il est dans mon labo, à BOURG-EN-VOL.$"

Purification_Text_AppelDejaVenu:
	.string "Amène-lui un POKéMON OBSCUR dont le\n"
	.string "cœur est ouvert, dans ton équipe ou\l"
	.string "ton PC.$"

Purification_Text_AppelJamaisVenu:
	.string "Tu n'es encore jamais venu? Viens\n"
	.string "me voir, j'ai aussi un POKéMON à te\l"
	.string "confier.\p"
	.string "Le cœur de ses semblables s'ouvre\n"
	.string "peu à peu. Dépêche-toi!$"
