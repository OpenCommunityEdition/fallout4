#pragma once
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiTexture;
struct ImageSpaceBaseData;
struct ImageSpaceModData;
namespace BSGraphics { class Texture; }

struct OldImageSpaceBaseData {
    float fHDRDataA[7];  // 0x0
    float fCinematicDataA[3];  // 0x1c
    float fTintDataA[4];  // 0x28
};

struct ImageSpaceBaseData {
    ImageSpaceBaseData();
    static void WeightedAdd(ImageSpaceBaseData & aOp1AndDest, const ImageSpaceBaseData & aOp2, float afOp2Weigtht);
    static void Blend(ImageSpaceBaseData & aDest, const ImageSpaceBaseData & aOp1, const ImageSpaceBaseData & aOp2, float afWeigtht);
    float fHDRDataA[9];  // 0x0
    float fCinematicDataA[3];  // 0x24
    float fTintDataA[4];  // 0x30
    float fDOFDataA[6];  // 0x40
};

struct ImageSpaceModData {
    void Endian();
    float fDataA[20];  // 0x0
};

struct ImageSpaceLUTData {
    ImageSpaceLUTData();
    static const unsigned int MAX_TEXTURES;
    BSFixedString pFilenameA[4];  // 0x0
    float fWeightA[4];  // 0x20
    NiPointer<NiTexture> spTextureA[4];  // 0x30
    BSGraphics::Texture * pTextureA[4];  // 0x50
};

class ImageSpaceData {
public:
    void ClearModData();
    void SetBaseData(const ImageSpaceBaseData * apBaseData);
    void NormalizeColors();
    void ApplyBaseModifier(const ImageSpaceBaseData & aMult, const ImageSpaceBaseData & aAdd, float afStrength);
    void ApplyModifierData(const ImageSpaceModData & aData);
    void ApplyModifierDataLimited(const ImageSpaceModData & aData);
    ImageSpaceBaseData kBaseData;  // 0x0
    ImageSpaceModData kModData;  // 0x58
    float fHighestTintAmount;  // 0xa8
    float fHighestFadeAmount;  // 0xac
};
