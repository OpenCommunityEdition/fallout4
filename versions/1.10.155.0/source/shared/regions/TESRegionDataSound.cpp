#include "shared/regions/tesregiondata.h"
#include "shared/regions/tesregiondatasound.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/gameplay/bgsmusictype.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"

TESRegionSound::TESRegionSound() : pSound(0), uiFlags(15), fChance(0.0f) {}

TESRegionSound::TESRegionSound(BGSSoundDescriptorForm *apIn) : pSound(apIn), uiFlags(15), fChance(0.0f) {}

unsigned int TESRegionSound::QWeatherFlags() const {
    return uiFlags & 0xF;
}

TESRegionDataSound::TESRegionDataSound() : pMusicType(0) {}

TESRegionDataSound::TESRegionDataSound(const TESRegionDataSound &arData) : TESRegionData(arData) {
    if (arData.pMusicType != pMusicType)
        pMusicType = arData.pMusicType;
}

REGION_DATA_ID TESRegionDataSound::GetID() const {
    return REGION_DATA_SOUND_ID;
}

bool TESRegionDataSound::SetMusicType(BGSMusicType *apType) {
    if (apType != pMusicType) {
        pMusicType = apType;
        return true;
    }
    return false;
}

TESRegionData *TESRegionDataSound::Blend(const TESRegionData *apRegionData) const {
    TESRegionData *pCopy = Copy();
    pCopy->BlendInto(apRegionData, 2);
    return pCopy;
}

bool TESRegionDataSound::Validate() const {
    return true;
}
