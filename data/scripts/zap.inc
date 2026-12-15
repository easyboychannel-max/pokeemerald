@ 404E: 0 base, 1 ritorno dal bosco, 2 dopo Dafne, 3 completo ZAP.
Zap_Dafne::
	lock
	faceplayer
	goto_if_ne VAR_UNUSED_0x404E, 1, Zap_DafneAgain
	msgbox Zap_DafneTalk, MSGBOX_DEFAULT
	setvar VAR_UNUSED_0x404E, 2
	msgbox Zap_ReturnHome, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Zap_WalkHome
	release
	end

Zap_DafneAgain:
	msgbox Zap_DafneBye, MSGBOX_DEFAULT
	release
	end

Zap_Diana::
	lock
	faceplayer
	goto_if_eq VAR_UNUSED_0x404E, 1, Zap_DianaWait
	goto_if_eq VAR_UNUSED_0x404E, 3, Zap_DianaAgain
	msgbox Zap_DianaTalk, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_SYS_B_DASH
	setvar VAR_UNUSED_0x404E, 3
	warp MAP_DEWFORD_TOWN_HOUSE1, 6, 4
	waitstate
	end

Zap_DianaWait:
	msgbox Zap_Wait, MSGBOX_DEFAULT
	release
	end

Zap_DianaAgain:
	msgbox Zap_Home, MSGBOX_DEFAULT
	release
	end

Zap_DafneTalk:
	.string "Dafne: Ehi, {PLAYER}! Finalmente!\nDiana ti sta cercando da...\pUn momento! Quello dietro di te\nè uno Zeraora?!\p{PLAYER}: È una lunga storia...\pDafne: Team Némoris...\nNon mi piace questa faccenda.\pHai combattuto davvero?\p{PLAYER}: Una volta sola.\nÈ stato tutto merito suo.\pDafne: Forse. Ma ha scelto di\nfidarsi di te.\pE questa è una cosa che non\nsi può insegnare.\pOra vai da Diana, prima che\nvenga a cercarti di persona!$"
Zap_DafneBye:
	.string "Dafne: Quando sarete pronti,\nvi aspetto in palestra!$"
Zap_Wait:
	.string "Diana: Prima passa da Dafne.\nTi sta cercando in paese.$"
Zap_DianaTalk:
	.string "Diana: {PLAYER}! Finalmente!\pHai venticinque anni e mi fai\npreoccupare come a cinque!\p{PLAYER}: Anche io sono felice\ndi vederti, sorellona.\pDiana: Ma quello è... Zeraora?!\nRaccontami tutto!\pHai rischiato la vita per lui...\p{PLAYER}: Non potevo lasciarlo lì.\pDiana: La mamma sarebbe stata\norgogliosa di te.\pUn legame così forte, nato\nspontaneamente...\pAspettami qui. Ho avuto un'idea!\pQualche ora dopo...\pDiana: Ho preso ispirazione dal\ntuo nuovo amico. Che ne dici?\pHai ricevuto il Completo ZAP\ne le Scarpe da Corsa!\pDiana: Tieni premuto B per correre.\nQui avrai sempre una casa.$"
Zap_Home:
	.string "Diana: Come sta il tuo compagno?\nTorna quando vuoi, {PLAYER}!$"

Zap_ReturnHome:
	.string "Vuoi tornare a casa da Diana?$"
Zap_WalkHome:
	closemessage
	warpsilent MAP_DEWFORD_TOWN_HOUSE1, 6, 4
	waitstate
	end
