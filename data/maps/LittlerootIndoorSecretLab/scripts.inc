@ Labo secret de Bourg-en-Vol (design §8, Obscurs).
@ Le Professeur y attend. Le faux assistant est un Métamorph : on le démasque et on l'affronte,
@ puis un vrai assistant prend sa place.
@ À faire plus tard : Mordudor Obscur (8.22), Célébi (8.13), combats contre le Professeur (8.12),
@ vente de l'Obscur Ball par l'assistant après la Ligue (12.31).

LittlerootIndoorSecretLab_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LittlerootIndoorSecretLab_OnFrame
	.byte 0

LittlerootIndoorSecretLab_OnFrame:
	map_script_2 VAR_PROFESSEUR_OBSCURS_STATE, 3, LittlerootIndoorSecretLab_EventScript_Arrivee
	.2byte 0

@ Première arrivée : le joueur va vers le Professeur, qui fait son discours
LittlerootIndoorSecretLab_EventScript_Arrivee::
	lockall
	applymovement LOCALID_PLAYER, LittlerootIndoorSecretLab_Movement_VersProfesseur
	waitmovement 0
	msgbox LittlerootIndoorSecretLab_Text_Discours0, MSGBOX_DEFAULT
	msgbox LittlerootIndoorSecretLab_Text_Discours1, MSGBOX_DEFAULT
	msgbox LittlerootIndoorSecretLab_Text_Discours2, MSGBOX_DEFAULT
	msgbox LittlerootIndoorSecretLab_Text_Discours3, MSGBOX_DEFAULT
	msgbox LittlerootIndoorSecretLab_Text_Discours5, MSGBOX_DEFAULT
	msgbox LittlerootIndoorSecretLab_Text_Discours6, MSGBOX_DEFAULT
	call LittlerootIndoorSecretLab_EventScript_DonnerMordudor
	call LittlerootIndoorSecretLab_EventScript_DonnerBalls
	closemessage
	setvar VAR_PROFESSEUR_OBSCURS_STATE, 4
	releaseall
	end

LittlerootIndoorSecretLab_EventScript_Professeur::
	lock
	faceplayer
	call_if_unset FLAG_RECEIVED_MORDUDOR_OBSCUR, LittlerootIndoorSecretLab_EventScript_DonnerMordudor
	call_if_unset FLAG_RECEIVED_OBSCUR_BALLS_LAB, LittlerootIndoorSecretLab_EventScript_DonnerBalls
	call_if_unset FLAG_RECEIVED_PARFUMS_LAB, LittlerootIndoorSecretLab_EventScript_DonnerParfums
	msgbox LittlerootIndoorSecretLab_Text_ProfesseurRappel, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GetMissedShadowCount
	goto_if_eq VAR_RESULT, 0, LittlerootIndoorSecretLab_EventScript_ProfesseurFin
	msgbox LittlerootIndoorSecretLab_Text_ProposeCombat, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootIndoorSecretLab_EventScript_ProfesseurFin
	goto LittlerootIndoorSecretLab_EventScript_CombatProfesseur

@ Combat contre les Obscurs ratés, autant de fois qu'il le faut. L'aura est toujours visible.
LittlerootIndoorSecretLab_EventScript_CombatProfesseur::
	special HealPlayerParty
	msgbox LittlerootIndoorSecretLab_Text_AvantCombat, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_PROF_IF
	trainerbattle_no_intro TRAINER_PROF_IF, LittlerootIndoorSecretLab_Text_DefaiteProfesseur
	special HealPlayerParty
	msgbox LittlerootIndoorSecretLab_Text_ApresCombat, MSGBOX_DEFAULT
	goto LittlerootIndoorSecretLab_EventScript_ProfesseurFin

@ Célébi purifie les Pokémon Obscurs dont la jauge est vide (équipe ou PC).
LittlerootIndoorSecretLab_EventScript_Celebi::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CELEBI, CRY_MODE_NORMAL
	msgbox LittlerootIndoorSecretLab_Text_Celebi, MSGBOX_DEFAULT
	waitmoncry
	goto Purification_EventScript_Choisir

LittlerootIndoorSecretLab_EventScript_ProfesseurFin::
	applymovement LOCALID_SECRET_LAB_PROFESSEUR, Common_Movement_FaceDown
	waitmovement 0
	release
	end

