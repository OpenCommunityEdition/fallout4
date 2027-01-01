#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedurelockunlock.h"
#include "shared/ai/iaiworldlocation.h"

unsigned int BGSProcedureLock::GetNumParamsExpected() const {
    return 2;
}

BGSProcedureLockUnlockExecState::BGSProcedureLockUnlockExecState() : pLocation(0), bLock(true), bDone(false), bWarnBeforeLocking(true) {}

unsigned int BGSProcedureUnlock::GetNumParamsExpected() const {
    return 1;
}

void BGSProcedureLockUnlockExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    if (pLocation)
        const_cast<IAIWorldLocation *>(pLocation)->InitLoadGame(apLoadGameBuffer);
}

BGSProcedureLockUnlockExecState::~BGSProcedureLockUnlockExecState() {
    BGSProcedureLockUnlockExecState::RecycleChildren();
}

void BGSProcedureLockUnlockExecState::RecycleChildren() {
    const IAIWorldLocation *pLocation2 = pLocation;
    if (pLocation2) {
        const BSFixedString &kType = pLocation2->QType();
        const IBSTCreator<IAIWorldLocation> *pFactory = BSTSingletonImplicit<BSTFactoryManager<BSFixedString,
            IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> >::QInstance().GetFactory(kType);
        if (pFactory)
            pFactory->Destroy(pLocation2);
    }
    pLocation = 0;
}
