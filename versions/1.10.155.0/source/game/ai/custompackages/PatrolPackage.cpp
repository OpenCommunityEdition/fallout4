#include "bscore/bstarray.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "game/ai/actor.h"
#include "game/ai/custompackages/patrolpackage.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

bool PatrolActorPackageData::Init(Actor *apActor, BSPointerHandle<TESObjectREFR> ahInitialRef, bool abRepeatable,
    bool abStartAtNearestPoint, bool abWaitForOccupiedPoints) {
    unsigned int local;
    hActor = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(apActor);
    bPatrolDirection = true;
    iCurrentReference = 0;
    iLoopAroundIndex = 0;
    local = ahInitialRef;
    bool bvalid = BuildReferenceArray(*reinterpret_cast<BSPointerHandle<TESObjectREFR> *>(&local), abRepeatable);
    SetCurrentReference(0, abWaitForOccupiedPoints);
    if (bvalid && abStartAtNearestPoint)
        StartAtNearestPoint(apActor->GetLocationOnReference(), abRepeatable, abWaitForOccupiedPoints);
    return bvalid;
}

bool PatrolActorPackageData::QHasPatrolPoints() const {
    return References.QSize() != 0;
}
