#include "shared/ai/packagedata.h"
#include "shared/ai/packagedataambush.h"
#include "shared/ai/packagelocation.h"
#include "shared/formcomponents/tesform.h"

TESAmbushPackageData::TESAmbushPackageData() {
    pAmbushLocation = 0;
}

TESAmbushPackageData::~TESAmbushPackageData() {
    delete pAmbushLocation;
}

bool TESAmbushPackageData::Compare(TESPackageData *apCompare) {
    TESAmbushPackageData *pcomp = dynamic_cast<TESAmbushPackageData *>(apCompare);
    if (!pcomp)
        return true;
    if (pAmbushLocation) {
        if (pAmbushLocation->Compare(pcomp->pAmbushLocation))
            return true;
    } else if (pcomp->pAmbushLocation)
        return true;
    return false;
}

void TESAmbushPackageData::InitItem(TESForm *) {
}
