#include "bscore/memorymanager.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/packagedata.h"
#include "shared/ai/packagedatafollow.h"
#include "shared/ai/packagelocation.h"
#include "shared/formcomponents/tesform.h"

TESFollowPackageData::TESFollowPackageData() {
    pStartLocation = 0;
    fTriggerRadius = 0.0f;
}

TESFollowPackageData::TESFollowPackageData(PACK_FOLLOW_DATA eFolData) : pStartLocation(0), fTriggerRadius(eFolData.fTriggerRadius) {}

TESFollowPackageData::~TESFollowPackageData() {
    delete pStartLocation;
}

void TESFollowPackageData::Copy(TESPackageData *apCopy, TESForm *) {
    TESFollowPackageData *pcopy = dynamic_cast<TESFollowPackageData *>(apCopy);
    if (pcopy) {
        fTriggerRadius = pcopy->fTriggerRadius;
        if (pStartLocation) {
            delete pStartLocation;
            pStartLocation = 0;
        }
        if (pcopy->pStartLocation) {
            pStartLocation = new PackageLocation;
            pStartLocation->Copy(pcopy->pStartLocation, false);
        }
    }
}

void TESFollowPackageData::InitItem(TESForm *) {
}

void TESFollowPackageData::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&fTriggerRadius), 4);
    bool bhasLocation = false;
    apLoadGameBuffer->LoadData(&bhasLocation, 1);
    if (bhasLocation) {
        PackageLocation *loaded = new PackageLocation;
        pStartLocation = loaded;
        loaded->LoadGame(apLoadGameBuffer);
    }
}
