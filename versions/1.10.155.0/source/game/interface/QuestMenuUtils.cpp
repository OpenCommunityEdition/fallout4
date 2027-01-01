#include "game/interface/pipboyquestdata.h"
#include "game/interface/questmenuutils.h"
#include "shared/tesforms/character/tesquest.h"

void QuestMenuUtils::SetDisplayingMiscObjectives(bool abValue) {}

void QuestMenuUtils::ToggleQuestActiveStatus(unsigned int auiQuestId, unsigned int auiInstanceId, QUEST_TYPE aeQuestType) {
    TESQuest *pQuestFromInfo = PipboyQuestData::GetQuestFromInfo(auiQuestId);
    if (pQuestFromInfo && pQuestFromInfo->QCurrentInstanceID() == auiInstanceId && pQuestFromInfo->QEnabled() &&
        !pQuestFromInfo->GetCompleted())
        pQuestFromInfo->SetActive(!pQuestFromInfo->GetActive());
}
