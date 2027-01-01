#pragma once
#include "shared/tesforms/character/tesquest.h"

class BGSInstancedQuestObjective;

class QuestMenuUtils {
public:
    static bool GetDisplayingMiscObjectives() { return true; }
    static void SetDisplayingMiscObjectives(bool);
    static bool IsValidForJournal(const BGSInstancedQuestObjective &arObjInst);
    static void ToggleQuestActiveStatus(unsigned int auiQuestId, unsigned int auiInstanceId, QUEST_TYPE aeQuestType);
};
