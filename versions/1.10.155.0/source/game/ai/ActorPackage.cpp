#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actorpackage.h"
#include "game/ai/actorpackagedata.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/package.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern const char *PackageTypeNames[45];
void SaveGameWarning(const char *apMessage, ...);

ActorPackage::ActorPackage() : pPackage(0), pData(0), iCurrentProcedureIndex(-1), fPackageStartTime(-1.0f), iModifiedPackageFlag(0),
                           iModifiedInterruptFlag(0), ucActorPackageFlags(0), ucPreferredSpeed(0) {}

ActorPackage::~ActorPackage() {
    {
        BSAutoLock<BSSpinLock> l(PackageLock);
        ActorPackageData *pdelete = pData;
        if (pdelete) {
            pData = 0;
            delete pdelete;
        }
    }
    if (pData)
        pData->ClearProcedureExecState();
}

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

void ActorPackage::FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    if (ucActorPackageFlags & 1) {
        ucActorPackageFlags &= ~0x1;
    } else if (pPackage && TESDataHandler::QInstance().IsFormIDCreated(pPackage->GetFormID()))
        pPackage->FinishLoadGame(apLoadGameBuffer);
    if (pData && pPackage && pPackage->GetPackType() != pData->GetPackageType()) {
        SaveGameWarning("Package '%s' (%08X) changed type from %s to %s, so the actor package data was replaced",
            pPackage->GetFormEditorID(), pPackage->GetFormID(), PackageTypeNames[pData->GetPackageType()],
            PackageTypeNames[pPackage->GetPackType()]);
        SetPackageData(ActorPackageData::CreateActorPackageData(pPackage));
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
