ZapRoute2_MapScripts::
	.byte 0

Zap_Trainer2::
	trainerbattle_single TRAINER_ZAP_2, Zap_TrainerTalk2, Zap_TrainerDefeat
	msgbox Zap_TrainerAfter, MSGBOX_NPC
	end
Zap_TrainerTalk2:
	.string "La salita si fa dura!$"

Zap_Trainer3::
	trainerbattle_single TRAINER_ZAP_3, Zap_TrainerTalk3, Zap_TrainerDefeat
	msgbox Zap_TrainerAfter, MSGBOX_NPC
	end
Zap_TrainerTalk3:
	.string "Qui il vento cambia in fretta.$"

Zap_Trainer4::
	trainerbattle_single TRAINER_ZAP_4, Zap_TrainerTalk4, Zap_TrainerDefeat
	msgbox Zap_TrainerAfter, MSGBOX_NPC
	end
Zap_TrainerTalk4:
	.string "Dai, una lotta prima della cima!$"
