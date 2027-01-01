#include "bscore/bscoremath.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsshader/imagespacedata.h"

#undef BS_FILE
#define BS_FILE "ImageSpaceData.cpp"

void ImageSpaceBaseData::WeightedAdd(ImageSpaceBaseData &aOp1AndDest, const ImageSpaceBaseData &aOp2, float afOp2Weigtht) {
    aOp1AndDest.fHDRDataA[0] = afOp2Weigtht * aOp2.fHDRDataA[0] + aOp1AndDest.fHDRDataA[0];
    aOp1AndDest.fHDRDataA[1] = afOp2Weigtht * aOp2.fHDRDataA[1] + aOp1AndDest.fHDRDataA[1];
    aOp1AndDest.fHDRDataA[2] = afOp2Weigtht * aOp2.fHDRDataA[2] + aOp1AndDest.fHDRDataA[2];
    aOp1AndDest.fHDRDataA[3] = afOp2Weigtht * aOp2.fHDRDataA[3] + aOp1AndDest.fHDRDataA[3];
    aOp1AndDest.fHDRDataA[4] = afOp2Weigtht * aOp2.fHDRDataA[4] + aOp1AndDest.fHDRDataA[4];
    aOp1AndDest.fHDRDataA[5] = afOp2Weigtht * aOp2.fHDRDataA[5] + aOp1AndDest.fHDRDataA[5];
    aOp1AndDest.fHDRDataA[6] = afOp2Weigtht * aOp2.fHDRDataA[6] + aOp1AndDest.fHDRDataA[6];
    aOp1AndDest.fHDRDataA[7] = afOp2Weigtht * aOp2.fHDRDataA[7] + aOp1AndDest.fHDRDataA[7];
    aOp1AndDest.fHDRDataA[8] = afOp2Weigtht * aOp2.fHDRDataA[8] + aOp1AndDest.fHDRDataA[8];
    aOp1AndDest.fCinematicDataA[0] = afOp2Weigtht * aOp2.fCinematicDataA[0] + aOp1AndDest.fCinematicDataA[0];
    aOp1AndDest.fCinematicDataA[1] = afOp2Weigtht * aOp2.fCinematicDataA[1] + aOp1AndDest.fCinematicDataA[1];
    aOp1AndDest.fCinematicDataA[2] = afOp2Weigtht * aOp2.fCinematicDataA[2] + aOp1AndDest.fCinematicDataA[2];
    aOp1AndDest.fTintDataA[0] = afOp2Weigtht * aOp2.fTintDataA[0] + aOp1AndDest.fTintDataA[0];
    aOp1AndDest.fTintDataA[1] = afOp2Weigtht * aOp2.fTintDataA[1] + aOp1AndDest.fTintDataA[1];
    aOp1AndDest.fTintDataA[2] = afOp2Weigtht * aOp2.fTintDataA[2] + aOp1AndDest.fTintDataA[2];
    aOp1AndDest.fTintDataA[3] = afOp2Weigtht * aOp2.fTintDataA[3] + aOp1AndDest.fTintDataA[3];
    aOp1AndDest.fDOFDataA[0] = afOp2Weigtht * aOp2.fDOFDataA[0] + aOp1AndDest.fDOFDataA[0];
    aOp1AndDest.fDOFDataA[1] = afOp2Weigtht * aOp2.fDOFDataA[1] + aOp1AndDest.fDOFDataA[1];
    aOp1AndDest.fDOFDataA[2] = afOp2Weigtht * aOp2.fDOFDataA[2] + aOp1AndDest.fDOFDataA[2];
    aOp1AndDest.fDOFDataA[4] = afOp2Weigtht * aOp2.fDOFDataA[4] + aOp1AndDest.fDOFDataA[4];
    aOp1AndDest.fDOFDataA[5] = afOp2Weigtht * aOp2.fDOFDataA[5] + aOp1AndDest.fDOFDataA[5];
    unsigned int uiDst = static_cast<__int64>(aOp1AndDest.fDOFDataA[3]);
    unsigned int uiSrc = static_cast<__int64>(aOp2.fDOFDataA[3]);
    aOp1AndDest.fDOFDataA[3] = static_cast<unsigned int>((uiSrc >> 3) * afOp2Weigtht + (uiDst >> 3)) << 3 | (uiSrc | uiDst) & 0xFFFFFF87;
}

