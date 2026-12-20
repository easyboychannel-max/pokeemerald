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
	special ZapFlashIn
	delay 20
	special ZapFlashOut
	delay 20
	releaseall
	end

Zap_Light::
	goto_if_set FLAG_UNUSED_0x020, Zap_End
	lockall
	goto_if_eq VAR_UNUSED_0x404E, 7, Zap_Second
	goto_if_eq VAR_UNUSED_0x404E, 6, Zap_First
	msgbox Zap_Ambush, MSGBOX_DEFAULT
closemessage
call Zap_Approach
	msgbox Zap_Berry, MSGBOX_DEFAULT
	removeitem ITEM_ORAN_BERRY, 1
special ZapAlly
closemessage
call Zap_AllyPosition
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
applymovement 2, Zap_Recruit1Leave
waitmovement 2
removeobject 2
applymovement 3, Zap_Recruit2Leave
waitmovement 3
removeobject 3
	special HealPlayerParty
	playfanfare MUS_EVOLVED
msgbox Zap_Bond, MSGBOX_DEFAULT
closemessage
call Zap_BondMovement
msgbox Zap_BondQuestion, MSGBOX_DEFAULT
closemessage
playmoncry SPECIES_ZERAORA, 0
waitmoncry
msgbox Zap_BondAccept, MSGBOX_DEFAULT
msgbox Zap_BondJoined, MSGBOX_DEFAULT
	waitfanfare
	setflag FLAG_SYS_POKEMON_GET
	removeobject 1
	setflag FLAG_UNUSED_0x020
	setvar VAR_UNUSED_0x404E, 1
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
	.string "Recluta: Finalmente ti abbiamo\ntrovato!\pRecluta: Non lasciartelo scappare.\nIl capo lo vuole a tutti i costi!\p{PLAYER}: Ehi! Che cosa state\nfacendo?!\pRecluta: E tu chi saresti?\nNon sono affari tuoi. Vattene!\p{PLAYER}: Non me ne andrò\nlasciandovi maltrattare quel Pokémon!$"
Zap_Challenge:
	.string "Recluta: Impossibile! Come può\nessere ancora così forte?!\pRecluta: Incapace! Lascia fare a me!$"
Zap_Retry:
	.string "Zeraora si rialza.\nRiproviamo insieme!$"
Zap_Flee:
	.string "Recluta: Maledizione!\nNon era questo il piano!\pRecluta: Ritiriamoci! Dobbiamo\ninformare il capo.\pRecluta: Non finisce qui.\nCi rivedremo!$"
Zap_Berry:
	.string "{PLAYER}: Sei ferito... Aspetta,\nforse ho qualcosa che può aiutarti.\pZeraora mangia la Baccarancia\ne recupera 10 PS!\p{PLAYER}: Va meglio?\pRecluta: Se vuoi metterti contro\nil Team Némoris, peggio per te!$"
Zap_Bond:
.string "{PLAYER}: Finalmente se ne sono\nandati.\pAdesso sei libero. Cerca di stare\nattento, d'accordo?$"

Zap_BondQuestion:
.string "{PLAYER}: Eh? Perché mi segui?\pVuoi venire con me?$"

Zap_BondAccept:
.string "{PLAYER}: D'accordo!\nDa oggi saremo amici!$"

Zap_BondJoined:
.string "Zeraora si è unito alla tua\nsquadra!$"
Zap_Return:
	.string "Vai a Velmora e parla con Dafne.$"

Zap_WoodsExit::
	goto_if_unset FLAG_UNUSED_0x020, Zap_Stay
	warp MAP_ZAP_ROUTE1, 21, 7
	waitstate
	end
Zap_Stay:
	msgbox Zap_Glow, MSGBOX_AUTOCLOSE
	end
Zap_West::
	warp MAP_DEWFORD_TOWN, 22, 8
	waitstate
	end
Zap_South::
	warp MAP_DEWFORD_TOWN, 12, 1
	waitstate
	end
