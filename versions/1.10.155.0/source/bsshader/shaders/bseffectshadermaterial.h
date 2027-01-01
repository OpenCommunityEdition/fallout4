#pragma once
#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/bsshadermaterial.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSEffectShaderMaterial;
class NiTexture;

class BSEffectShaderMaterial : public BSShaderMaterial {
public:
    BSEffectShaderMaterial();
    virtual ~BSEffectShaderMaterial();
    virtual BSShaderMaterial * Create() const;
    virtual void CopyMembers(const BSShaderMaterial * apSource);
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;
    virtual BSShaderMaterial * GetDefault() const;
    virtual unsigned int GetType() const;
    void LoadTextures(bool abCheckHD);
    BSGraphics::TextureAddressMode QClampMode() const { return static_cast<BSGraphics::TextureAddressMode>(ucTextureClampMode); }
    float GetLightingInfluence() const { return static_cast<float>(ucLightingInfluence) * 0.003921569f; }
    static void CreateDefault();
    static void DestroyDefault();
private:
    virtual bool DoIsCopy(const BSShaderMaterial * apMaterial) const;
#ifdef BETAVERSION
public:
    virtual void Print() const;
    virtual unsigned __int64 Compare(const BSShaderMaterial &) const;
    virtual bool DiffToString(const BSShaderMaterial &, unsigned __int64, char *, unsigned int) const;
private:
#endif
public:
    static BSEffectShaderMaterial * pEffectDefault;
    NiColorA kFalloffData;  // 0x38
    NiColorA kBaseColor;  // 0x48
    NiPointer<NiTexture> spBaseTexture;  // 0x58
    NiPointer<NiTexture> spGrayscaleTexture;  // 0x60
    NiPointer<NiTexture> spEnvMap;  // 0x68
    NiPointer<NiTexture> spEnvMapMask;  // 0x70
    NiPointer<NiTexture> spNormalMap;  // 0x78
    float fSoftFalloffDepth;  // 0x80
    float fBaseColorScale;  // 0x84
    BSFixedString strTextureFilename;  // 0x88
    BSFixedString strGrayscaleTextureFilename;  // 0x90
    BSFixedString strEnvmapFilename;  // 0x98
    BSFixedString strEnvmapMaskFilename;  // 0xa0
    BSFixedString strNormalFilename;  // 0xa8
    float fEnvmapScale;  // 0xb0
    unsigned char ucTextureClampMode;  // 0xb4
    unsigned char ucLightingInfluence;  // 0xb5
    unsigned char ucEnvmapMinLOD;  // 0xb6
#ifdef BETAVERSION
public:
    void ConcatPrintData(char *apBuffer, unsigned int auiSize) const;
#endif
};
