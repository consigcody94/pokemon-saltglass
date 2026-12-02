SedgelandingCenter1F_MapScripts::
	.byte 0

SedgelandingCenter1F_EventScript_SurveyBoard::
	lock
	faceplayer
	buffernumberstring STR_VAR_1, VAR_SURVEY_FILED
	msgbox SurveyBoard_Text_Count, MSGBOX_DEFAULT
	release
	end

