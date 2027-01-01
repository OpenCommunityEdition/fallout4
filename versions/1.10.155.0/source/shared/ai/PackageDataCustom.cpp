#include "bssystem/bstsmartpointer.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedatacustom.h"
#include "shared/ai/packagedatacustom.local.h"

namespace CustomUtils {

HasForceGreetVisitor::HasForceGreetVisitor() : bHasForceGreet(false) {}

}  // namespace CustomUtils

bool CustomUtils::HasForceGreetVisitor::QResult() {
    return bHasForceGreet;
}

void CustomUtils::HasForceGreetVisitor::VisitProcedure(const IProcedure *apProcedure) {
    bHasForceGreet = static_cast<unsigned char>(static_cast<unsigned __int64>(const_cast<IProcedure *>(apProcedure)->IsForceGreet()));
}

bool CustomUtils::HasForceGreetVisitor::IsDone() {
    return bHasForceGreet;
}

bool TESCustomPackageData::IsVersionCurrent(unsigned int auiVersion) const {
    unsigned int uicurrentVersion = iVersion;
    TESPackage *pPackage = pTemplateParent;
    if (pPackage) {
        TESCustomPackageData *pparentCustomData = pPackage->GetCustomPackageData();
        if (pparentCustomData)
            uicurrentVersion = pparentCustomData->iVersion;
    }
    return auiVersion >= uicurrentVersion;
}

void TESCustomPackageData::SetName(const IPackageData *apPackData, const char *acName) {
    unsigned char uid = Data.GetUIDForData(apPackData);
    if (uid != 255) {
        BGSPackageDataNameMap *target = spNameMap.GetPtr();
        if (target)
            target->SetName(uid, acName);
    }
}

const char *TESCustomPackageData::GetName(const IPackageData *apPackData) const {
    unsigned char uid = Data.GetUIDForData(apPackData);
    if (uid != 255) {
        BGSPackageDataNameMap *table = spNameMap.GetPtr();
        if (table)
            return table->GetName(uid);
    }
    return "<unknown>";
}

void TESCustomPackageData::SaveGame(BGSSaveFormBuffer *) {
}

void TESCustomPackageData::LoadGame(BGSLoadFormBuffer *) {
}
