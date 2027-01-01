#include "bscore/bstsingleton.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aitimer.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedurewander.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/pathfinding/pathing/pathingrequest.h"

SettingT<INISettingCollection> iFramesBetweenClosePointRequests("iFramesBetweenClosePointRequests:AI", 10);

unsigned int BGSProcedureWander::GetNumParamsExpected() const {
    return 4;
}

void BGSProcedureWanderExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    const IAIWorldLocation *pIAIWorldLocation = pLocation;
    if (pIAIWorldLocation)
        const_cast<IAIWorldLocation *>(pIAIWorldLocation)->InitLoadGame(apLoadGameBuffer);
}

BGSProcedureWanderExecState::BGSProcedureWanderExecState() : pLocation(0), fMinDist(0.0f), FramesWaitedForSuccess(0),
                                                         bPreferredOnly(false) {}

BGSProcedureWanderExecState::~BGSProcedureWanderExecState() {
    BGSProcedureWanderExecState::RecycleChildren();
}

void BGSProcedureWanderExecState::SetTimeRemaining(float afTime) {
    if (fDelayTimer.RemainingTime() > 0.0f)
        fDelayTimer.SetRemainingTime(afTime);
}

void BGSProcedureWanderExecState::RecycleChildren() {
    const IAIWorldLocation *pLocation2 = pLocation;
    if (pLocation2) {
        const BSFixedString &kType = pLocation2->QType();
        const IBSTCreator<IAIWorldLocation> *pFactory = BSTSingletonImplicit<BSTFactoryManager<BSFixedString,
            IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> >::QInstance().GetFactory(kType);
        if (pFactory)
            pFactory->Destroy(pLocation2);
    }
    pLocation = 0;
    spPathRequest = 0;
}
