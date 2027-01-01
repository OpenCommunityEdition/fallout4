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
