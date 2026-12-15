ZapRoute1_MapScripts::
	.byte 0

Zap_Trainer0::
	trainerbattle_single TRAINER_ZAP_0, Zap_TrainerTalk0, Zap_TrainerDefeat
	msgbox Zap_TrainerAfter, MSGBOX_NPC
	end
Zap_TrainerTalk0:
	.string "Che ne dici di una sfida?$"

Zap_Trainer1::
	trainerbattle_single TRAINER_ZAP_1, Zap_TrainerTalk1, Zap_TrainerDefeat
	msgbox Zap_TrainerAfter, MSGBOX_NPC
	end
Zap_TrainerTalk1:
	.string "Mi alleno prima del bosco!$"