@ Mordudor Obscur (niveau 5, dans une Obscur Ball). Si l'équipe et le PC sont pleins,
@ le Professeur le redonnera à la prochaine discussion.
LittlerootIndoorSecretLab_EventScript_DonnerMordudor::
	specialvar VAR_RESULT, GiveMordudorObscur
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, LittlerootIndoorSecretLab_EventScript_PasDePlace
	setflag FLAG_RECEIVED_MORDUDOR_OBSCUR
	playfanfare MUS_OBTAIN_ITEM
	message LittlerootIndoorSecretLab_Text_RecuMordudor
	waitmessage
	waitfanfare
	call_if_eq VAR_RESULT, MON_GIVEN_TO_PC, LittlerootIndoorSecretLab_EventScript_EnvoyeAuPC
	return

LittlerootIndoorSecretLab_EventScript_EnvoyeAuPC::
	msgbox LittlerootIndoorSecretLab_Text_EnvoyeAuPC, MSGBOX_DEFAULT
	return

LittlerootIndoorSecretLab_EventScript_PasDePlace::
	msgbox LittlerootIndoorSecretLab_Text_PasDePlace, MSGBOX_DEFAULT
	return

@ Les 5 Obscur Balls : si le sac est plein, le Professeur les redonnera à la prochaine discussion
LittlerootIndoorSecretLab_EventScript_DonnerBalls::
	giveitem ITEM_OBSCUR_BALL, 5
	goto_if_eq VAR_RESULT, FALSE, LittlerootIndoorSecretLab_EventScript_SacPlein
	setflag FLAG_RECEIVED_OBSCUR_BALLS_LAB
	return

