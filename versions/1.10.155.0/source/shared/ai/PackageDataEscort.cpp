#include "shared/ai/packagedata.h"
#include "shared/ai/packagedataescort.h"
#include "shared/ai/packagelocation.h"
#include "shared/formcomponents/tesform.h"

TESEscortPackageData::TESEscortPackageData() {
    pSearchLocation = 0;
    iFollowPackRadius = 200;
}

TESEscortPackageData::TESEscortPackageData(PACK_ESCORT_DATA &aEscData) {
    pSearchLocation = 0;
    iFollowPackRadius = aEscData.iFollowPackRadius;
}

TESEscortPackageData::~TESEscortPackageData() {
    delete pSearchLocation;
}

bool TESEscortPackageData::Compare(TESPackageData *apCompare) {
    TESEscortPackageData *pcomp = dynamic_cast<TESEscortPackageData *>(apCompare);
    if (!pcomp)
        return true;
    if (pSearchLocation) {
        if (pSearchLocation->Compare(pcomp->pSearchLocation))
            return true;
    } else if (pcomp->pSearchLocation)
        return true;
    if (iFollowPackRadius != pcomp->iFollowPackRadius)
        return true;
    return false;
}

void TESEscortPackageData::InitItem(TESForm *) {
}
