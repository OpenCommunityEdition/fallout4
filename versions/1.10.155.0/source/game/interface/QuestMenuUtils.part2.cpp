#include "f4_common.h"
#include <string.h>

// @f4 0x140c4b7e0
// QuestMenuUtils::SetDisplayingMiscObjectives   questmenuutils.cpp:21
namespace f4m_140c4b7f0 {
// Does nothing (an empty override or callback).
void QuestMenuUtils_SetDisplayingMiscObjectives()
{
}
}   // namespace f4m_140c4b7f0

// @f4 0x140c4b7f0
// QuestMenuUtils::IsValidForJournal   questmenuutils.cpp:32
namespace f4m_140c4b800 {
struct RaceData {
    uint8_t unk00[0xf7];
    uint8_t type;
};

struct ActorData {
    void* unk00;
    RaceData* race;
};

struct StateCheck {
    bool QuestMenuUtils_IsValidForJournal();

    ActorData* actor;
    uint32_t unk08;
    uint32_t state;
};

// True for the odd states the actor's race allows.
bool StateCheck::QuestMenuUtils_IsValidForJournal() {
    uint32_t current = state;
    if ((current == 1 || current == 3 || current == 5 || current == 7) && current != 7) {
        if (actor->race->type == 6 && current - 2 <= 3) {
            return false;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140c4b800

// @f4 0x140c4b830
// QuestMenuUtils::ToggleQuestActiveStatus   questmenuutils.cpp:41
namespace f4m_140c4b840 {
typedef int QUEST_TYPE;

struct TESQuest {
    char pad_0000[0x50];
    unsigned int instanceId;   // +0x50
    char pad_0054[0xf4 - 0x54];
    unsigned short flags;      // +0xf4
    bool IsEnabled() const { return (flags & 1) != 0; }
    bool IsCompleted() const { return (flags >> 1) & 1; }
};

bool TESQuest_GetActive(TESQuest* quest);                  // TESQuest::GetActive
void TESQuest_SetActive(TESQuest* quest, bool active);     // TESQuest::SetActive
TESQuest* PipboyQuestData_GetQuestFromInfo(unsigned int questId);        // PipboyQuestData::GetQuestFromInfo

class QuestMenuUtils {
public:
    static void ToggleQuestActiveStatus(unsigned int auiQuestId, unsigned int auiInstanceId, QUEST_TYPE aeQuestType);
};

// src: PC_PDB_2019 0x140c4b840
void QuestMenuUtils::ToggleQuestActiveStatus(unsigned int auiQuestId, unsigned int auiInstanceId, QUEST_TYPE aeQuestType)
{
    TESQuest* quest = PipboyQuestData_GetQuestFromInfo(auiQuestId);
    if (quest && quest->instanceId == auiInstanceId && quest->IsEnabled() && !quest->IsCompleted()) {
        TESQuest_SetActive(quest, !TESQuest_GetActive(quest));
    }
}
}   // namespace f4m_140c4b840
