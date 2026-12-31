RustboroCity_House1_MapScripts::
	.byte 0

RustboroCity_House1_EventScript_Trader::
	lock
	faceplayer
	goto_if_set FLAG_RUSTBORO_NPC_TRADE_COMPLETED, RustboroCity_House1_EventScript_TradeCompleted
	msgbox RustboroCity_House1_Text_Offer, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GiveRustboroTaupikeau
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, RustboroCity_House1_EventScript_NoRoom
	setflag FLAG_RUSTBORO_NPC_TRADE_COMPLETED
	playfanfare MUS_OBTAIN_ITEM
	message RustboroCity_House1_Text_Received
	waitmessage
	waitfanfare
	closemessage
	call_if_eq VAR_RESULT, MON_GIVEN_TO_PC, RustboroCity_House1_EventScript_SentToPC
	msgbox RustboroCity_House1_Text_Given, MSGBOX_DEFAULT
	release
	end

RustboroCity_House1_EventScript_SentToPC::
	msgbox RustboroCity_House1_Text_SentToPC, MSGBOX_DEFAULT
	return

RustboroCity_House1_EventScript_NoRoom::
	msgbox RustboroCity_House1_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

RustboroCity_House1_EventScript_TradeCompleted::
	msgbox RustboroCity_House1_Text_AnyPokemonCanBeCute, MSGBOX_DEFAULT
	release
	end

RustboroCity_House1_EventScript_Hiker::
	msgbox RustboroCity_House1_Text_AllSortsOfPlaces, MSGBOX_NPC
	end

RustboroCity_House1_Text_Offer:
	.string "Hein? Mon POKéMON est mignon?\n"
	.string "Bien sûr que je le sais.\p"
	.string "Mais j'en ai un deuxième, et je ne sais\n"
	.string "plus quoi en faire.\p"
	.string "Tiens, je te le donne! Mais sois\n"
	.string "gentil avec lui.$"

RustboroCity_House1_Text_Given:
	.string "Hé hé…\n"
	.string "Prends bien soin de PIKIO.$"

RustboroCity_House1_Text_Received:
	.string "{PLAYER} reçoit un TAUPIKEAU!$"

RustboroCity_House1_Text_SentToPC:
	.string "Ton équipe est pleine.\n"
	.string "TAUPIKEAU a été envoyé au PC.$"

RustboroCity_House1_Text_NoRoom:
	.string "Ton équipe et ton PC sont pleins.\p"
	.string "Fais de la place, puis reviens me\n"
	.string "voir.$"

RustboroCity_House1_Text_AnyPokemonCanBeCute:
	.string "Tous les POKéMON peuvent être mignons\n"
	.string "s'ils sont élevés avec gentillesse.$"

RustboroCity_House1_Text_AllSortsOfPlaces:
	.string "Chaque endroit a ses types précis de\n"
	.string "POKéMON et de personnes.\p"
	.string "Je trouve ça si fascinant que je me\n"
	.string "balade un peu partout.$"

