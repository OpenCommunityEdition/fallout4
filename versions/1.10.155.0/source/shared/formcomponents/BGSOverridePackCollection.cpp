#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsoverridepackcollection.h"
#include "shared/formcomponents/bgsoverridepackcollection.local.h"
#include "shared/tesforms/character/tesquest.h"

BGSOverridePackCollection::BGSOverridePackCollection() : pSpectatorOverRidePackList(0), pObserveCorpseOverRidePackList(0),
                                                     pGuardWarnOverRidePackList(0), pEnterCombatOverRidePackList(0),
                                                     pFollowerCommandPackList(0), pElevatorOverRidePackList(0) {}

BGSOverridePackCollection::~BGSOverridePackCollection() {}

void BGSOverridePackCollection::InitializeDataComponent() {
    pSpectatorOverRidePackList = 0;
    pObserveCorpseOverRidePackList = 0;
    pGuardWarnOverRidePackList = 0;
    pEnterCombatOverRidePackList = 0;
    pFollowerCommandPackList = 0;
    pElevatorOverRidePackList = 0;
}

void BGSOverridePackCollection::ClearDataComponent() {}

void BGSOverridePackCollection::CopyComponent(BaseFormComponent *apCopyFC) {
    BGSOverridePackCollection *pcopy = dynamic_cast<BGSOverridePackCollection *>(apCopyFC);
    if (pcopy) {
        pSpectatorOverRidePackList = pcopy->pSpectatorOverRidePackList;
        pObserveCorpseOverRidePackList = pcopy->pObserveCorpseOverRidePackList;
        pGuardWarnOverRidePackList = pcopy->pGuardWarnOverRidePackList;
        pEnterCombatOverRidePackList = pcopy->pEnterCombatOverRidePackList;
        pFollowerCommandPackList = pcopy->pFollowerCommandPackList;
        pElevatorOverRidePackList = pcopy->pElevatorOverRidePackList;
    }
}

namespace {

PackListFilterFunc::PackListFilterFunc(const TESQuest *apFilterQuest) : pFilterQuest(apFilterQuest), bValid(true) {}

bool PackListFilterFunc::QValid() const {
    return bValid;
}

}  // namespace
