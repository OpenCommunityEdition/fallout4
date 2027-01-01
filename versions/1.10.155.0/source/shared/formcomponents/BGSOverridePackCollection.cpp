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
    BGSOverridePackCollection *pOverridePackCollection = dynamic_cast<BGSOverridePackCollection *>(apCopyFC);
    if (pOverridePackCollection) {
        pSpectatorOverRidePackList = pOverridePackCollection->pSpectatorOverRidePackList;
        pObserveCorpseOverRidePackList = pOverridePackCollection->pObserveCorpseOverRidePackList;
        pGuardWarnOverRidePackList = pOverridePackCollection->pGuardWarnOverRidePackList;
        pEnterCombatOverRidePackList = pOverridePackCollection->pEnterCombatOverRidePackList;
        pFollowerCommandPackList = pOverridePackCollection->pFollowerCommandPackList;
        pElevatorOverRidePackList = pOverridePackCollection->pElevatorOverRidePackList;
    }
}

namespace {

PackListFilterFunc::PackListFilterFunc(const TESQuest *apFilterQuest) : pFilterQuest(apFilterQuest), bValid(true) {}

bool PackListFilterFunc::QValid() const {
    return bValid;
}

}  // namespace
