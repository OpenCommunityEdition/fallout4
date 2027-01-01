#include "bscore/memorymanager.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/packagedata.h"
#include "shared/ai/packagedatauseitem.h"
#include "shared/ai/packagelocation.h"
#include "shared/formcomponents/tesform.h"

TESUseItemPackageData::TESUseItemPackageData() {
    pSearchLocation = 0;
}

TESUseItemPackageData::~TESUseItemPackageData() {
    delete pSearchLocation;
}

void TESUseItemPackageData::Copy(TESPackageData *apCopy, TESForm *) {
    TESUseItemPackageData *pcopy = dynamic_cast<TESUseItemPackageData *>(apCopy);
    if (pcopy) {
        if (pSearchLocation) {
            delete pSearchLocation;
            pSearchLocation = 0;
        }
        if (pcopy->pSearchLocation) {
            pSearchLocation = new PackageLocation;
            pSearchLocation->Copy(pcopy->pSearchLocation, false);
        }
    }
}

bool TESUseItemPackageData::Compare(TESPackageData *apCompare) {
    TESUseItemPackageData *pcomp = dynamic_cast<TESUseItemPackageData *>(apCompare);
    if (!pcomp)
        return true;
    if (pSearchLocation) {
        if (pSearchLocation->Compare(pcomp->pSearchLocation))
            return true;
    } else if (pcomp->pSearchLocation)
        return true;
    return false;
}

void TESUseItemPackageData::InitItem(TESForm *) {
}

void TESUseItemPackageData::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    bool bResult = false;
    apLoadGameBuffer->LoadDataEndian(&bResult, 1, 1);
    if (bResult) {
        PackageLocation *pPackageLocation = new PackageLocation;
        pSearchLocation = pPackageLocation;
        pPackageLocation->LoadGame(apLoadGameBuffer);
    }
}
