DewfordTown_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DewfordTown_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

DewfordTown_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_DEWFORD_TOWN
	call Common_EventScript_UpdateBrineyLocation
	end

DewfordTown_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	multichoice 0, 0, 115, FALSE
	goto_if_eq VAR_RESULT, 0, Zap_Heal
	goto_if_eq VAR_RESULT, 1, Zap_Buy
	goto_if_eq VAR_RESULT, 2, Zap_Sell
	release
	end
Zap_Heal:
    msgbox Zap_Healing, MSGBOX_DEFAULT
    closemessage
    setvar VAR_0x800B, LOCALID_DEWFORD_NURSE
    call EventScript_PkmnCenterNurse_TakeAndHealPkmn
    applymovement LOCALID_DEWFORD_NURSE, Movement_PkmnCenterNurse_Bow
    waitmovement 0
    msgbox Zap_Healthy, MSGBOX_DEFAULT
    release
    end

Zap_Healing:
    .string "Mi prenderò cura dei tuoi Pokémon.$"

Zap_Buy:
	setvar VAR_0x8004, 0
	goto Zap_Shop
Zap_Sell:
	setvar VAR_0x8004, 1
Zap_Shop:
	 special ZapMarket
	 waitstate
	 release
	 end
Zap_Healthy:
	.string "La tua squadra è in forma!\nBuon viaggio, {PLAYER}!$"

DewfordTown_PokemonCenter_1F_EventScript_PokefanF::
	msgbox DewfordTown_PokemonCenter_1F_Text_StoneCavern, MSGBOX_NPC
	end

DewfordTown_PokemonCenter_1F_EventScript_Man::
	msgbox DewfordTown_PokemonCenter_1F_Text_FaintedMonCanUseHM, MSGBOX_NPC
	end

DewfordTown_PokemonCenter_1F_Text_StoneCavern:
	.string "There's a stone cavern at the edge\n"
	.string "of town.\p"
	.string "I've heard you can find rare stones\n"
	.string "there.$"

DewfordTown_PokemonCenter_1F_Text_FaintedMonCanUseHM:
	.string "Even if a POKéMON faints and can't\n"
	.string "battle, it can still use a move learned\l"
	.string "from a HIDDEN MACHINE (HM).$"