void ImageSpaceBaseData::Blend(ImageSpaceBaseData &aDest, const ImageSpaceBaseData &aOp1, const ImageSpaceBaseData &aOp2, float afWeigtht) {
    float finvweight = 1.0f - afWeigtht;
    aDest.fHDRDataA[0] = finvweight * aOp1.fHDRDataA[0] + afWeigtht * aOp2.fHDRDataA[0];
    aDest.fHDRDataA[1] = finvweight * aOp1.fHDRDataA[1] + afWeigtht * aOp2.fHDRDataA[1];
    aDest.fHDRDataA[2] = finvweight * aOp1.fHDRDataA[2] + afWeigtht * aOp2.fHDRDataA[2];
    aDest.fHDRDataA[3] = finvweight * aOp1.fHDRDataA[3] + afWeigtht * aOp2.fHDRDataA[3];
    aDest.fHDRDataA[4] = finvweight * aOp1.fHDRDataA[4] + afWeigtht * aOp2.fHDRDataA[4];
    aDest.fHDRDataA[5] = finvweight * aOp1.fHDRDataA[5] + afWeigtht * aOp2.fHDRDataA[5];
    aDest.fHDRDataA[6] = finvweight * aOp1.fHDRDataA[6] + afWeigtht * aOp2.fHDRDataA[6];
    aDest.fHDRDataA[7] = finvweight * aOp1.fHDRDataA[7] + afWeigtht * aOp2.fHDRDataA[7];
    aDest.fHDRDataA[8] = finvweight * aOp1.fHDRDataA[8] + afWeigtht * aOp2.fHDRDataA[8];
    aDest.fCinematicDataA[0] = finvweight * aOp1.fCinematicDataA[0] + afWeigtht * aOp2.fCinematicDataA[0];
    aDest.fCinematicDataA[1] = finvweight * aOp1.fCinematicDataA[1] + afWeigtht * aOp2.fCinematicDataA[1];
    aDest.fCinematicDataA[2] = finvweight * aOp1.fCinematicDataA[2] + afWeigtht * aOp2.fCinematicDataA[2];
    aDest.fTintDataA[0] = finvweight * aOp1.fTintDataA[0] + afWeigtht * aOp2.fTintDataA[0];
    aDest.fTintDataA[1] = finvweight * aOp1.fTintDataA[1] + afWeigtht * aOp2.fTintDataA[1];
    aDest.fTintDataA[2] = finvweight * aOp1.fTintDataA[2] + afWeigtht * aOp2.fTintDataA[2];
    aDest.fTintDataA[3] = finvweight * aOp1.fTintDataA[3] + afWeigtht * aOp2.fTintDataA[3];
    for (unsigned int i = 0; i < 6; ++i)
        aDest.fDOFDataA[i] = finvweight * aOp1.fDOFDataA[i] + afWeigtht * aOp2.fDOFDataA[i];
}

void ImageSpaceData::SetBaseData(const ImageSpaceBaseData *apBaseData) {
    kBaseData = *apBaseData;
    fHighestTintAmount = kBaseData.fTintDataA[0];
    kBaseData.fTintDataA[1] *= fHighestTintAmount;
    kBaseData.fTintDataA[2] *= fHighestTintAmount;
    kBaseData.fTintDataA[3] *= fHighestTintAmount;
}

