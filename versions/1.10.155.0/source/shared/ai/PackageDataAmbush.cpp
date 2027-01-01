#include "bscore/memorymanager.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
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

void TESAmbushPackageData::Copy(TESPackageData *apPackageData, TESForm *apForm) {
    TESAmbushPackageData *pAmbushPackageData = dynamic_cast<TESAmbushPackageData *>(apPackageData);
    if (pAmbushPackageData) {
        if (pAmbushLocation) {
            delete pAmbushLocation;
            pAmbushLocation = 0;
        }
        if (pAmbushPackageData->pAmbushLocation) {
            PackageLocation *pPackageLocation = new PackageLocation;
            pAmbushLocation = pPackageLocation;
            pPackageLocation->Copy(pAmbushPackageData->pAmbushLocation, false);
        }
    }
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

void TESAmbushPackageData::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    bool bResult = false;
    apLoadGameBuffer->LoadDataEndian(&bResult, 1, 1);
    if (bResult) {
        PackageLocation *pPackageLocation = new PackageLocation;
        pAmbushLocation = pPackageLocation;
        pPackageLocation->LoadGame(apLoadGameBuffer);
    }
}
