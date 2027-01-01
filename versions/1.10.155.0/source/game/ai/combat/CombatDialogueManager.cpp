#include "bscore/bsrandom.h"
#include "bscore/bsreadwritelock.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdialoguemanager.h"
#include "game/ai/combat/combatdialoguemanager.local.h"
#include "shared/misc/enums.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace { extern CombatDialogueTopicData CombatDialogueTopicDataArray[21]; }
namespace { extern CombatDialogueTopicData DetectionDialogueTopicDataArray[12]; }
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

namespace {

CombatBlackboardKey<AITimer> CombatDialogueAllyKilledTimerKey("DialogueAllyKilledTimer");
CombatBlackboardKey<AITimer> CombatDialogueAttackTimerKey("DialogueAttackTimer");
CombatBlackboardKey<AITimer> CombatDialogueAvoidThreatTimerKey("DialogueAvoidThreatTimer");
CombatBlackboardKey<AITimer> CombatDialogueBleedoutTimerKey("DialogueBleedoutTimer");
CombatBlackboardKey<AITimer> CombatDialogueFleeTimerKey("DialogueFleeTimer");
CombatBlackboardKey<AITimer> CombatDialogueOrderTimerKey("DialogueOrderTimer");
CombatBlackboardKey<AITimer> CombatDialogueProvideSupportTimerKey("DialogueProvideSupportTimer");
CombatBlackboardKey<AITimer> CombatDialogueRequestSupportTimerKey("DialogueRequestSupportTimer");
CombatBlackboardKey<AITimer> CombatDialogueTauntTimerKey("DialogueTauntTimer");
CombatBlackboardKey<AITimer> DetectionDialogueEndTimerKey("DetectionDialogueEndTimer");
CombatBlackboardKey<AITimer> DetectionDialogueIdleTimerKey("DialogueDetectionIdleTimer");
CombatBlackboardKey<AITimer> DetectionDialogueStartTimerKey("DialogueDetectionStartTimer");
CombatBlackboardKey<AITimer> DetectionDialogueTransitionTimerKey("DialogueDetectionTransitionTimer");

}  // namespace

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

bool CombatDialogueManager::CheckDialogueTimer(CombatController *apCombatController, int aiDialogueType, int aiDialogueTopic,
    float afOverrideTimer) const {
    CombatDialogueTopicData *ptopicData = 0;
    switch (aiDialogueType) {
    case 3:
        if (static_cast<unsigned int>(aiDialogueTopic - 25) <= 20)
            ptopicData = &CombatDialogueTopicDataArray[aiDialogueTopic - 25];
        break;
    case 5:
        if (static_cast<unsigned int>(aiDialogueTopic - 63) <= 11)
            ptopicData = &DetectionDialogueTopicDataArray[aiDialogueTopic - 63];
        break;
    }
    return CheckDialogueTimer(apCombatController, ptopicData, afOverrideTimer);
}

void CombatDialogueManager::SetDialogueTimer(CombatController *apCombatController, int aiDialogueType, int aiDialogueTopic,
    bool abResult, float afTime) const {
    CombatDialogueTopicData *ptopicData = 0;
    switch (aiDialogueType) {
    case 3:
        if (aiDialogueTopic >= 25 && aiDialogueTopic <= 45)
            ptopicData = &CombatDialogueTopicDataArray[aiDialogueTopic - 25];
        break;
    case 5:
        if (aiDialogueTopic >= 63 && aiDialogueTopic <= 74)
            ptopicData = &DetectionDialogueTopicDataArray[aiDialogueTopic - 63];
        break;
    }
    SetDialogueTimer(apCombatController, ptopicData, abResult, afTime);
}

void CombatDialogueManager::SetDialogueTimer(CombatBlackboard *apCombatBlackboard, int aiDialogueType, int aiDialogueTopic,
    float afTime) const {
    CombatDialogueTopicData *ptopicData = 0;
    switch (aiDialogueType) {
    case 5:
        if (static_cast<unsigned int>(aiDialogueTopic - 63) <= 11)
            ptopicData = &DetectionDialogueTopicDataArray[aiDialogueTopic - 63];
        break;
    case 3:
        if (static_cast<unsigned int>(aiDialogueTopic - 25) <= 20)
            ptopicData = &CombatDialogueTopicDataArray[aiDialogueTopic - 25];
        break;
    }
    if (!apCombatBlackboard || !ptopicData || !ptopicData->pTimerKey)
        return;
    float ftime = afTime;
    if (ftime < 0.0f)
        ftime = RandomFloat(ptopicData->pTimeMinSetting->Float(), ptopicData->pTimeMaxSetting->Float());
    AITimer timer;
    timer.SetTargetTime(ftime);
    timer.Restart();
    apCombatBlackboard->Set(*ptopicData->pTimerKey, timer);
}
