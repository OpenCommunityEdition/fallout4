#include <intrin.h>
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatdefs.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

void CombatBehaviorResource::ForceReleaseResource(CombatBehaviorThread *apThread) {
    if (pOwner == apThread)
        ReleaseResource(apThread->QParentThread());
}

void CombatBehaviorResource::SetOwner(CombatBehaviorThread *apThread) {
    if (!pOwner || !apThread->CheckParent(pOwner))
        pOwner = apThread;
}

void CombatBehaviorResource::ClearOwner(CombatBehaviorThread *apThread) {
    if (apThread == pOwner) {
        pOwner = nullptr;
        if (!ThreadArray.QEmpty()) {
            CombatBehaviorThread *pthread = ThreadArray.GetLast().Second;
            if (!InterruptedThreadStack.QEmpty()) {
                pOwner = InterruptedThreadStack.GetLast();
                pOwner->Unsuspend();
                if (!pOwner->CheckRelated(pthread))
                    pOwner->Abort();
                InterruptedThreadStack.RemoveLast();
            } else {
                pthread->Resume();
            }
        }
    }
}

CombatBehaviorAcquireResource::~CombatBehaviorAcquireResource() {
    CombatBehaviorThread *handle = pChildThread;
    delete handle;
}

void CombatBehaviorAcquireResource::Exit() {
    spResource->ReleaseResource(CombatBehaviorController::QCurrentThread());
}

void CombatBehaviorAcquireResource::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveString(spResource->QID().QString(), 0);
    apSaveGameBuffer->SaveData(&uiPriority, 4, 0);
    Flags.SaveGame(apSaveGameBuffer);
    if (QFlag(0x80000000))
        CombatBehaviorThread::Save(apSaveGameBuffer, pChildThread);
}

CombatBehaviorResetResource::CombatBehaviorResetResource(const BSFixedString &arResourceID) {
    spResource = 0;
    CombatBehaviorController::QCurrentThread()->QController()->GetResource(arResourceID, spResource);
}

void CombatBehaviorResetResource::Update() {
    CombatBehaviorController::QCurrentThread()->Ascend();
}

void CombatBehaviorResetResource::Exit() {
    spResource->FinishReset(CombatBehaviorController::QCurrentThread());
}

void CombatBehaviorResetResource::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveString(spResource->QID().QString(), 0);
}

void CombatBehaviorResetResource::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    BSFixedString kFixedString;
    apLoadGameBuffer->LoadStringA(kFixedString);
    CombatBehaviorController::QCurrentThread()->QController()->GetResource(kFixedString, spResource);
}

CombatBehaviorChangeResourcePriority::CombatBehaviorChangeResourcePriority(const BSFixedString &arResourceID, unsigned int auiPriority) {
    spResource = 0;
    uiPriority = auiPriority;
    uiPreviousPriority = 0;
    CombatBehaviorController::QCurrentThread()->QController()->GetResource(arResourceID, spResource);
}

void CombatBehaviorChangeResourcePriority::Exit() {
    if (uiPreviousPriority != 0)
        spResource->ChangePriority(*CombatBehaviorController::QCurrentThread(), uiPreviousPriority);
}

void CombatBehaviorChangeResourcePriority::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveString(spResource->QID().QString(), 0);
    apSaveGameBuffer->SaveData(&uiPriority, 4, 0);
    apSaveGameBuffer->SaveData(&uiPreviousPriority, 4, 0);
}

void CombatBehaviorChangeResourcePriority::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    BSFixedString kFixedString;
    apLoadGameBuffer->LoadStringA(kFixedString);
    CombatBehaviorController::QCurrentThread()->QController()->GetResource(kFixedString, spResource);
    apLoadGameBuffer->LoadDataEndian(&uiPriority, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&uiPreviousPriority, 4, 4);
}
