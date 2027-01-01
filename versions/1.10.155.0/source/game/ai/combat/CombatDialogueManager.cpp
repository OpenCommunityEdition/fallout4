#include "bscore/bsreadwritelock.h"
#include "bsmain/xinisetting.h"
#include "game/ai/combat/combatdialoguemanager.h"
#include "game/ai/combat/combatdialoguemanager.local.h"

namespace { extern CombatDialogueTopicData DetectionDialogueTopicDataArray[12]; }
namespace { extern CombatDialogueTopicData CombatDialogueTopicDataArray[21]; }

SettingT<INISettingCollection> bDisableCombatDialogue("bDisableCombatDialogue:Combat", false);
SettingT<INISettingCollection> bDebugCombatDialogue("bDebugCombatDialogue:Combat", false);

AutoCombatDialogueWriteLock::~AutoCombatDialogueWriteLock() {
    if (pLock)
        pLock->UnlockWrite();
}

bool AutoCombatDialogueWriteLock::QLocked() const {
    return pLock != 0;
}

const CombatDialogueTopicData *CombatDialogueManager::GetTopicData(int aiDialogueType, int aiDialogueTopic) const {
    if (aiDialogueType != 3) {
        if (aiDialogueType == 5 && static_cast<unsigned int>(aiDialogueTopic - 63) <= 11)
            return &DetectionDialogueTopicDataArray[aiDialogueTopic - 63];
        return 0;
    }
    if (static_cast<unsigned int>(aiDialogueTopic - 25) <= 20)
        return &CombatDialogueTopicDataArray[aiDialogueTopic - 25];
    return 0;
}
