#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/custompackages/custompackage.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/ai/bgsprocedurelockunlock.h"
#include "shared/ai/iaiworldlocation.h"

unsigned int BGSProcedureLock::GetNumParamsExpected() const {
    return 2;
}

BGSProcedureLockUnlockExecState::BGSProcedureLockUnlockExecState() : pLocation(0), bLock(true), bDone(false), bWarnBeforeLocking(true) {}

unsigned int BGSProcedureUnlock::GetNumParamsExpected() const {
    return 1;
}

void BGSProcedureLockUnlockExecState::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer, CustomActorPackageData *) {
    bool bhasLocation = pLocation != 0;
    if (1 == 1)
        apSaveGameBuffer->SaveData(&bhasLocation, 1, 0);
    else
        apSaveGameBuffer->SaveDataEndian(&bhasLocation, 1, 1, 0);
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(const_cast<IAIWorldLocation *>(pLocation)->QType().QString(), 0);
        const_cast<IAIWorldLocation *>(pLocation)->SaveGame(apSaveGameBuffer);
    }
    if (1 == 1)
        apSaveGameBuffer->SaveData(&bLock, 1, 0);
    else
        apSaveGameBuffer->SaveDataEndian(&bLock, 1, 1, 0);
    if (1 == 1)
        apSaveGameBuffer->SaveData(&bDone, 1, 0);
    else
        apSaveGameBuffer->SaveDataEndian(&bDone, 1, 1, 0);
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
