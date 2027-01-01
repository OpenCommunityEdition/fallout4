#include "game/ai/custompackages/custompackage.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedatacustom.h"

CustomActorPackageData::CustomActorPackageData(TESPackage *apPackage) : pProcedureExecState(0) {
    if (apPackage) {
        TESCustomPackageData *pCustomPackageData = apPackage->GetCustomPackageData();
        if (pCustomPackageData)
            PackageData.Copy(pCustomPackageData->QData());
    }
}

IProcedureTreeExecState *CustomActorPackageData::GetProcedureExecState() {
    return pProcedureExecState;
}

void CustomActorPackageData::SetProcedureExecState(IProcedureTreeExecState &apProcedureExecState) {
    pProcedureExecState = &apProcedureExecState;
}

void CustomActorPackageData::ResetPackData(TESPackage *apPack) {
    if (apPack) {
        TESCustomPackageData *pCustomPackageData = apPack->GetCustomPackageData();
        if (pCustomPackageData)
            PackageData.Copy(pCustomPackageData->QData());
    }
}
