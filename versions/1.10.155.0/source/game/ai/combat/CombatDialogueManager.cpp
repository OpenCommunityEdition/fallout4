#include "bscore/bsreadwritelock.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatdialoguemanager.h"
#include "game/ai/combat/combatdialoguemanager.local.h"
#include "shared/misc/enums.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace { extern CombatDialogueTopicData DetectionDialogueTopicDataArray[12]; }
namespace { extern CombatDialogueTopicData CombatDialogueTopicDataArray[21]; }
extern SettingT<INISettingCollection> bDisableCombatDialogue;

SettingT<INISettingCollection> bDisableCombatDialogue("bDisableCombatDialogue:Combat", false);
SettingT<INISettingCollection> bDebugCombatDialogue("bDebugCombatDialogue:Combat", false);

AutoCombatDialogueWriteLock::AutoCombatDialogueWriteLock(BSReadWriteLock *apLock) : pLock(apLock) {
    if (apLock)
        apLock->LockForWrite();
}

AutoCombatDialogueWriteLock::~AutoCombatDialogueWriteLock() {
    if (pLock)
        pLock->UnlockWrite();
}

bool AutoCombatDialogueWriteLock::QLocked() const {
    return pLock != 0;
}

bool CombatDialogueManager::StartDialogue(Actor *apSpeaker, TESObjectREFR *apTarget, int aiDialogueType, int aiDialogueTopic,
                                          bool abInterrupt, float afOverrideTimer) const {
    return StartDialogue(apSpeaker, apTarget, aiDialogueType, aiDialogueTopic,
        FindDialogue(apSpeaker, apTarget, aiDialogueType, aiDialogueTopic, abInterrupt, afOverrideTimer), -1.0f);
}

bool CombatDialogueManager::CheckCanSpeak(Actor *apSpeaker, bool abInterrupt) const {
    return !bDisableCombatDialogue.Bool() && apSpeaker && apSpeaker->QCanSpeak() && apSpeaker->GetProcessLevel() == PROCESS_TYPE_HIGH &&
        (abInterrupt || !apSpeaker->IsTalking());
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
