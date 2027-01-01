#include "bscore/bstevent.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsquestobjective.h"

namespace ObjectiveState { namespace { BSTEventSource<Event> &QEventSource(); } }

namespace ObjectiveState {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace ObjectiveState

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

SettingT<GameSettingCollection> uQuestTargetRepathInterval("uQuestTargetRepathInterval", 5u);
