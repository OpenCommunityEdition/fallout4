#pragma once
#include "bsshader/bsshadermaterial.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSWaterShaderMaterial;
class NiTexture;

class BSWaterShaderMaterial : public BSShaderMaterial {
public:
    BSWaterShaderMaterial();
    virtual ~BSWaterShaderMaterial();
    virtual void CopyMembers(const BSShaderMaterial * apSource);
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;
    virtual BSShaderMaterial * Create() const;
    virtual BSShaderMaterial * GetDefault() const;
    virtual unsigned int GetType() const;
    static void CreateDefault();
    static void DestroyDefault();
    NiTexture * QStaticReflectionTexture() const { return spStaticReflectionMap; }
    NiTexture * QNormalTexture01() const { return spNormalMap01; }
    NiTexture * QNormalTexture02() const;
    NiTexture * QNormalTexture03() const;
private:
    virtual bool DoIsCopy(const BSShaderMaterial * apMaterial) const;
#ifdef BETAVERSION
public:
    virtual void Print() const;
private:
#endif
public:
    static BSWaterShaderMaterial * pWaterDefault;
    NiPointer<NiTexture> spStaticReflectionMap;  // 0x38
    NiPointer<NiTexture> spNormalMap01;  // 0x40
    NiPointer<NiTexture> spNormalMap02;  // 0x48
    NiPointer<NiTexture> spNormalMap03;  // 0x50
    NiColorA kShallowColor;  // 0x58
    NiColorA kDeepColor;  // 0x68
    NiColorA kReflectionColor;  // 0x78
    NiColorA kUnderwaterFogColor;  // 0x88
    NiColorA kLightSiltColor;  // 0x98
    NiColorA kDarkSiltColor;  // 0xa8
    NiColorA kVarAmounts;  // 0xb8
    NiColorA kWaterParams;  // 0xc8
    NiColorA kWaterParams2;  // 0xd8
    NiColorA kWaterParams3;  // 0xe8
    NiColorA kWaterParams4;  // 0xf8
    NiColorA kNormalsScroll1;  // 0x108
    NiColorA kNormalsScroll2;  // 0x118
    NiColorA kNormalsScale;  // 0x128
    NiColorA kNormalsAmplitude;  // 0x138
    NiPlane kReflectPlane;  // 0x148
    int uwTexOffsetX;  // 0x158
    int uwTexOffsetY;  // 0x15c
    bool bUpdateConstants;  // 0x160
    bool bUseDefaultReflectionTexture;  // 0x161
    bool bUseSSR;  // 0x162
#ifdef BETAVERSION
public:
    void ConcatPrintData(char *apBuffer, unsigned int auiSize) const;
#endif
};
