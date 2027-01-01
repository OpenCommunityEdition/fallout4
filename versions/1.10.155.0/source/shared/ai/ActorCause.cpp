#include "bscore/bsautolock.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "game/ai/actor.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/actorcause.h"
#include "shared/misc/handlemanager.h"

namespace { extern BSNonReentrantSpinLock kCauseLock; }
namespace { extern BSTArray<ActorCause *> kCauseList; }
namespace { extern unsigned int iActorCauseIDCounter; }

namespace {

BSTArray<ActorCause *, BSTArrayHeapAllocator> kCauseList;

}  // namespace

bool ActorCause::IsValid() {
    return BSPointerHandleManagerInterface<Actor, HandleManager>::IsValid(hActor);
}

void ActorCause::Invalidate() {
    hActor = BSUntypedPointerHandle<21, 5>::hNull;
    kOrigin = NiPoint3::ZERO;
}

void ActorCause::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&kOrigin, 12, 4);
    apLoadGameBuffer->LoadDataEndian(&iActorCauseID, 4, 4);
    apLoadGameBuffer->LoadFormID(hActor);
}

void ActorCause::SaveActorCausesList(BGSSaveGameBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveData(&iActorCauseIDCounter, 4, 0);
    BSAutoLock<BSNonReentrantSpinLock> l(kCauseLock);
    unsigned int saveGameArrayCount = kCauseList.QSize();
    apSaveGameBuffer->SaveVariableSizedValue(saveGameArrayCount);
    for (unsigned int arrayLoop = 0; arrayLoop < saveGameArrayCount; ++arrayLoop)
        kCauseList[arrayLoop]->SaveGame(apSaveGameBuffer);
}

void ActorCause::LoadActorCausesList(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&iActorCauseIDCounter, 4, 4);
    unsigned int uiLoadVariableSizedValue = apLoadGameBuffer->LoadVariableSizedValue();
    for (unsigned int i = 0; i < uiLoadVariableSizedValue; ++i) {
        ActorCause *pActorCause = new ActorCause;
        apLoadGameBuffer->LoadDataEndian(&pActorCause->kOrigin, 12, 4);
        apLoadGameBuffer->LoadDataEndian(&pActorCause->iActorCauseID, 4, 4);
        apLoadGameBuffer->LoadFormID(*reinterpret_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > *>(pActorCause));
    }
}

void ActorCause::RevertActorCausesList(BGSLoadGameBuffer *) {
    kCauseList.Clear(true);
}