Zap_East::
	warp MAP_ZAP_ROUTE1, 1, 8
	waitstate
	end
Zap_North::
	warp MAP_ZAP_ROUTE2, 12, 16
	waitstate
	end
Zap_Forest::
	warp MAP_ZAP_BOSCO_SUD, 13, 17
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

Zap_Desk::
	lock
	faceplayer
	goto_if_ne VAR_UNUSED_0x404E, 3, Zap_NotReady
	msgbox Zap_GymWelcome, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Zap_Release
	closemessage
	warp MAP_VELMORA_GYM_ELEVATOR, 2, 2
	waitstate
	end
Zap_NotReady:
	msgbox Zap_WaitHome, MSGBOX_DEFAULT
Zap_Release:
	release
	end
Zap_Floor::
	lock
	faceplayer
	multichoice 0, 0, MULTI_VELMORA_ELEVATOR, FALSE
	goto_if_eq VAR_RESULT, 0, Zap_Down
	goto_if_ne VAR_RESULT, 1, Zap_Release
	warp MAP_VELMORA_GYM_ARENA, 9, 8
	waitstate
	end
Zap_Down:
	warp MAP_VELMORA_GYM_RECEPTION, 6, 6
	waitstate
	end

Zap_Leader::
	lock
	faceplayer
	goto_if_ne VAR_UNUSED_0x404E, 3, Zap_NotReady
	goto_if_set FLAG_BADGE01_GET, Zap_Gible
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, 0, Zap_Two
	msgbox Zap_Ready, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Zap_Release
	closemessage
	special ZapDuel
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, 1, Zap_Rematch
	setflag FLAG_BADGE01_GET
	playfanfare MUS_OBTAIN_BADGE
	msgbox Zap_Badge, MSGBOX_DEFAULT
	waitfanfare
Zap_Gible:
	goto_if_set FLAG_UNUSED_0x025, Zap_Complete
	getpartysize
	goto_if_ge VAR_RESULT, 6, Zap_Full
	special ZapGift
	msgbox Zap_GiftText, MSGBOX_DEFAULT
Zap_Complete:
	msgbox Zap_Finish, MSGBOX_DEFAULT
	goto Zap_Release
Zap_Rematch:
	special HealPlayerParty
	msgbox Zap_Again, MSGBOX_DEFAULT
	goto Zap_Release
Zap_Full:
	msgbox Zap_Space, MSGBOX_DEFAULT
	goto Zap_Release
Zap_Two:
	msgbox Zap_Pair, MSGBOX_DEFAULT
	goto Zap_Release

Zap_WaitHome:
	.string "Prima di salire, parla con Dafne\ne torna a casa da Diana.$"
Zap_GymWelcome:
	.string "Benvenuto in palestra!\nVuoi prendere l'ascensore?$"
Zap_Ready:
	.string "Dafne: Qui si lotta in doppio.\nNon ti farò sconti!\pVediamo se riesci a sorprendermi.\nCominciamo?$"
Zap_Badge:
	.string "Dafne: Incredibile! Mi hai battuta!\pHai conquistato la prima medaglia\ndi Drenastia!$"
Zap_GiftText:
	.string "Dafne: Ti presento un piccolo\nterremoto. È figlio del mio Garchomp!\pHai ricevuto un Gible cromatico!$"
Zap_Finish:
	.string "Dafne: Questa è solo la prima\ndi tante avventure!\pFine dell'Alpha 0.1.\nPuoi continuare a esplorare.$"
Zap_Again:
	.string "Dafne: La tua squadra è guarita.\nTorna quando vuoi per la rivincita!$"
Zap_Space:
	.string "Dafne: Ho un regalo per te.\nLibera un posto e torna qui!$"
Zap_Pair:
	.string "Dafne: Per la lotta in doppio\nservono due Pokémon in forma.$"

Zap_TrainerDefeat:
	.string "Bella lotta! Hai vinto tu.$"
