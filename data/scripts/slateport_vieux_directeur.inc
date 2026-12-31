@ Le vieux directeur de la salle de concours de Poivressel (devenue Tente de Combat), design §9.
@ Il donne MELOETTA (Gloire Passée, Obscure), puis la Partition Oubliée contre un Pokémon au Ruban Artiste.
@
@ Flags :
@   FLAG_RECEIVED_MELOETTA           : Meloetta reçue (équipe ou PC)
@   FLAG_RECEIVED_PARTITION_OUBLIEE  : Partition Oubliée reçue
@
@ À rattacher dans Porymap : l'évènement (12, 5) de SlateportCity_BattleTentLobby

SlateportCity_BattleTentLobby_EventScript_VieuxDirecteur::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_PARTITION_OUBLIEE, SlateportCity_BattleTentLobby_EventScript_VieuxDirecteurMerci
	goto_if_set FLAG_RECEIVED_MELOETTA, SlateportCity_BattleTentLobby_EventScript_VieuxDirecteurAvancement
	msgbox SlateportCity_BattleTentLobby_Text_VieuxDirecteurIntro, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GiveMeloettaGloirePassee
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, SlateportCity_BattleTentLobby_EventScript_VieuxDirecteurPasDePlace
	setflag FLAG_RECEIVED_MELOETTA
	playfanfare MUS_OBTAIN_ITEM
	message SlateportCity_BattleTentLobby_Text_RecuMeloetta
	waitmessage
	waitfanfare
	call_if_eq VAR_RESULT, MON_GIVEN_TO_PC, SlateportCity_BattleTentLobby_EventScript_VieuxDirecteurEnvoyeAuPC
	msgbox SlateportCity_BattleTentLobby_Text_VieuxDirecteurQuete, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_VieuxDirecteurEnvoyeAuPC::
	msgbox SlateportCity_BattleTentLobby_Text_VieuxDirecteurEnvoyeAuPC, MSGBOX_DEFAULT
	return

@ Équipe et PC pleins : il la redonnera à la prochaine discussion
SlateportCity_BattleTentLobby_EventScript_VieuxDirecteurPasDePlace::
	msgbox SlateportCity_BattleTentLobby_Text_VieuxDirecteurPasDePlace, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_VieuxDirecteurAvancement::
	msgbox SlateportCity_BattleTentLobby_Text_VieuxDirecteurAvancement, MSGBOX_DEFAULT
	specialvar VAR_RESULT, PartyHasArtistRibbon
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_BattleTentLobby_EventScript_VieuxDirecteurFin
	msgbox SlateportCity_BattleTentLobby_Text_VieuxDirecteurRuban, MSGBOX_DEFAULT
	giveitem ITEM_PARTITION_OUBLIEE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_PARTITION_OUBLIEE
	msgbox SlateportCity_BattleTentLobby_Text_VieuxDirecteurPartition, MSGBOX_DEFAULT
SlateportCity_BattleTentLobby_EventScript_VieuxDirecteurFin::
	release
	end

SlateportCity_BattleTentLobby_EventScript_VieuxDirecteurMerci::
	msgbox SlateportCity_BattleTentLobby_Text_VieuxDirecteurMerci, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_Text_VieuxDirecteurIntro:
	.string "Olalala…\n"
	.string "Qu'il ne fait pas bon d'être vieux…\p"
	.string "Oh! Pardon, je ne t'avais pas vu.\p"
	.string "Ici, avant, c'était une belle salle\n"
	.string "de concours…\p"
	.string "MELOETTA et moi-même avons gagné\n"
	.string "bien des concours…\p"
	.string "Maintenant, ce n'est qu'une vieille\n"
	.string "tente de combat…\p"
	.string "J'ai une idée!\p"
	.string "Et si tu tentais les concours toi\n"
	.string "aussi?\p"
	.string "Avec MELOETTA, ce sera sûrement du\n"
	.string "gâteau!$"

SlateportCity_BattleTentLobby_Text_RecuMeloetta:
	.string "{PLAYER} reçoit MELOETTA!$"

SlateportCity_BattleTentLobby_Text_VieuxDirecteurEnvoyeAuPC:
	.string "Ton équipe est pleine.\n"
	.string "MELOETTA a été envoyée au PC.$"

SlateportCity_BattleTentLobby_Text_VieuxDirecteurQuete:
	.string "Bon, elle a bien vieilli et…\n"
	.string "Comment dire…\p"
	.string "Elle s'est renfermée sur elle-même.\p"
	.string "Trouve un moyen de la purifier et\n"
	.string "reviens me voir avec un POKéMON\l"
	.string "ayant le RUBAN ARTISTE.\p"
	.string "Tu ne seras pas déçu, crois-moi!$"

SlateportCity_BattleTentLobby_Text_VieuxDirecteurPasDePlace:
	.string "Oh, ton équipe et ton PC sont pleins…\p"
	.string "Fais de la place et reviens me voir,\n"
	.string "j'ai quelque chose pour toi.$"

SlateportCity_BattleTentLobby_Text_VieuxDirecteurAvancement:
	.string "Tiens, petit dresseur, y a-t-il eu de\n"
	.string "l'avancement dans ta quête?$"

SlateportCity_BattleTentLobby_Text_VieuxDirecteurRuban:
	.string "Hohoho!\n"
	.string "Je savais que tu pouvais le faire!\p"
	.string "Le parchemin que je te donne permet\n"
	.string "de rendre à MELOETTA sa gloire\l"
	.string "d'antan.$"

SlateportCity_BattleTentLobby_Text_VieuxDirecteurPartition:
	.string "Utilise-le bien.$"

SlateportCity_BattleTentLobby_Text_VieuxDirecteurMerci:
	.string "Encore merci pour ma chère MELOETTA.$"
