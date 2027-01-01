#include "bscore/memorymanager.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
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

void TESEscortPackageData::Copy(TESPackageData *apPackageData, TESForm *apForm) {
    TESEscortPackageData *pEscortPackageData = dynamic_cast<TESEscortPackageData *>(apPackageData);
    if (pEscortPackageData) {
        if (pSearchLocation) {
            delete pSearchLocation;
            pSearchLocation = 0;
        }
        if (pEscortPackageData->pSearchLocation) {
            PackageLocation *pPackageLocation = new PackageLocation;
            pSearchLocation = pPackageLocation;
            pPackageLocation->Copy(pEscortPackageData->pSearchLocation, false);
        }
        iFollowPackRadius = pEscortPackageData->iFollowPackRadius;
    }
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

void TESEscortPackageData::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&iFollowPackRadius, 4, 4);
    bool bResult = false;
    apLoadGameBuffer->LoadDataEndian(&bResult, 1, 1);
    if (bResult) {
        PackageLocation *pPackageLocation = new PackageLocation;
        pSearchLocation = pPackageLocation;
        pPackageLocation->LoadGame(apLoadGameBuffer);
    }
}
