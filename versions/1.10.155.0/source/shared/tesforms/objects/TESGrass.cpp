#include "bsmain/xinisetting.h"
#include "shared/tesforms/objects/tesgrass.h"

SettingT<INISettingCollection> TESGrass::fWaveOffsetRange("fWaveOffsetRange:Grass", 1.75f);

TESGrass::~TESGrass() {}

bool TESGrass::SetDensity(unsigned char acDensity) {
    if (acDensity <= 100) {
        Data.cDensity = acDensity;
        return true;
    }
    return false;
}

bool TESGrass::SetMinSlopeDegrees(unsigned char acMinSlopeDegrees) {
    if (acMinSlopeDegrees <= 90 && acMinSlopeDegrees <= Data.cMaxSlopeDegrees) {
        Data.cMinSlopeDegrees = acMinSlopeDegrees;
        return true;
    }
    return false;
}

bool TESGrass::SetMaxSlopeDegrees(unsigned char acMaxSlopeDegrees) {
    if (acMaxSlopeDegrees <= 90 && acMaxSlopeDegrees >= Data.cMinSlopeDegrees) {
        Data.cMaxSlopeDegrees = acMaxSlopeDegrees;
        return true;
    }
    return false;
}

bool TESGrass::SetPositionRange(float afRange) {
    if (afRange >= 0.0f && afRange <= 512.0f) {
        Data.fPositionRange = afRange;
        return true;
    }
    return false;
}

bool TESGrass::SetHeightRange(float afRange) {
    if (afRange >= 0.0f && afRange <= 1.0f) {
        Data.fHeightRange = afRange;
        return true;
    }
    return false;
}

bool TESGrass::SetColorRange(float afRange) {
    if (afRange >= 0.0f && afRange <= 1.0f) {
        Data.fColorRange = afRange;
        return true;
    }
    return false;
}

bool TESGrass::SetWavePeriod(float afPeriod) {
    if (afPeriod > 0.0f) {
        Data.fWavePeriod = afPeriod;
        return true;
    }
    return false;
}

void TESGrass::InitializeData() {
    Data.cDensity = 30;
    Data.cMinSlopeDegrees = 0;
    Data.cMaxSlopeDegrees = 90;
    Data.fPositionRange = 32.0f;
    Data.fHeightRange = 0.2f;
    Data.fColorRange = 0.5f;
    Data.sDistanceFromWaterLevel = 0;
    Data.eUnderwater = GWS_ABOVE_ONLY_ATLEAST;
    Data.cFlags = 0;
    Data.fWavePeriod = 10.0f;
}

void TESGrass::GetTextForWaterState(TESGrass::GRASS_WATER_STATE aState, BSString &aOutString) {
    switch (aState) {
    case GWS_ABOVE_ONLY_ATLEAST:
        aOutString = "Above - At Least";
        break;
    case GWS_ABOVE_ONLY_ATMOST:
        aOutString = "Above - At Most";
        break;
    case GWS_BELOW_ONLY_ATLEAST:
        aOutString = "Below - At Least";
        break;
    case GWS_BELOW_ONLY_ATMOST:
        aOutString = "Below - At Most";
        break;
    case GWS_BOTH_ATLEAST:
        aOutString = "Either - At Least";
        break;
    case GWS_BOTH_ATMOST:
        aOutString = "Either - At Most";
        break;
    case GWS_BOTH_ATMOST_ABOVE:
        aOutString = "Either - At Most Above";
        break;
    case GWS_BOTH_ATMOST_BELOW:
        aOutString = "Either - At Most Below";
        break;
    default:
        aOutString = "";
        break;
    }
}
