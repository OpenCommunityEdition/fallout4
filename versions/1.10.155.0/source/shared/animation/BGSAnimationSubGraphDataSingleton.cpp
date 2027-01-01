#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.local.h"

bool RaceSubGraphData::QInUse() const {
    return ucUseCount > 0;
}

BGSAnimationSubGraphDataSingleton::~BGSAnimationSubGraphDataSingleton() {}

void BGSAnimationSubGraphDataSingleton::RemoveRaceSubGraphDataUse(unsigned int auiIndex, unsigned int auiRaceFormID) {
    if (auiIndex < RaceSubGraphDataA.QSize()) {
        RaceSubGraphDataA[auiIndex].RemoveDataForRace(auiRaceFormID);
        RaceSubGraphDataA[auiIndex].DecrementUseCount();
    }
}

RaceSubGraphData::~RaceSubGraphData() {}

void RaceSubGraphData::IncrementUseCount() {
    ++ucUseCount;
}

SubGraphData::SubGraphData() : eRole(BGSAnimationSubGraphDataSingleton::SGR_COUNT), uiRank(0), uiOrder(0), OwnedRaceIndex(0xFFFF),
                           bFirst(false) {}