@ 3 Parfums pour apaiser les Pokémon Obscurs (la jauge de conscience baisse, le mode Retour s'arrête)
LittlerootIndoorSecretLab_EventScript_DonnerParfums::
	msgbox LittlerootIndoorSecretLab_Text_Parfums, MSGBOX_DEFAULT
	giveitem ITEM_PARFUM, 3
	goto_if_eq VAR_RESULT, FALSE, LittlerootIndoorSecretLab_EventScript_SacPlein
	setflag FLAG_RECEIVED_PARFUMS_LAB
	return

LittlerootIndoorSecretLab_EventScript_SacPlein::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	return

@ Le faux assistant : il se trahit, puis on l'affronte
LittlerootIndoorSecretLab_EventScript_Metamorph::
	lock
	faceplayer
	msgbox LittlerootIndoorSecretLab_Text_MetamorphAccueil, MSGBOX_DEFAULT
	msgbox LittlerootIndoorSecretLab_Text_MetamorphTrahison, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_DITTO, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_DITTO, 8
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, LittlerootIndoorSecretLab_EventScript_VraiAssistant
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, LittlerootIndoorSecretLab_EventScript_VraiAssistant
	release
	end

@ Le Métamorph est parti : un vrai assistant arrive à sa place
LittlerootIndoorSecretLab_EventScript_VraiAssistant::
	removeobject LOCALID_SECRET_LAB_METAMORPH
	setflag FLAG_HIDE_SECRET_LAB_METAMORPH
	clearflag FLAG_HIDE_SECRET_LAB_ASSISTANT
	addobject LOCALID_SECRET_LAB_ASSISTANT
	delay 30
	playse SE_PIN
	applymovement LOCALID_SECRET_LAB_ASSISTANT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SECRET_LAB_ASSISTANT, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LittlerootIndoorSecretLab_Text_VraiAssistantArrive, MSGBOX_DEFAULT
	release
	end

LittlerootIndoorSecretLab_EventScript_Assistant::
	lock
	faceplayer
	msgbox LittlerootIndoorSecretLab_Text_VraiAssistant, MSGBOX_DEFAULT
	release
	end

@ De la sortie (9, 11) à la case devant le Professeur (9, 8)
LittlerootIndoorSecretLab_Movement_VersProfesseur:
	walk_up
	walk_up
	walk_up
	step_end

LittlerootIndoorSecretLab_Text_Discours0:
	.string "Je suis le PROF. IF.\p"
	.string "J'étais l'élève du PROF. SEKO.\n"
	.string "Il m'a appris tout ce que je sais\l"
	.string "sur les POKéMON.$"

LittlerootIndoorSecretLab_Text_Discours1:
	.string "Bienvenue dans mon laboratoire secret.\p"
	.string "Il y a quelque temps, des gens du\n"
	.string "GROUPE OMBRE ont mené ici, tout près\l"
	.string "de BOURG-EN-VOL, d'horribles\l"
	.string "expériences.$"

LittlerootIndoorSecretLab_Text_Discours2:
	.string "Ils ont fermé le cœur de POKéMON\n"
	.string "innocents. Nous les appelons les\l"
	.string "POKéMON OBSCURS.\p"
	.string "Grâce au SNATCHEUR, tu pourras les\n"
	.string "reprendre à leurs DRESSEURS.$"

LittlerootIndoorSecretLab_Text_Discours3:
	.string "Ceux que tu ne parviendras pas à\n"
	.string "capturer, je les recueillerai ici.\p"
	.string "Tu pourras les affronter autant de fois\n"
	.string "qu'il le faudra.\p"
	.string "Je cherche encore comment rouvrir\n"
	.string "leur cœur. Aide-moi!$"

LittlerootIndoorSecretLab_Text_Discours5:
	.string "Je pense qu'un POKéMON aux yeux\n"
	.string "dorés permettrait de voir les\l"
	.string "POKéMON OBSCURS.$"

LittlerootIndoorSecretLab_Text_Discours6:
	.string "Voici le POKéMON que j'ai réussi\n"
	.string "à récupérer…\p"
	.string "Je te le donne.\n"
	.string "Prends aussi ces BALLS.\p"
	.string "Elles sont utiles pour capturer\n"
	.string "les POKéMON OBSCURS!$"

LittlerootIndoorSecretLab_Text_RecuMordudor:
	.string "{PLAYER} reçoit MORDUDOR!$"

LittlerootIndoorSecretLab_Text_EnvoyeAuPC:
	.string "Ton équipe est pleine.\n"
	.string "MORDUDOR a été envoyé au PC.$"

LittlerootIndoorSecretLab_Text_PasDePlace:
	.string "Ton équipe et ton PC sont pleins.\p"
	.string "Fais de la place, puis reviens me\n"
	.string "voir.$"

LittlerootIndoorSecretLab_Text_ProfesseurRappel:
	.string "Je cherche toujours comment purifier\n"
	.string "les POKéMON OBSCURS.\p"
	.string "Reviens me voir avec eux.$"

LittlerootIndoorSecretLab_Text_Celebi:
	.string "CÉLÉBI: Biii!$"

LittlerootIndoorSecretLab_Text_Parfums:
	.string "Tiens, quelques PARFUMS.\p"
	.string "Sur un POKéMON OBSCUR, ils apaisent\n"
	.string "son cœur et le sortent du mode\l"
	.string "RETOUR.$"

LittlerootIndoorSecretLab_Text_ProposeCombat:
	.string "Des POKéMON OBSCURS t'ont échappé.\n"
	.string "Je les ai recueillis ici.\p"
	.string "Veux-tu les affronter pour retenter\n"
	.string "leur capture?$"

LittlerootIndoorSecretLab_Text_AvantCombat:
	.string "Je soigne ton équipe.\p"
	.string "Fais attention : leur aura est bien\n"
	.string "visible, ici. Capture-les avec\l"
	.string "le SNATCHEUR!$"

LittlerootIndoorSecretLab_Text_DefaiteProfesseur:
	.string "Bien joué!$"

LittlerootIndoorSecretLab_Text_ApresCombat:
	.string "Ceux que tu n'as pas capturés\n"
	.string "restent ici. Reviens quand tu veux.$"

LittlerootIndoorSecretLab_Text_MetamorphAccueil:
	.string "Bonjour! Je suis l'assistant du\n"
	.string "PROF. IF.\p"
	.string "Ne vous inquiétez pas, tout est sous\n"
	.string "contrôle ici…\p"
	.string "Hihihi…$"

LittlerootIndoorSecretLab_Text_MetamorphTrahison:
	.string "Euh, je veux dire… hm, hm.\n"
	.string "Quel sourire? Quel sourire?\p"
	.string "Argh! Tu m'as démasqué!$"

LittlerootIndoorSecretLab_Text_VraiAssistantArrive:
	.string "Oh! Il y avait un imposteur?\p"
	.string "Je suis le vrai assistant du\n"
	.string "PROF. IF! Merci, tu m'as évité\l"
	.string "bien des ennuis.$"

LittlerootIndoorSecretLab_Text_VraiAssistant:
	.string "Je m'occupe des POKéMON du\n"
	.string "PROF. IF.\p"
	.string "Pour de bon, cette fois!$"
