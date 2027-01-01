#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "game/ai/actorpackagedata.h"
#include "game/ai/custompackages/custompackage.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedatacustom.h"
#include "shared/formcomponents/tesform.h"
#ifdef BETAVERSION
#include "bsmenu/idebugtext.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#endif

void SaveGameWarning(const char *apMessage, ...);

CustomActorPackageData::CustomActorPackageData(TESPackage *apPackage) : pProcedureExecState(0) {
    if (apPackage) {
        TESCustomPackageData *pCustomPackageData = apPackage->GetCustomPackageData();
        if (pCustomPackageData)
            PackageData.Copy(pCustomPackageData->QData());
    }
}

CustomActorPackageData::~CustomActorPackageData() {
    CustomActorPackageData::ClearProcedureExecState();
}

IProcedureTreeExecState *CustomActorPackageData::GetProcedureExecState() {
    return pProcedureExecState;
}

void CustomActorPackageData::SetProcedureExecState(IProcedureTreeExecState &apProcedureExecState) {
    pProcedureExecState = &apProcedureExecState;
}

#ifdef BETAVERSION
void CustomActorPackageData::RenderDebugInfo(IDebugText *apDebugText, Actor *apActor, TESForm *apParentForm,
                                             const BSTSmartPointer<BGSPackageDataNameMap,
                                             BSTSmartPointerIntrusiveRefCount> &arspNameMap) const {
    PackageData.RenderDebugInfo(apDebugText, apActor, apParentForm, arspNameMap);
}
#endif

void CustomActorPackageData::InitLoadGame(ActorPackageLoadFormBuffer *apCustomLoadGameBuffer) {
    TESPackage *ppack = apCustomLoadGameBuffer->pPackage;
    TESCustomPackageData *pcustomData = ppack ? ppack->GetCustomPackageData() : 0;
    if (ppack->GetPackProcedure() == PACKAGE_PROCEDURE_KEEP_AN_EYE_ON) {
        pcustomData->BuildKeepAnEyeOnProcedureTree();
    } else if (ppack->GetPackProcedure() == PACKAGE_PROCEDURE_WARN_TO_LEAVE) {
        pcustomData->BuildWarnToLeaveProcedureTree();
    } else if (ppack->GetPackProcedure() == PACKAGE_PROCEDURE_WAIT_FOR_DIALOGUE)
        pcustomData->BuildWaitForDialogueProcedureTree();
    if (pProcedureExecState) {
        pProcedureExecState->InitLoadGame(apCustomLoadGameBuffer->pBuffer);
        if (!ppack->IsCreated() && pcustomData && pcustomData->GetProcedureTree()) {
            if (!const_cast<IProcedureTreeItem *>(pcustomData->GetProcedureTree())->ValidateExecState(*pProcedureExecState)) {
                unsigned int formID = ppack->GetFormID();
                SaveGameWarning("Resetting out-of-date exec state data from savegame for package '%s' (%08X).",
                    ppack->GetFormEditorID(), formID);
                BGSProcedureTreeExecStateFactory::DestroySafe(pProcedureExecState);
                pProcedureExecState = 0;
                ResetPackData(ppack);
            }
        }
    }
}

void CustomActorPackageData::ResetPackData(TESPackage *apPack) {
    if (apPack) {
        TESCustomPackageData *pCustomPackageData = apPack->GetCustomPackageData();
        if (pCustomPackageData)
            PackageData.Copy(pCustomPackageData->QData());
        else
            BSWARNING(WARN_AI, "Unable to recreate default custom package data in ExtraDataList::InitLoadGame");
    } else {
        BSWARNING(WARN_AI, "Unable to recreate default custom package data in ExtraDataList::InitLoadGame");
    }
}
