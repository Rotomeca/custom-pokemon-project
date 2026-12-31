@ La vieille dame de Poigne-Ville : quête des 2 voyous qui embêtent les commerçants.
@
@ Flags :
@   FLAG_SLATEPORT_GRANNY_TALKED         : elle a donné la quête
@   FLAG_DEFEATED_SLATEPORT_THUG_1 / _2  : à poser dans les scripts de combat des voyous
@   FLAG_RECEIVED_SLATEPORT_GRANNY_MINT  : récompense (Aromate Jovial) reçue
@
@ À rattacher dans Porymap : évènement 36 de Poigne-Ville (14, 53)

SlateportCity_EventScript_ThugsGranny::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_SLATEPORT_GRANNY_MINT, SlateportCity_EventScript_ThugsGrannyDone
	goto_if_unset FLAG_DEFEATED_SLATEPORT_THUG_1, SlateportCity_EventScript_ThugsGrannyWaiting
	goto_if_unset FLAG_DEFEATED_SLATEPORT_THUG_2, SlateportCity_EventScript_ThugsGrannyWaiting
	goto_if_set FLAG_SLATEPORT_GRANNY_TALKED, SlateportCity_EventScript_ThugsGrannyReward
	@ Les voyous sont déjà battus alors qu'on ne lui avait pas parlé
	msgbox SlateportCity_Text_ThugsGrannyMumble, MSGBOX_DEFAULT
	msgbox SlateportCity_Text_ThugsGrannyQuest, MSGBOX_DEFAULT
	msgbox SlateportCity_Text_ThugsGrannyAlreadyBeaten, MSGBOX_DEFAULT
	setflag FLAG_SLATEPORT_GRANNY_TALKED
	goto SlateportCity_EventScript_ThugsGrannyReward

SlateportCity_EventScript_ThugsGrannyWaiting::
	goto_if_set FLAG_SLATEPORT_GRANNY_TALKED, SlateportCity_EventScript_ThugsGrannyRepeat
	msgbox SlateportCity_Text_ThugsGrannyMumble, MSGBOX_DEFAULT
	playse SE_PIN
	applymovement LOCALID_SLATEPORT_THUGS_GRANNY, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox SlateportCity_Text_ThugsGrannyQuest, MSGBOX_DEFAULT
	setflag FLAG_SLATEPORT_GRANNY_TALKED
	release
	end

SlateportCity_EventScript_ThugsGrannyRepeat::
	msgbox SlateportCity_Text_ThugsGrannyWaiting, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_ThugsGrannyReward::
	msgbox SlateportCity_Text_ThugsGrannyThanks, MSGBOX_DEFAULT
	giveitem ITEM_JOLLY_MINT
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_EventScript_ThugsGrannyBagFull
	setflag FLAG_RECEIVED_SLATEPORT_GRANNY_MINT
	msgbox SlateportCity_Text_ThugsGrannyDone, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_ThugsGrannyBagFull::
	msgbox SlateportCity_Text_ThugsGrannyBagFull, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_ThugsGrannyDone::
	msgbox SlateportCity_Text_ThugsGrannyDone, MSGBOX_DEFAULT
	release
	end

SlateportCity_Text_ThugsGrannyMumble:
	.string "(Elle marmonne…)$"

SlateportCity_Text_ThugsGrannyQuest:
	.string "Oh! Tu es un DRESSEUR, non?\p"
	.string "Il y a 2 voyous qui embêtent\n"
	.string "les commerçants.\l"
	.string "Tu pourrais t'en débarrasser?$"

SlateportCity_Text_ThugsGrannyWaiting:
	.string "Mais quelle jeunesse,\n"
	.string "où va le monde!$"

SlateportCity_Text_ThugsGrannyAlreadyBeaten:
	.string "Oh, mais tu les as déjà battus!$"

SlateportCity_Text_ThugsGrannyThanks:
	.string "Merci, jeune homme!\p"
	.string "Tiens, en gage de\n"
	.string "remerciement.$"

SlateportCity_Text_ThugsGrannyBagFull:
	.string "Ton sac est plein, mon petit.\n"
	.string "Reviens me voir après.$"

SlateportCity_Text_ThugsGrannyDone:
	.string "J'espère que ces voyous\n"
	.string "ne se montreront plus!$"
