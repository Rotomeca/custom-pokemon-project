BattleFrontier_Lounge6_MapScripts::
	.byte 0

BattleFrontier_Lounge6_EventScript_Trader::
	lock
	faceplayer
	goto_if_set FLAG_BATTLE_FRONTIER_TRADE_DONE, BattleFrontier_Lounge6_EventScript_TradeCompleted
	msgbox BattleFrontier_Lounge6_Text_Offer, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GiveBattleFrontierMotisma
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, BattleFrontier_Lounge6_EventScript_NoRoom
	setflag FLAG_BATTLE_FRONTIER_TRADE_DONE
	playfanfare MUS_OBTAIN_ITEM
	message BattleFrontier_Lounge6_Text_Received
	waitmessage
	waitfanfare
	closemessage
	call_if_eq VAR_RESULT, MON_GIVEN_TO_PC, BattleFrontier_Lounge6_EventScript_SentToPC
	msgbox BattleFrontier_Lounge6_Text_Given, MSGBOX_DEFAULT
	release
	end

BattleFrontier_Lounge6_EventScript_SentToPC::
	msgbox BattleFrontier_Lounge6_Text_SentToPC, MSGBOX_DEFAULT
	return

BattleFrontier_Lounge6_EventScript_NoRoom::
	msgbox BattleFrontier_Lounge6_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

BattleFrontier_Lounge6_EventScript_TradeCompleted::
	msgbox BattleFrontier_Lounge6_Text_SkittySoMuchCuterThanImagined, MSGBOX_DEFAULT
	release
	end

BattleFrontier_Lounge6_Text_Offer:
	.string "Mon POKéMON est un MOTISMA.\n"
	.string "Tu connais?\l"
	.string "C'est assez mignon et plutôt joli.\p"
	.string "Mais il est un peu trop turbulent pour\n"
	.string "moi…\p"
	.string "Tiens, je te l'offre!$"

BattleFrontier_Lounge6_Text_Given:
	.string "Il s'appelle GNAGNAA.\n"
	.string "J'espère que tu prendras bien soin\l"
	.string "de lui!$"

BattleFrontier_Lounge6_Text_Received:
	.string "{PLAYER} reçoit un MOTISMA!$"

BattleFrontier_Lounge6_Text_SentToPC:
	.string "Ton équipe est pleine.\n"
	.string "MOTISMA a été envoyé au PC.$"

BattleFrontier_Lounge6_Text_NoRoom:
	.string "Ton équipe et ton PC sont pleins.\p"
	.string "Fais de la place, puis reviens me\n"
	.string "voir.$"

BattleFrontier_Lounge6_Text_SkittySoMuchCuterThanImagined:
	.string "Hi, hi!\n"
	.string "Sans MOTISMA, c'est bien plus calme\l"
	.string "ici!$"
