#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsquestobjective.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesquesttarget.h"

BGSQuestObjective::BGSQuestObjective() : usIndex(0) {
    strDisplayText.SetString("");
    bInitialized = false;
    cState = 0;
    pOwnerQuest = 0;
    uiFlags = 0;
    uiNumTargets = 0;
    pTargetsA = 0;
}

BGSQuestObjective::~BGSQuestObjective() {
    ClearTargetList();
}

void BGSQuestObjective::InitializeData() {
    usIndex = 0;
    strDisplayText.SetString("");
    bInitialized = false;
    cState = 0;
    pOwnerQuest = 0;
    uiFlags = 0;
    uiNumTargets = 0;
    pTargetsA = 0;
}

void BGSQuestObjective::ClearData() {
    ClearTargetList();
}

void BGSQuestObjective::InitItem(TESQuest *apUser) {
    if (!bInitialized) {
        pOwnerQuest = apUser;
        for (unsigned int i = 0; i < uiNumTargets; ++i)
            pTargetsA[i]->InitItem(apUser);
        bInitialized = true;
    }
}

SettingT<GameSettingCollection> uQuestTargetRepathInterval("uQuestTargetRepathInterval", 5u);