Zap_TrainerAfter:
	.string "Buon viaggio! Ci vediamo a Velmora.$"

Zap_BoscoNord::
	warp MAP_VELMORA_WOODS, 15, 19
	waitstate
	end

Zap_BoscoSud::
	warp MAP_ZAP_BOSCO_SUD, 20, 1
	waitstate
	end


Zap_Recruit1Leave:
walk_up
walk_right
walk_right
walk_up
walk_up
step_end

Zap_Recruit2Leave:
walk_up
walk_left
walk_up
walk_up
step_end


Zap_Approach:
getplayerxy VAR_0x8004, VAR_0x8005
goto_if_ne VAR_0x8005, 8, Zap_ApproachEnd
	goto_if_eq VAR_0x8004, 20, Zap_Approach20
	goto_if_eq VAR_0x8004, 21, Zap_Approach21
	goto_if_eq VAR_0x8004, 22, Zap_Approach22
	goto_if_eq VAR_0x8004, 23, Zap_Approach23
	goto_if_eq VAR_0x8004, 24, Zap_Approach24
	goto_if_eq VAR_0x8004, 25, Zap_Approach25
	return

Zap_ApproachEnd:
	return

Zap_Approach20:
applymovement LOCALID_PLAYER, Zap_Path20
waitmovement LOCALID_PLAYER
return

Zap_Approach21:
applymovement LOCALID_PLAYER, Zap_Path21
waitmovement LOCALID_PLAYER
return

Zap_Approach22:
applymovement LOCALID_PLAYER, Zap_Path22
waitmovement LOCALID_PLAYER
return

Zap_Approach23:
applymovement LOCALID_PLAYER, Zap_Path23
waitmovement LOCALID_PLAYER
return

Zap_Approach24:
applymovement LOCALID_PLAYER, Zap_Path24
waitmovement LOCALID_PLAYER
return

Zap_Approach25:
applymovement LOCALID_PLAYER, Zap_Path25
waitmovement LOCALID_PLAYER
return

Zap_Path20:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	face_left
	step_end

Zap_Path21:
	walk_right
	walk_right
	walk_right
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	face_left
	step_end

Zap_Path22:
	walk_right
	walk_right
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	face_left
	step_end

Zap_Path23:
	walk_right
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	face_left
	step_end

Zap_Path24:
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	face_left
	step_end

Zap_Path25:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	face_left
	step_end


Zap_AllyPosition:
getplayerxy VAR_0x8004, VAR_0x8005
goto_if_ne VAR_0x8004, 23, Zap_PositionEnd
goto_if_ne VAR_0x8005, 4, Zap_PositionEnd
applymovement LOCALID_PLAYER, Zap_PlayerMakeRoom
waitmovement LOCALID_PLAYER
applymovement 1, Zap_ZeraoraJoinSide
waitmovement 1
Zap_PositionEnd:
return

Zap_PlayerMakeRoom:
walk_right
walk_right
face_down
step_end

Zap_ZeraoraJoinSide:
walk_right
walk_right
face_down
step_end

Zap_BondMovement:
getplayerxy VAR_0x8004, VAR_0x8005
goto_if_ne VAR_0x8004, 25, Zap_BondMovementEnd
goto_if_ne VAR_0x8005, 4, Zap_BondMovementEnd
applymovement LOCALID_PLAYER, Zap_PlayerLeave
waitmovement LOCALID_PLAYER
applymovement 1, Zap_ZeraoraFollow
waitmovement 1
Zap_BondMovementEnd:
return

Zap_PlayerLeave:
walk_down
walk_down
walk_down
face_up
step_end

Zap_ZeraoraFollow:
walk_right
walk_down
walk_down
face_down
step_end


Zap_ZeraoraClearPath:
walk_left
walk_left
walk_left
step_end

Zap_ZeraoraReturnSide:
walk_right
walk_right
walk_right
face_down
step_end
