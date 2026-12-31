PacifidlogTown_House3_MapScripts::
	.byte 0

PacifidlogTown_House3_EventScript_Trader::
	lock
	faceplayer
	goto_if_set FLAG_PACIFIDLOG_NPC_TRADE_COMPLETED, PacifidlogTown_House3_EventScript_TradeCompleted
	msgbox PacifidlogTown_House3_Text_Offer, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GivePacifidlogPoltchageist
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, PacifidlogTown_House3_EventScript_NoRoom
	setflag FLAG_PACIFIDLOG_NPC_TRADE_COMPLETED
	playfanfare MUS_OBTAIN_ITEM
	message PacifidlogTown_House3_Text_Received
	waitmessage
	waitfanfare
	closemessage
	call_if_eq VAR_RESULT, MON_GIVEN_TO_PC, PacifidlogTown_House3_EventScript_SentToPC
	msgbox PacifidlogTown_House3_Text_Given, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House3_EventScript_SentToPC::
	msgbox PacifidlogTown_House3_Text_SentToPC, MSGBOX_DEFAULT
	return

PacifidlogTown_House3_EventScript_NoRoom::
	msgbox PacifidlogTown_House3_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House3_EventScript_TradeCompleted::
	msgbox PacifidlogTown_House3_Text_ReallyWantedToGetBagon, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House3_EventScript_Girl::
	msgbox PacifidlogTown_House3_Text_IsThatAPokedex, MSGBOX_NPC
	end

PacifidlogTown_House3_Text_Offer:
	.string "Regarde-moi ce POLTCHAGEIST!\p"
	.string "Je l'ai trouvé hier pour fêter mon\n"
	.string "anniversaire, mais j'en ai déjà un!\p"
	.string "Il te plaît, on dirait!\n"
	.string "Comme je te comprends…\p"
	.string "Allez, je te l'offre!$"

PacifidlogTown_House3_Text_Given:
	.string "Il s'appelle THE.\n"
	.string "Prends-en bien soin!$"

PacifidlogTown_House3_Text_Received:
	.string "{PLAYER} reçoit un POLTCHAGEIST!$"

PacifidlogTown_House3_Text_SentToPC:
	.string "Ton équipe est pleine.\n"
	.string "POLTCHAGEIST a été envoyé au PC.$"

PacifidlogTown_House3_Text_NoRoom:
	.string "Ton équipe et ton PC sont pleins.\p"
	.string "Fais de la place, puis reviens me\n"
	.string "voir.$"

PacifidlogTown_House3_Text_ReallyWantedToGetBagon:
	.string "Un POLTCHAGEIST, c'est bien plus gai\n"
	.string "quand il est entre de bonnes mains.\p"
	.string "Avec toi, THE va faire la fête tous\n"
	.string "les jours!$"

PacifidlogTown_House3_Text_IsThatAPokedex:
	.string "C'est un POKéDEX?\p"
	.string "Tu as rencontré beaucoup de POKéMON\n"
	.string "différents?\p"
	.string "J'aimerais bien être comme toi.$"

