#pragma once
#include "bscore/bstarray.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/bsshadermanager.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSEffectShaderProperty;
class BSEffectShaderPropertyColorController;
class BSEffectShaderPropertyFloatController;
class BSGeometry;
class BSGrassShaderProperty;
class BSLightingShaderProperty;
class BSLightingShaderPropertyColorController;
class BSLightingShaderPropertyFloatController;
class BSLightingShaderPropertyUShortController;
class BSNiAlphaPropertyTestRefController;
class BSShaderData;
class BSShaderProperty;
class BSShaderTextureSet;
class BSSkyShaderProperty;
class BSTArrayHeapAllocator;
class BSWaterShaderProperty;
class NiAVObject;
namespace BSStreamer { class ScrapStreamer; }
namespace Json { class Value; }

class BSShaderData : public BSIntrusiveRefCounted {
public:
    enum LightingShaderEnum {
        LS_STANDARD,
        LS_WATER,
        LS_EFFECT,
        LS_SKY,
        LS_TALLGRASS,
        LS_COUNT,
    };
    enum PropertyFlagEnum {
        PROP_SHADER = 1,
        PROP_MATERIAL,
        PROP_ALPHA = 4,
        PROP_ALL = -1,
        PROP_COUNT = 4,
    };
private:
    BSShaderData(const BSShaderData &);
public:
    BSShaderData();
    void Convert(NiAVObject * apTarget, unsigned int auiProperties);
    void AddShaderProperty(NiAVObject * apTarget, bool abLoadTextures);
    void AddAlphaProperty(NiAVObject * apTarget);
    BSShaderProperty * GetShaderProperty();
    void SetupShaderFlags(BSShaderProperty * apShaderProp, NiAVObject * apObject, bool abCheckVertexColors, bool abSwap);
    void SetupWaterShaderFlags(BSWaterShaderProperty * apShaderProp);
    void SetupDataEffectMaterial(BSEffectShaderProperty * apShaderProp);
    void SetupTexturesLightingShader(BSLightingShaderProperty * apShaderProp);
    void SetupDataLightingShader(BSLightingShaderProperty * apLightingShaderProp);
    void SetupEffectShaderProperty(BSEffectShaderProperty * pShaderProp);
    void SetupTexturesTallGrassShader(BSGrassShaderProperty * pTGShaderProp);
    void SetupTexturesSkyShader(BSSkyShaderProperty * pSkyShaderProp);
    void SetupDataSkyShader(BSSkyShaderProperty * pSkyShaderProp);
    void LoadBinary(const BSStreamer::ScrapStreamer & arStreamer, BSShaderManager::ShaderEnum aeShaderType);
    void SaveBinary(BSStreamer::ScrapStreamer & arStreamer, BSShaderManager::ShaderEnum aeShaderType) const;
    bool LoadFromJSONStream(const char * apJSONStream, BSShaderManager::ShaderEnum aeShaderType);
    bool LoadFromJSON(Json::Value & root, BSShaderManager::ShaderEnum aeShaderType);
    void SetupAlphaProperty(NiAlphaProperty * apProperty) const;
    static void ApplyMaterials(NiAVObject * apRoot);
    static void LoadAndApplyMaterialData(BSGeometry * apTarget);
    void ApplyMaterialData(BSGeometry * apTarget, bool abSwap);
    void ApplyWetnessMaterialData(BSLightingShaderProperty * apLightingShaderProp);
    void CopyTemplateData(const BSShaderData & arRhs);
private:
    BSShaderData & operator=(const BSShaderData &);
public:
    BSShaderData::LightingShaderEnum eLightingShader;  // 0x4
    bool bSpecularEnabled;  // 0x8
    NiColor SpecularColor;  // 0xc
    float fSpecularMult;  // 0x18
    NiColor EmittanceColor;  // 0x1c
    float fEmittanceColorScale;  // 0x28
    float fLightingInfluence;  // 0x2c
    unsigned char ucEnvmapMinLOD;  // 0x30
    float fSmoothness;  // 0x34
    float fFresnelPower_ShaderDataEntry;  // 0x38
    float fWetnessControl_SpecScale_ShaderDataEntry;  // 0x3c
    float fWetnessControl_SpecPowerScale_ShaderDataEntry;  // 0x40
    float fWetnessControl_SpecMin_ShaderDataEntry;  // 0x44
    float fWetnessControl_EnvMapScale_ShaderDataEntry;  // 0x48
    float fWetnessControl_FresnelPower_ShaderDataEntry;  // 0x4c
    float fWetnessControl_Metalness_ShaderDataEntry;  // 0x50
    bool bWetnessControl_ScreenSpaceReflections;  // 0x54
    BSFixedString rootMaterialPath;  // 0x58
    float fAlpha;  // 0x60
    float fEmittanceMult;  // 0x64
    float fLookupScale;  // 0x68
    bool bEmitEnabled;  // 0x6c
    BSFixedString materialPath;  // 0x70
    bool bAlphaBlend;  // 0x78
    NiAlphaProperty::AlphaFunction eAlphaSrcBlendMode;  // 0x7c
    NiAlphaProperty::AlphaFunction eAlphaDestBlendMode;  // 0x80
    bool bAlphaTest;  // 0x84
    NiAlphaProperty::TestFunction eAlphaTestFunction;  // 0x88
    unsigned char ucAlphaTestRef;  // 0x8c
    bool bEnableEditorAlphaRef;  // 0x8d
    bool bVertexColors;  // 0x8e
    bool bVertexAlpha;  // 0x8f
    bool bModelSpaceNormals;  // 0x90
    bool bDecal;  // 0x91
    bool bExternalEmittance;  // 0x92
    bool bHideSecret;  // 0x93
    bool bNoFade;  // 0x94
    bool bDismemberment;  // 0x95
    bool bFacegen;  // 0x96
    bool SkinTint;  // 0x97
    bool bHair;  // 0x98
    bool bTwoSided;  // 0x99
    bool bTree;  // 0x9a
    bool bBloodEnabled;  // 0x9b
    bool bUniqueAlphaProperty;  // 0x9c
    bool bEffectLightingEnabled;  // 0x9d
    bool bCastShadows;  // 0x9e
    bool bReceiveShadows;  // 0x9f
    bool bDissolveFade;  // 0xa0
    bool bGlowmap;  // 0xa1
    bool bAssumeShadowmask;  // 0xa2
    bool bScreenSpaceReflections;  // 0xa3
    bool bNonOccluder;  // 0xa4
    bool bSkewSpecularAlpha;  // 0xa5
    bool Tessellate;  // 0xa6
    bool bBackLighting;  // 0xa7
    bool bSubSurfaceLighting;  // 0xa8
    bool bRimLighting;  // 0xa9
    float fSubSurfaceRolloff;  // 0xac
    float fRimPower;  // 0xb0
    float fBackLightPower;  // 0xb4
    bool bAnisoLighting;  // 0xb8
    bool bZBufferWrite;  // 0xb9
    bool bZBufferTest;  // 0xba
    bool bRefraction;  // 0xbb
    float fRefractionPower;  // 0xbc
    bool bRefractionFalloff;  // 0xc0
    BSTArray<BSLightingShaderPropertyFloatController *, BSTArrayHeapAllocator> pLightingFloatControllerA;  // 0xc8
    BSTArray<BSLightingShaderPropertyUShortController *, BSTArrayHeapAllocator> pLightingUShortControllerA;  // 0xe0
    BSTArray<BSLightingShaderPropertyColorController *, BSTArrayHeapAllocator> pLightingColorControllerA;  // 0xf8
    BSTArray<BSEffectShaderPropertyFloatController *, BSTArrayHeapAllocator> pEffectFloatControllerA;  // 0x110
    BSTArray<BSEffectShaderPropertyColorController *, BSTArrayHeapAllocator> pEffectColorControllerA;  // 0x128
    BSNiAlphaPropertyTestRefController * pAlphaRefTestController;  // 0x140
    bool bParallax;  // 0x148
    bool bParallaxOcclusion;  // 0x149
    bool bMultiLayerParallax;  // 0x14a
    float fParallaxOcclusionHeightScale;  // 0x14c
    float fParallaxOcclusionMaxPasses;  // 0x150
    float fParallaxLayerThickness;  // 0x154
    float fParallaxRefractionScale;  // 0x158
    float fParallaxInnerLayerUScale;  // 0x15c
    float fParallaxInnerLayerVScale;  // 0x160
    float fDisplacementTextureBias;  // 0x164
    float fDisplacementTextureScale;  // 0x168
    float fTessellationPNScale;  // 0x16c
    float fTessellationFadeDistance;  // 0x170
    float fTessellationBaseFactor;  // 0x174
    bool bTessellationNeedsDominantUVs;  // 0x178
    bool bTessellationNeedsCrackFreeNormals;  // 0x179
    bool bEnvironmentMapping;  // 0x17a
    bool bEnvironmentMappingEye;  // 0x17b
    bool bEnvironmentMappingWindow;  // 0x17c
    float fEnvironmentMappingMaskScale;  // 0x180
    int iSkyTYpe;  // 0x184
    bool bReflectionsEnabled;  // 0x188
    bool bSilhouetteReflectionsEnabled;  // 0x189
    bool bRefractionsEnabled;  // 0x18a
    bool bDepthEnabled;  // 0x18b
    bool bVertexUVEnabled;  // 0x18c
    bool bVertexAlphaDepthEnabled;  // 0x18d
    bool bFoggingEnabled;  // 0x18e
    bool bFalloffEnabled;  // 0x18f
    bool bRGBFalloffEnabled;  // 0x190
    NiColorA FalloffData;  // 0x194
    bool bSoftEnabled;  // 0x1a4
    float fSoftDepth;  // 0x1a8
    NiPoint2 UVoffset;  // 0x1ac
    NiPoint2 UVScale;  // 0x1b4
    bool bGrayscaleToPaletteColor;  // 0x1bc
    bool bGrayscaleToPaletteAlpha;  // 0x1bd
    NiColor HairTintColor;  // 0x1c0
    NiPointer<BSShaderTextureSet> spTextureSet;  // 0x1d0
    BSGraphics::TextureAddressMode eClampMode;  // 0x1d8
};
