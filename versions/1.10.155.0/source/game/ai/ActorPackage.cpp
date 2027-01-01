#include "bscore/bsspinlock.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actorpackage.h"
#include "game/ai/actorpackagedata.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/package.h"

ActorPackage::ActorPackage() : pPackage(0), pData(0), iCurrentProcedureIndex(-1), fPackageStartTime(-1.0f), iModifiedPackageFlag(0),
                           iModifiedInterruptFlag(0), ucActorPackageFlags(0), ucPreferredSpeed(0) {}

void ActorPackage::StealInstanceData() {
    pData = 0;
}

IProcedureTreeExecState *ActorPackage::GetProcedureExecState() const {
    if (pData)
        return pData->GetProcedureExecState();
    return 0;
}

void ActorPackage::SetProcedureExecState(IProcedureTreeExecState &apProcedureExecState) {
    if (pData)
        pData->SetProcedureExecState(apProcedureExecState);
}

void ActorPackage::ClearProcedureExecState() {
    if (pData)
        pData->ClearProcedureExecState();
}

void ActorPackage::ResetFlagsFromBasePackage() {
    iModifiedPackageFlag = pPackage->GetPackageFlags();
    iModifiedInterruptFlag = pPackage->GetFOFlags();
    ucPreferredSpeed = static_cast<unsigned char>(pPackage->QMaxSpeed());
}

void ActorPackage::ApplyFlagOverrides(const BGSPackageFlagOverrides *apOverrides) {
    if (apOverrides) {
        iModifiedPackageFlag &= ~apOverrides->iPackageFlagsOverrideToFalse;
        iModifiedInterruptFlag &= ~apOverrides->iInterruptFlagsOverrideToFalse;
        iModifiedPackageFlag |= apOverrides->iPackageFlagsOverrideToTrue;
        iModifiedInterruptFlag |= apOverrides->iInterruptFlagsOverrideToTrue;
        if ((apOverrides->iPackageFlagsOverrideToTrue & 0x2000) != 0)
            ucPreferredSpeed = apOverrides->ucPreferredSpeed;
    }
}

void ActorPackage::Revert(BGSLoadFormBuffer *apLoadFormBuffer) {
    NullOut();
}

void ActorPackage::SetPackage(IProcedureTreeExecState *apOldExecState, BGSProcedureCleanUpContext &arContext, TESPackage &arNewPackage) {
    if (&arNewPackage != pPackage) {
        ClearPackage(apOldExecState, arContext);
        (&arNewPackage)->IncRefCount();
        pPackage = &arNewPackage;
    }
}
