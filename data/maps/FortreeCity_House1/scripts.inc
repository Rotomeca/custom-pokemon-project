FortreeCity_House1_MapScripts::
	.byte 0

FortreeCity_House1_EventScript_Trader::
	lock
	faceplayer
	goto_if_set FLAG_FORTREE_NPC_TRADE_COMPLETED, FortreeCity_House1_EventScript_TradeCompleted
	msgbox FortreeCity_House1_Text_Offer, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GiveFortreeTerracool
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, FortreeCity_House1_EventScript_NoRoom
	setflag FLAG_FORTREE_NPC_TRADE_COMPLETED
	playfanfare MUS_OBTAIN_ITEM
	message FortreeCity_House1_Text_Received
	waitmessage
	waitfanfare
	closemessage
	call_if_eq VAR_RESULT, MON_GIVEN_TO_PC, FortreeCity_House1_EventScript_SentToPC
	msgbox FortreeCity_House1_Text_Given, MSGBOX_DEFAULT
	release
	end

FortreeCity_House1_EventScript_SentToPC::
	msgbox FortreeCity_House1_Text_SentToPC, MSGBOX_DEFAULT
	return

FortreeCity_House1_EventScript_NoRoom::
	msgbox FortreeCity_House1_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

FortreeCity_House1_EventScript_TradeCompleted::
	msgbox FortreeCity_House1_Text_GoingToMakeVolbeatStrong, MSGBOX_DEFAULT
	release
	end

FortreeCity_House1_EventScript_ExpertF::
	msgbox FortreeCity_House1_Text_TradingMemoriesWithOthers, MSGBOX_NPC
	end

FortreeCity_House1_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox FortreeCity_House1_Text_Zigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

FortreeCity_House1_Text_Offer:
	.string "Aaaah, j'en ai trop!\n"
	.string "Je ne sais plus quoi faire de ce\l"
	.string "TERRACOOL!\p"
	.string "Je ferais n'importe quoi pour lui\n"
	.string "trouver un bon dresseur! C'est un vrai\l"
	.string "cri du cœur!\p"
	.string "Alors, {PLAYER}, tu le prends?\n"
	.string "Je te le donne!$"

FortreeCity_House1_Text_Given:
	.string "Ouais, super!\p"
	.string "TROMP, bienvenue dans ta nouvelle\n"
	.string "famille!\p"
	.string "{PLAYER}, fais attention à lui!$"

FortreeCity_House1_Text_Received:
	.string "{PLAYER} reçoit un TERRACOOL!$"

FortreeCity_House1_Text_SentToPC:
	.string "Ton équipe est pleine.\n"
	.string "TERRACOOL a été envoyé au PC.$"

FortreeCity_House1_Text_NoRoom:
	.string "Ton équipe et ton PC sont pleins.\p"
	.string "Fais de la place, puis reviens me\n"
	.string "voir.$"

FortreeCity_House1_Text_GoingToMakeVolbeatStrong:
	.string "Maintenant que TROMP a trouvé un\n"
	.string "dresseur, je suis soulagé!\p"
	.string "J'espère que tu en feras un TERRACOOL\n"
	.string "très fort!$"

FortreeCity_House1_Text_TradingMemoriesWithOthers:
	.string "Echanger des POKéMON avec d'autres…\p"
	.string "C'est comme échanger ses propres\n"
	.string "souvenirs avec quelqu'un d'autre.$"

FortreeCity_House1_Text_Zigzagoon:
	.string "ZIGZATON: Zigzaaa?$"

