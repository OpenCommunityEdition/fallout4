#include "shared/tesforms/objects/bgsdebris.h"

BGSDebris::~BGSDebris() {
    BGSDebris::ClearData();
}

void BGSDebris::InitializeData() {}

void BGSDebrisData::Copy(BGSDebrisData *apCopy) {
    if (apCopy) {
        cPercentage = apCopy->cPercentage;
        SetFileName(apCopy->pFileName);
        cFlags = apCopy->cFlags;
    }
}
