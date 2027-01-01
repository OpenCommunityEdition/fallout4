#include "bscore/bsstring.h"
#include "bscore/memorymanager.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/testexture.h"
#include "shared/regions/tesregiondata.h"
#include "shared/regions/tesregiondatalandscape.h"
#include "shared/sharedenums.h"

TESRegionDataLandscape::~TESRegionDataLandscape() {
    delete pCanopyShadowTexture;
}

bool TESRegionDataLandscape::LoadRegionDataLandscape(TESFile *apFile) {
    if (!apFile)
        return false;
    if (apFile->GetTESChunk() == ICON_ID)
        TESTexture::LoadTextureChunk(pCanopyShadowTexture, apFile);
    return true;
}

REGION_DATA_ID TESRegionDataLandscape::GetID() const {
    return REGION_DATA_LANDSCAPE_ID;
}

void TESRegionDataLandscape::GetCanopyShadowTexture(BSStringT<char, -1, DynamicMemoryManagementPol> &aDest) const {
    if (!pCanopyShadowTexture)
        aDest.Set("", 0);
    else
        aDest.Set(pCanopyShadowTexture->GetTextureNameFS().QString(), 0);
}

TESRegionData *TESRegionDataLandscape::Copy() const {
    return new TESRegionDataLandscape(*this);
}

TESRegionData *TESRegionDataLandscape::Blend(const TESRegionData *apRegionData) const {
    TESRegionData *pCopy = Copy();
    pCopy->BlendInto(apRegionData, 2);
    return pCopy;
}

bool TESRegionDataLandscape::Validate() const {
    return pCanopyShadowTexture && pCanopyShadowTexture->GetTextureNameFS().QLength() != 0;
}
