#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bstsmartpointer.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedureactivate.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace {

int GetAmountToTake(TESObjectREFR *apTarget, TESBoundObject *apActivateObject, int auiNumToActivate) {
    unsigned int uiValue;
    if (apTarget->GetObjectReference() == apActivateObject)
        uiValue = 1;
    else
        uiValue = apTarget->GetInventoryObjectCount(apActivateObject);
    if (static_cast<int>(uiValue) < auiNumToActivate)
        auiNumToActivate = uiValue;
    return auiNumToActivate;
}

}  // namespace

unsigned int BGSProcedureActivate::GetNumParamsExpected() const {
    return 2;
}

void BGSProcedureActivateExecState::Init(IAITarget *apActivateItem, int aiNumToActivate, TESBoundObject *apAcquireObject,
    const IAIWorldLocation *apLocation, bool abLocationIsExactForFurniture) {
    pActivateItem = apActivateItem;
    pActivateObject = apAcquireObject;
    pLocation = apLocation;
    iNumToActivate = aiNumToActivate;
    fActivateAnimTimer = 0.0f;
    bActivateAnim = false;
    bLocationIsExactForFurniture = abLocationIsExactForFurniture;
}

void BGSProcedureActivateExecState::Init(BGSProcessContext &arContext, IAITarget *apActivateItem, int aiNumToActivate,
    TESBoundObject *apAcquireObject) {
    pActivateItem = apActivateItem;
    iNumToActivate = aiNumToActivate;
    fActivateAnimTimer = 0.0f;
    bActivateAnim = false;
    pActivateObject = apAcquireObject;
    SetLocationFromTarget(arContext);
}

void BGSProcedureActivateExecState::ActivationCompletionInfo::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(hActor);
    apLoadGameBuffer->LoadFormID(hTarget);
    apLoadGameBuffer->LoadDataEndian(&eType, 4, 4);
}

void BGSProcedureActivateExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    if (pLocation)
        const_cast<IAIWorldLocation *>(pLocation)->InitLoadGame(apLoadGameBuffer);
}

void BGSProcedureActivateExecState::SetExternalTarget(IAITarget *apTarget) {
    pActivateItem = apTarget;
}

void BGSProcedureActivateExecState::SetPathRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &arNewPath) {
    spRequest = arNewPath;
}

void BGSProcedureActivateExecState::GetPathingRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &arRequestOut) {
    arRequestOut = spRequest;
}
