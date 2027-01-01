#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/ai/bgsprocedureorbit.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/pathfinding/pathing/pathingrequest.h"

unsigned int BGSProcedureOrbit::GetNumParamsExpected() const {
    return 5;
}

bool BGSProcedureOrbit::GetContinueWhenDone() const {
    return true;
}

BGSProcedureOrbitExecState::BGSProcedureOrbitExecState() : pTargetLocation(0), bInitInFlight(false), bHasPathingRequest(false) {}

BGSProcedureOrbitExecState::~BGSProcedureOrbitExecState() {
    BGSProcedureOrbitExecState::RecycleChildren();
}

void BGSProcedureOrbitExecState::RecycleChildren() {
    const IAIWorldLocation *pTargetLocation2 = pTargetLocation;
    if (pTargetLocation2) {
        const BSFixedString &kType = pTargetLocation2->QType();
        const IBSTCreator<IAIWorldLocation> *pFactory = BSTSingletonImplicit<BSTFactoryManager<BSFixedString,
            IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> >::QInstance().GetFactory(kType);
        if (pFactory)
            pFactory->Destroy(pTargetLocation2);
    }
    pTargetLocation = 0;
}
