#include "shared/fileio/tesfile.h"
#include "shared/tesforms/gameplay/decaldata.h"

DecalData::DecalData() {
    Data.fDecalMinHeight = 8.0f;
    Data.fDecalMaxHeight = 32.0f;
    Data.fDecalMinWidth = 8.0f;
    Data.fDecalMaxWidth = 32.0f;
    Data.cParallaxPasses = 72;
    Data.cFlags = 0;
    Data.fParallaxScale = 1.0f;
    Data.fDepth = 32.0f;
    Data.fShininess = 4.0f;
    Data.iColor = 0xFFFFFFFF;
}

DecalData::~DecalData() {}

void DecalData::Load(TESFile *apFile) {
    apFile->GetChunkData(this, 36);
}
