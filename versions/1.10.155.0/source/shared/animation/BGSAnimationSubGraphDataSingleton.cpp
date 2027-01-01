#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsassert.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.local.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\Animation\\BGSAnimationSubGraphDataSingleton.cpp"

SubGraphDataArray &RaceSubGraphData::GetSubGraphDataArray(BGSAnimationSubGraphDataSingleton::Role aeRole, bool abFirst) {
    unsigned int combined = aeRole << 1 | abFirst;
    return SubGraphDataArrayA[combined];
}

const SubGraphDataArray &RaceSubGraphData::GetSubGraphDataArray(BGSAnimationSubGraphDataSingleton::Role aeRole, bool abFirst) const {
    unsigned int combined = aeRole << 1 | abFirst;
    return SubGraphDataArrayA[combined];
}

unsigned int RaceSubGraphData::QOwnedRace() const {
    if (OwnedRaceA.QSize())
        return OwnedRaceA[0];
    return 0xFFFFFFFF;
}

void RaceSubGraphData::SetOwnedRace(unsigned int aOwnerRaceC) {
    if (OwnedRaceA.QEmpty())
        OwnedRaceA.Add(aOwnerRaceC);
}

bool RaceSubGraphData::QInUse() const {
    return ucUseCount > 0;
}

BGSAnimationSubGraphDataSingleton::BGSAnimationSubGraphDataSingleton() : DataLock(BSReadWriteLock()) {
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
    BSASSERT(824, ucUseCount != 0, "Postcondition: Use count rollover!");
}

SubGraphData::SubGraphData() : eRole(BGSAnimationSubGraphDataSingleton::SGR_COUNT), uiRank(0), uiOrder(0), OwnedRaceIndex(0xFFFF),
                           bFirst(false) {}

SubGraphData::SubGraphData(const SubGraphData &arCopy) : Identifier(arCopy.Identifier), ActorKeywordA(arCopy.ActorKeywordA),
    TargetKeywordA(arCopy.TargetKeywordA), AnimationPathA(arCopy.AnimationPathA), eRole(arCopy.eRole), GraphName(arCopy.GraphName),
    uiRank(arCopy.uiRank), uiOrder(arCopy.uiOrder), OwnedRaceIndex(arCopy.OwnedRaceIndex), bFirst(arCopy.bFirst) {
}
