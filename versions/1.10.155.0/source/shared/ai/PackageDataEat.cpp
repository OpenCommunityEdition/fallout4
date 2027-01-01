#include "bscore/memorymanager.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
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

void TESEatPackageData::Copy(TESPackageData *apPackageData, TESForm *apForm) {
    TESEatPackageData *pEatPackageData = dynamic_cast<TESEatPackageData *>(apPackageData);
    if (pEatPackageData) {
        if (pSearchLocation) {
            delete pSearchLocation;
            pSearchLocation = 0;
        }
        if (pEatPackageData->pSearchLocation) {
            PackageLocation *pPackageLocation = new PackageLocation;
            pSearchLocation = pPackageLocation;
            pPackageLocation->Copy(pEatPackageData->pSearchLocation, false);
        }
    }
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

void TESEatPackageData::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    bool bResult = false;
    apLoadGameBuffer->LoadDataEndian(&bResult, 1, 1);
    if (bResult) {
        PackageLocation *pPackageLocation = new PackageLocation;
        pSearchLocation = pPackageLocation;
        pPackageLocation->LoadGame(apLoadGameBuffer);
    }
}
