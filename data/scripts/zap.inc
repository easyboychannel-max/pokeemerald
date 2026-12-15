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

@ 4 ingresso, 5 luce, 6 prima recluta, 7 seconda recluta.
Zap_WoodsFrame:
	map_script_2 VAR_UNUSED_0x404E, 4, Zap_Arrive
	.2byte 0

Zap_Arrive:
	lockall
	setvar VAR_UNUSED_0x404E, 5
	setrespawn HEAL_LOCATION_DEWFORD_TOWN
	additem ITEM_ORAN_BERRY, 1
	msgbox Zap_Lost, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_WHITE
	fadescreen FADE_FROM_WHITE
	msgbox Zap_Glow, MSGBOX_DEFAULT
	releaseall
	end

Zap_Light::
	goto_if_set FLAG_UNUSED_0x020, Zap_End
	lockall
	goto_if_eq VAR_UNUSED_0x404E, 7, Zap_Second
	goto_if_eq VAR_UNUSED_0x404E, 6, Zap_First
	msgbox Zap_Ambush, MSGBOX_DEFAULT
	special ZapAlly
	setvar VAR_UNUSED_0x404E, 6
Zap_First:
	closemessage
	special HealPlayerParty
	special ZapDuel
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, 1, Zap_RetryFirst
	setvar VAR_UNUSED_0x404E, 7
	msgbox Zap_Challenge, MSGBOX_DEFAULT
Zap_Second:
	closemessage
	special HealPlayerParty
	special ZapDuel
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, 1, Zap_RetrySecond
	msgbox Zap_Flee, MSGBOX_DEFAULT
	closemessage
	removeobject 2
	removeobject 3
	msgbox Zap_Berry, MSGBOX_DEFAULT
	removeitem ITEM_ORAN_BERRY, 1
	special HealPlayerParty
	playfanfare MUS_EVOLVED
	msgbox Zap_Bond, MSGBOX_DEFAULT
	waitfanfare
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_UNUSED_0x020
	setvar VAR_UNUSED_0x404E, 1
	removeobject 1
	additem ITEM_POKE_BALL, 5
	additem ITEM_POTION, 2
	msgbox Zap_Return, MSGBOX_DEFAULT
	releaseall
	end
Zap_RetryFirst:
	msgbox Zap_Retry, MSGBOX_DEFAULT
	goto Zap_First
Zap_RetrySecond:
	msgbox Zap_Retry, MSGBOX_DEFAULT
	goto Zap_Second
Zap_End:
	end
Zap_Lost:
	.string "{PLAYER}: Fantastico...\nHo perso il sentiero.\pE pensare che volevo solo\nfare una passeggiata!$"
Zap_Glow:
	.string "Che luce era quella?\nViene da nord...\pSembra il verso di un Pokémon.\nDevo andare a controllare!$"
Zap_Ambush:
	.string "Recluta: Non puoi più scappare!\nSei una vera fortuna per noi.\p{PLAYER}: Lasciatelo stare!\pRecluta: Non hai nemmeno una\nPoké Ball. Che cosa vuoi fare?\pZeraora si alza e ti guarda.\p{PLAYER}: Vuoi combattere con me?\nD'accordo. Fidati di me!$"
Zap_Challenge:
	.string "Recluta: Come hai fatto?!\pSeconda recluta: Ora tocca a me!\pZeraora riprende fiato.\nÈ pronto per la seconda lotta!$"
Zap_Retry:
	.string "Zeraora si rialza.\nRiproviamo insieme!$"
Zap_Flee:
	.string "Recluta: Ritiriamoci!\nQuel Pokémon sarà nostro!\p{PLAYER}: Non appartiene a nessuno!\nÈ libero di scegliere!$"
Zap_Berry:
	.string "{PLAYER}: Ehi... aspetta!\nNon voglio farti del male.\pSei stanco, vero? Tieni.\nQuesta dovrebbe aiutarti.\pZeraora mangia la Baccarancia.\p{PLAYER}: Vuoi venire con me?\pZeraora: Zeraora!$"
Zap_Bond:
	.string "Zeraora si è unito alla squadra!\pTra voi è nato un legame speciale.$"
Zap_Return:
	.string "Hai 5 Poké Ball e 2 Pozioni.\pVai a sud verso il Percorso 1.\nA Velmora ti aspetta Dafne!$"

Zap_WoodsExit::
	goto_if_unset FLAG_UNUSED_0x020, Zap_Stay
	warp MAP_ZAP_ROUTE1, 12, 3
	waitstate
	end
Zap_Stay:
	msgbox Zap_Glow, MSGBOX_AUTOCLOSE
	end
Zap_West::
	warp MAP_DEWFORD_TOWN, 13, 11
	waitstate
	end
Zap_South::
	warp MAP_DEWFORD_TOWN, 7, 5
	waitstate
	end
Zap_East::
	warp MAP_ZAP_ROUTE1, 12, 16
	waitstate
	end
Zap_North::
	warp MAP_ZAP_ROUTE2, 12, 16
	waitstate
	end
Zap_Forest::
	warp MAP_VELMORA_WOODS, 12, 16
	waitstate
	end
Zap_Volcano::
	warp MAP_VELMORA_VOLCANO, 12, 16
	waitstate
	end
Zap_VolcanoExit::
	warp MAP_ZAP_ROUTE2, 12, 3
	waitstate
	end
Zap_Guide0::
	msgbox Zap_Guide0Text, MSGBOX_NPC
	end
Zap_Guide0Text:
	.string "Passaggio per Percorso 1.$"
Zap_Guide1::
	msgbox Zap_Guide1Text, MSGBOX_NPC
	end
Zap_Guide1Text:
	.string "Passaggio per Velmora.$"
Zap_Guide2::
	msgbox Zap_Guide2Text, MSGBOX_NPC
	end
Zap_Guide2Text:
	.string "Passaggio per Velmora.$"
Zap_Guide3::
	msgbox Zap_Guide3Text, MSGBOX_NPC
	end
Zap_Guide3Text:
	.string "Passaggio per Percorso 2.$"
Zap_GuideTop1::
	msgbox Zap_GuideTop1Text, MSGBOX_NPC
	end
Zap_GuideTop1Text:
	.string "Passaggio per Bosco di Velmora.$"
Zap_GuideTop2::
	msgbox Zap_GuideTop2Text, MSGBOX_NPC
	end
Zap_GuideTop2Text:
	.string "Passaggio per Vulcano di Velmora.$"
Zap_EastSign::
	msgbox Zap_EastSignText, MSGBOX_NPC
	end
Zap_EastSignText:
	.string "Passaggio per Percorso 1.$"
Zap_NorthSign::
	msgbox Zap_NorthSignText, MSGBOX_NPC
	end
Zap_NorthSignText:
	.string "Passaggio per Percorso 2.$"
Zap_Item0::
	finditem ITEM_ANTIDOTE
	end
Zap_Item1::
	finditem ITEM_POKE_BALL
	end
Zap_Item2::
	finditem ITEM_SUPER_POTION
	end
Zap_Item3::
	finditem ITEM_FULL_HEAL
	end
