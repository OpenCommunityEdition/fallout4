#include "shared/ai/packagedata.h"
#include "shared/ai/packagedataeat.h"
#include "shared/ai/packagelocation.h"
#include "shared/formcomponents/tesform.h"

TESEatPackageData::TESEatPackageData() {
    pSearchLocation = 0;
}

TESEatPackageData::~TESEatPackageData() {
    delete pSearchLocation;
}

bool TESEatPackageData::Compare(TESPackageData *apCompare) {
    TESEatPackageData *pcomp = dynamic_cast<TESEatPackageData *>(apCompare);
    if (!pcomp)
        return true;
    if (pSearchLocation) {
        if (pSearchLocation->Compare(pcomp->pSearchLocation))
            return true;
    } else if (pcomp->pSearchLocation)
        return true;
    return false;
}

void TESEatPackageData::InitItem(TESForm *) {
}