void ImageSpaceData::ClearModData() {
    fHighestFadeAmount = 0.0f;
    kModData.fDataA[0] = 0.0f;
    kModData.fDataA[1] = 0.0f;
    kModData.fDataA[2] = 0.0f;
    kModData.fDataA[3] = 0.0f;
    kModData.fDataA[4] = 0.0f;
    kModData.fDataA[5] = 0.0f;
    kModData.fDataA[6] = 0.0f;
    kModData.fDataA[13] = 0.0f;
    kModData.fDataA[19] = 0.0f;
    kModData.fDataA[16] = 0.0f;
    kModData.fDataA[17] = 0.0f;
}

void ImageSpaceData::NormalizeColors() {
    if (kBaseData.fTintDataA[0] > 0.0f) {
        kBaseData.fTintDataA[1] *= 1.0f / kBaseData.fTintDataA[0];
        kBaseData.fTintDataA[2] *= 1.0f / kBaseData.fTintDataA[0];
        kBaseData.fTintDataA[3] *= 1.0f / kBaseData.fTintDataA[0];
        kBaseData.fTintDataA[0] = fHighestTintAmount;
    }
    if (kModData.fDataA[0] > 0.0f) {
        kModData.fDataA[1] *= 1.0f / kModData.fDataA[0];
        kModData.fDataA[2] *= 1.0f / kModData.fDataA[0];
        kModData.fDataA[3] *= 1.0f / kModData.fDataA[0];
        kModData.fDataA[0] = fHighestFadeAmount;
    }
    if (kModData.fDataA[13] == 0.0f) {
        kModData.fDataA[13] = kBaseData.fDOFDataA[0];
        kModData.fDataA[14] = kBaseData.fDOFDataA[1];
        kModData.fDataA[15] = kBaseData.fDOFDataA[2];
        kModData.fDataA[18] = kBaseData.fDOFDataA[3];
        kModData.fDataA[16] = BSMAX(kBaseData.fDOFDataA[4], kModData.fDataA[16]);
        kModData.fDataA[17] = BSMAX(kBaseData.fDOFDataA[5], kModData.fDataA[17]);
    } else {
        kModData.fDataA[16] = BSMAX(kBaseData.fDOFDataA[4], kModData.fDataA[16]);
        kModData.fDataA[17] = BSMAX(kBaseData.fDOFDataA[5], kModData.fDataA[17]);
    }
}

void ImageSpaceData::ApplyBaseModifier(const ImageSpaceBaseData &aMult, const ImageSpaceBaseData &aAdd, float afStrength) {
    AutoMemContext tempMemContext(MC_RENDER_IMAGESPACE, true, BS_FILE, 256);
    for (int i = 0; i < 9; ++i)
        kBaseData.fHDRDataA[i] -= (kBaseData.fHDRDataA[i] - (kBaseData.fHDRDataA[i] * aMult.fHDRDataA[i] + aAdd.fHDRDataA[i])) * afStrength;
    for (int j = 0; j < 3; ++j)
        kBaseData.fCinematicDataA[j] -= (kBaseData.fCinematicDataA[j] - (kBaseData.fCinematicDataA[j] * aMult.fCinematicDataA[j] + aAdd.fCinematicDataA[j])) * afStrength;
    if (aMult.fTintDataA[0] > fHighestTintAmount)
        fHighestTintAmount = aMult.fTintDataA[0];
    float falpha = aMult.fTintDataA[0];
    kBaseData.fTintDataA[0] += falpha;
    for (int k = 0; k < 3; ++k)
        kBaseData.fTintDataA[k + 1] += falpha * aMult.fTintDataA[k + 1];
}

void ImageSpaceData::ApplyModifierDataLimited(const ImageSpaceModData &aData) {
    if (0.0f < aData.fDataA[17]) {
        float a = kModData.fDataA[16];
        float b = aData.fDataA[16];
        if (b <= a)
            b = a;
        float c = kModData.fDataA[17];
        kModData.fDataA[16] = b;
        float d = aData.fDataA[17];
        if (d <= c)
            d = c;
        kModData.fDataA[17] = d;
    }
}
