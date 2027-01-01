#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <type_traits>
#include <math.h>
#include "BSFixedString.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1427bd620
// BSShaderData::BSShaderData   bsshaderdata.cpp:265
namespace f4m_1427bd630 {
extern "C" void BSTArrayBase_ctor(void* self) throw();
extern "C" void BSTArrayHeapAllocator_ctor(void* self) throw();

class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(const char* text) throw();
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

    void* handle;
};

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;
};

struct NiColor {
    NiColor() {}
    NiColor(float rr, float gg, float bb) : r(rr), g(gg), b(bb) {}

    float r;
    float g;
    float b;
};

struct NiColorA {
    NiColorA() {}
    NiColorA(float rr, float gg, float bb, float aa) : r(rr), g(gg), b(bb), a(aa) {}

    float r;
    float g;
    float b;
    float a;
};

struct NiPoint2 {
    NiPoint2() {}
    NiPoint2(float xx, float yy) : x(xx), y(yy) {}

    float x;
    float y;
};

extern "C" NiColor NiColor_BLACK;
extern "C" NiColorA NiColorA_BLACK;
extern "C" NiColor NiColor_GREY;

struct NiAlphaProperty {
    enum AlphaFunction : int {};
    enum TestFunction : int {};
};

struct BSGraphics {
    enum TextureAddressMode : int {};
};

class BSShaderTextureSet;
class BSLightingShaderPropertyFloatController;
class BSLightingShaderPropertyUShortController;
class BSLightingShaderPropertyColorController;
class BSEffectShaderPropertyFloatController;
class BSEffectShaderPropertyColorController;
class BSNiAlphaPropertyTestRefController;

template <class T, class Allocator>
struct BSTArray {
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

inline const BSFixedString& BSShaderDataEmptyPath() {
    static BSFixedString empty("");
    return empty;
}

class BSShaderData : public BSIntrusiveRefCounted {
public:
    enum LightingShaderEnum : int {};

    BSShaderData();

    LightingShaderEnum eLightingShader;
    bool bSpecularEnabled;
    NiColor SpecularColor;
    float fSpecularMult;
    NiColor EmittanceColor;
    float fEmittanceColorScale;
    float fLightingInfluence;
    unsigned char ucEnvmapMinLOD;
    float fSmoothness;
    float fFresnelPower_ShaderDataEntry;
    float fWetnessControl_SpecScale_ShaderDataEntry;
    float fWetnessControl_SpecPowerScale_ShaderDataEntry;
    float fWetnessControl_SpecMin_ShaderDataEntry;
    float fWetnessControl_EnvMapScale_ShaderDataEntry;
    float fWetnessControl_FresnelPower_ShaderDataEntry;
    float fWetnessControl_Metalness_ShaderDataEntry;
    bool bWetnessControl_ScreenSpaceReflections;
    BSFixedString rootMaterialPath;
    float fAlpha;
    float fEmittanceMult;
    float fLookupScale;
    bool bEmitEnabled;
    BSFixedString materialPath;
    bool bAlphaBlend;
    NiAlphaProperty::AlphaFunction eAlphaSrcBlendMode;
    NiAlphaProperty::AlphaFunction eAlphaDestBlendMode;
    bool bAlphaTest;
    NiAlphaProperty::TestFunction eAlphaTestFunction;
    unsigned char ucAlphaTestRef;
    bool bEnableEditorAlphaRef;
    bool bVertexColors;
    bool bVertexAlpha;
    bool bModelSpaceNormals;
    bool bDecal;
    bool bExternalEmittance;
    bool bHideSecret;
    bool bNoFade;
    bool bDismemberment;
    bool bFacegen;
    bool SkinTint;
    bool bHair;
    bool bTwoSided;
    bool bTree;
    bool bBloodEnabled;
    bool bUniqueAlphaProperty;
    bool bEffectLightingEnabled;
    bool bCastShadows;
    bool bReceiveShadows;
    bool bDissolveFade;
    bool bGlowmap;
    bool bAssumeShadowmask;
    bool bScreenSpaceReflections;
    bool bNonOccluder;
    bool bSkewSpecularAlpha;
    bool Tessellate;
    bool bBackLighting;
    bool bSubSurfaceLighting;
    bool bRimLighting;
    float fSubSurfaceRolloff;
    float fRimPower;
    float fBackLightPower;
    bool bAnisoLighting;
    bool bZBufferWrite;
    bool bZBufferTest;
    bool bRefraction;
    float fRefractionPower;
    bool bRefractionFalloff;
    BSTArray<BSLightingShaderPropertyFloatController*, BSTArrayHeapAllocator> pLightingFloatControllerA;
    BSTArray<BSLightingShaderPropertyUShortController*, BSTArrayHeapAllocator> pLightingUShortControllerA;
    BSTArray<BSLightingShaderPropertyColorController*, BSTArrayHeapAllocator> pLightingColorControllerA;
    BSTArray<BSEffectShaderPropertyFloatController*, BSTArrayHeapAllocator> pEffectFloatControllerA;
    BSTArray<BSEffectShaderPropertyColorController*, BSTArrayHeapAllocator> pEffectColorControllerA;
    BSNiAlphaPropertyTestRefController* pAlphaRefTestController;
    bool bParallax;
    bool bParallaxOcclusion;
    bool bMultiLayerParallax;
    float fParallaxOcclusionHeightScale;
    float fParallaxOcclusionMaxPasses;
    float fParallaxLayerThickness;
    float fParallaxRefractionScale;
    float fParallaxInnerLayerUScale;
    float fParallaxInnerLayerVScale;
    float fDisplacementTextureBias;
    float fDisplacementTextureScale;
    float fTessellationPNScale;
    float fTessellationFadeDistance;
    float fTessellationBaseFactor;
    bool bTessellationNeedsDominantUVs;
    bool bTessellationNeedsCrackFreeNormals;
    bool bEnvironmentMapping;
    bool bEnvironmentMappingEye;
    bool bEnvironmentMappingWindow;
    float fEnvironmentMappingMaskScale;
    int iSkyTYpe;
    bool bReflectionsEnabled;
    bool bSilhouetteReflectionsEnabled;
    bool bRefractionsEnabled;
    bool bDepthEnabled;
    bool bVertexUVEnabled;
    bool bVertexAlphaDepthEnabled;
    bool bFoggingEnabled;
    bool bFalloffEnabled;
    bool bRGBFalloffEnabled;
    NiColorA FalloffData;
    bool bSoftEnabled;
    float fSoftDepth;
    NiPoint2 UVoffset;
    NiPoint2 UVScale;
    bool bGrayscaleToPaletteColor;
    bool bGrayscaleToPaletteAlpha;
    NiColor HairTintColor;
    BSShaderTextureSet* spTextureSet;
    BSGraphics::TextureAddressMode eClampMode;
};

// src: PC_PDB_2019 0x1427bd630
BSShaderData::BSShaderData()
    : BSIntrusiveRefCounted(),
      eLightingShader(static_cast<LightingShaderEnum>(0)),
      bSpecularEnabled(false),
      SpecularColor(NiColor_BLACK),
      fSpecularMult(0.0f),
      EmittanceColor(NiColor_BLACK),
      fEmittanceColorScale(1.0f),
      fLightingInfluence(1.0f),
      ucEnvmapMinLOD(0),
      fSmoothness(1.0f),
      fFresnelPower_ShaderDataEntry(5.0f),
      fWetnessControl_SpecScale_ShaderDataEntry(-1.0f),
      fWetnessControl_SpecPowerScale_ShaderDataEntry(-1.0f),
      fWetnessControl_SpecMin_ShaderDataEntry(-1.0f),
      fWetnessControl_EnvMapScale_ShaderDataEntry(-1.0f),
      fWetnessControl_FresnelPower_ShaderDataEntry(-1.0f),
      fWetnessControl_Metalness_ShaderDataEntry(-1.0f),
      bWetnessControl_ScreenSpaceReflections(false),
      rootMaterialPath(),
      fAlpha(1.0f),
      fEmittanceMult(1.0f),
      fLookupScale(1.0f),
      bEmitEnabled(false),
      materialPath(BSShaderDataEmptyPath()),
      bAlphaBlend(false),
      eAlphaSrcBlendMode(static_cast<NiAlphaProperty::AlphaFunction>(6)),
      eAlphaDestBlendMode(static_cast<NiAlphaProperty::AlphaFunction>(7)),
      bAlphaTest(false),
      eAlphaTestFunction(static_cast<NiAlphaProperty::TestFunction>(4)),
      ucAlphaTestRef(0),
      bEnableEditorAlphaRef(false),
      bVertexColors(true),
      bVertexAlpha(false),
      bModelSpaceNormals(false),
      bDecal(false),
      bExternalEmittance(false),
      bHideSecret(false),
      bNoFade(false),
      bDismemberment(false),
      bFacegen(false),
      SkinTint(false),
      bHair(false),
      bTwoSided(false),
      bTree(false),
      bBloodEnabled(false),
      bUniqueAlphaProperty(false),
      bEffectLightingEnabled(false),
      bCastShadows(false),
      bReceiveShadows(false),
      bDissolveFade(false),
      bGlowmap(false),
      bAssumeShadowmask(false),
      bScreenSpaceReflections(false),
      bNonOccluder(false),
      bSkewSpecularAlpha(false),
      Tessellate(false),
      bBackLighting(false),
      bSubSurfaceLighting(false),
      bRimLighting(false),
      fSubSurfaceRolloff(0.0f),
      fRimPower(0.0f),
      fBackLightPower(0.0f),
      bAnisoLighting(false),
      bZBufferWrite(true),
      bZBufferTest(true),
      bRefraction(false),
      fRefractionPower(0.0f),
      bRefractionFalloff(false),
      pLightingFloatControllerA(),
      pLightingUShortControllerA(),
      pLightingColorControllerA(),
      pEffectFloatControllerA(),
      pEffectColorControllerA(),
      pAlphaRefTestController(nullptr),
      bParallax(false),
      bParallaxOcclusion(false),
      bMultiLayerParallax(false),
      fParallaxOcclusionHeightScale(1.0f),
      fParallaxOcclusionMaxPasses(4.0f),
      fParallaxLayerThickness(5.0f),
      fParallaxRefractionScale(1.0f),
      fParallaxInnerLayerUScale(1.0f),
      fParallaxInnerLayerVScale(1.0f),
      fDisplacementTextureBias(0.0f),
      fDisplacementTextureScale(0.0f),
      fTessellationPNScale(0.0f),
      fTessellationFadeDistance(0.0f),
      fTessellationBaseFactor(0.0f),
      bTessellationNeedsDominantUVs(false),
      bTessellationNeedsCrackFreeNormals(false),
      bEnvironmentMapping(false),
      bEnvironmentMappingEye(false),
      bEnvironmentMappingWindow(false),
      fEnvironmentMappingMaskScale(1.0f),
      iSkyTYpe(0),
      bReflectionsEnabled(false),
      bSilhouetteReflectionsEnabled(false),
      bRefractionsEnabled(false),
      bDepthEnabled(false),
      bVertexUVEnabled(false),
      bVertexAlphaDepthEnabled(false),
      bFoggingEnabled(false),
      bFalloffEnabled(false),
      bRGBFalloffEnabled(false),
      FalloffData(NiColorA_BLACK),
      bSoftEnabled(false),
      fSoftDepth(100.0f),
      UVoffset(0.0f, 0.0f),
      UVScale(1.0f, 1.0f),
      bGrayscaleToPaletteColor(false),
      bGrayscaleToPaletteAlpha(false),
      HairTintColor(NiColor_GREY),
      spTextureSet(nullptr),
      eClampMode(static_cast<BSGraphics::TextureAddressMode>(0))
{
}
}   // namespace f4m_1427bd630

// @f4 0x1427be070
// BSShaderData::SetupShaderFlags   bsshaderdata.cpp:399
namespace f4m_1427be080 {
struct LightingOptions {
  unsigned char settingsBeforeSpecular[0x8];
  bool specular;
  unsigned char settingsBeforeVertexColors[0x85];
  bool vertexColors;
  unsigned char settingsBeforeModelSpaceNormals[0x1];
  bool modelSpaceNormals;
  bool decal;
  bool externalEmittance;
  bool localMapClear;
  bool noFade;
  bool dismemberment;
  bool face;
  bool faceGenTint;
  bool hairTint;
  bool twoSided;
  bool treeAnimation;
  bool weaponBlood;
  unsigned char settingsBeforeEffectLighting[0x1];
  bool effectLighting;
  bool castShadows;
  unsigned char settingsBeforeScreenDoorAlphaFade[0x1];
  bool screenDoorAlphaFade;
  bool glowMap;
  unsigned char settingsBeforeWireframe[0x2];
  bool wireframe;
  bool skewSpecularAlpha;
  bool tessellate;
  unsigned char settingsBeforeAnisotropicLighting[0x11];
  bool anisotropicLighting;
  bool depthWrite;
  bool depthTest;
  bool refraction;
  unsigned char settingsBeforeRefractionFalloff[0x4];
  bool refractionFalloff;
  unsigned char settingsBeforeMultilayerParallax[0x89];
  bool multilayerParallax;
  unsigned char settingsBeforeEnvironmentMap[0x2f];
  bool environmentMap;
  unsigned char settingsBeforeFalloff[0x14];
  bool falloff;
  bool rgbFalloff;
  unsigned char settingsBeforeSoftEffect[0x13];
  bool softEffect;
  unsigned char settingsBeforePaletteColor[0x17];
  bool paletteColor;
  bool paletteAlpha;
};
struct NiTriShape;
struct BSTriShape;
struct ShapeDispatch {
  void (*baseMethods[10])();
  BSTriShape *(*asTriShape)(void *);
  void (*geometryMethods[5])();
  NiTriShape *(*asNiTriShape)(void *);
};
struct SceneShape {
  ShapeDispatch *dispatch;
  unsigned char sceneObject[0x100];
  unsigned __int64 flags;
};
struct NiTriShapeData {
  unsigned char geometry[0x40];
  void *colors;
};
struct NiTriShape : SceneShape {
  unsigned char geometryState[0x20];
  NiTriShapeData *data;
  void *skin;
};
struct BSTriShape : SceneShape {
  unsigned char geometryState[0x30];
  void *skin;
  void *rendererData;
  unsigned __int64 vertexDesc;
  unsigned ColorOffset() const {
    return static_cast<unsigned>((vertexDesc >> 22) & 60);
  }
};
struct BSShaderProperty;
extern void BSShaderProperty_SetFlag(BSShaderProperty *, unsigned int, bool);

void BSShaderData_SetupShaderFlags(LightingOptions &options, BSShaderProperty *property,
                   SceneShape *shape, bool updateColors, bool preserveDecal) {
  bool skinned = false;
  if (shape) {
    if (shape->dispatch->asNiTriShape(shape)) {
      NiTriShape *geometry = static_cast<NiTriShape *>(shape);
      skinned = geometry->skin != 0;
      if (updateColors)
        options.vertexColors = geometry->data->colors != 0;
    } else if (shape->dispatch->asTriShape(shape)) {
      BSTriShape *geometry = static_cast<BSTriShape *>(shape);
      skinned = geometry->skin != 0;
      if (updateColors)
        options.vertexColors = geometry->ColorOffset() != 0;
    }
    if (options.wireframe)
      shape->flags |= 1ULL << 48;
    else
      shape->flags &= ~(1ULL << 48);
  }
  BSShaderProperty_SetFlag(property, 1, skinned);
  if (updateColors)
    BSShaderProperty_SetFlag(property, 37, options.vertexColors);
  BSShaderProperty_SetFlag(property, 7,
                options.environmentMap && !options.multilayerParallax);
  BSShaderProperty_SetFlag(property, 10, options.face);
  BSShaderProperty_SetFlag(property, 21, options.faceGenTint);
  BSShaderProperty_SetFlag(property, 12, options.modelSpaceNormals);
  BSShaderProperty_SetFlag(property, 15, options.refraction);
  BSShaderProperty_SetFlag(property, 16, options.refractionFalloff);
  BSShaderProperty_SetFlag(property, 18, options.hairTint);
  if (!preserveDecal) {
    BSShaderProperty_SetFlag(property, 26, options.decal);
    BSShaderProperty_SetFlag(property, 27, options.decal);
  }
  BSShaderProperty_SetFlag(property, 31, options.depthTest);
  BSShaderProperty_SetFlag(property, 32, options.depthWrite);
  BSShaderProperty_SetFlag(property, 20, options.localMapClear);
  BSShaderProperty_SetFlag(property, 35, options.noFade);
  BSShaderProperty_SetFlag(property, 47, options.dismemberment);
  BSShaderProperty_SetFlag(property, 62, options.effectLighting);
  BSShaderProperty_SetFlag(property, 6, options.falloff);
  BSShaderProperty_SetFlag(property, 8, options.rgbFalloff);
  BSShaderProperty_SetFlag(property, 56, options.multilayerParallax);
  BSShaderProperty_SetFlag(property, 61, options.treeAnimation);
  BSShaderProperty_SetFlag(property, 49, options.weaponBlood);
  BSShaderProperty_SetFlag(property, 30, options.softEffect);
  BSShaderProperty_SetFlag(property, 4, options.paletteColor);
  BSShaderProperty_SetFlag(property, 5, options.paletteAlpha);
  BSShaderProperty_SetFlag(property, 53, options.anisotropicLighting);
  BSShaderProperty_SetFlag(property, 9, options.castShadows);
  BSShaderProperty_SetFlag(property, 19, options.screenDoorAlphaFade);
  BSShaderProperty_SetFlag(property, 38, options.glowMap);
  BSShaderProperty_SetFlag(property, 36, options.twoSided);
  BSShaderProperty_SetFlag(property, 0, options.specular);
  BSShaderProperty_SetFlag(property, 29, options.externalEmittance);
  BSShaderProperty_SetFlag(property, 25, options.tessellate);
  BSShaderProperty_SetFlag(property, 54, options.skewSpecularAlpha);
}
}   // namespace f4m_1427be080

// @f4 0x1427be440
// BSShaderData::SetupWaterShaderFlags   bsshaderdata.cpp:526
namespace f4m_1427be450 {
struct FlagSource_1427be450 {
    uint8_t unk000[0x188];
    uint8_t flag188;   
    uint8_t unk189;
    uint8_t flag18a;   
    uint8_t flag18b;   
    uint8_t flag18c;   
    uint8_t flag18d;   
};

struct FlagTarget_1427be450 {
    uint8_t unk00[0x70];
    uint32_t flags;    
};

void BSShaderData_SetupWaterShaderFlags(FlagSource_1427be450* source, FlagTarget_1427be450* target)
{
    if (source->flag188)
        target->flags |= 0x40;
    else
        target->flags &= ~0x40u;

    if (source->flag18a)
        target->flags |= 0x80;
    else
        target->flags &= ~0x80u;

    if (source->flag18b)
        target->flags |= 4;
    else
        target->flags &= ~4u;

    if (source->flag18c)
        target->flags |= 0x100;
    else
        target->flags &= ~0x100u;

    if (source->flag18d)
        target->flags |= 0x200;
    else
        target->flags &= ~0x200u;
}
}   // namespace f4m_1427be450

// @f4 0x1427be680
// BSShaderData::SetupTexturesLightingShader   bsshaderdata.cpp:478
namespace f4m_1427be690 {
// src: PC_PDB_2019 void BSShaderData::SetupTexturesLightingShader(BSLightingShaderProperty*) (bsshaderdata.cpp:478)
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1427be690_3f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t) = 0;
};

uint32_t SetupTexturesLightingShader(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1d0);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(arg2 + 0x58);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(value171 + 0x78);
    if (!(value241 == value101)) {
        if (!(value101 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value101)->value);
        }
        *reinterpret_cast<uint64_t*>(value171 + 0x78) = value101;
        if (!(value241 == 0)) {
            const uint32_t atomicValue541 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value241)->value));
            if (!(atomicValue541 != 0)) {
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value241);
                reinterpret_cast<DispatchInterface1427be690_3f*>(value241)->Invoke(arg2, value171);
            }
        }
    }
    const uint64_t value661 = *reinterpret_cast<const uint64_t*>(arg2 + 0x58);
    const uint32_t value701 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1d8);
    *reinterpret_cast<uint32_t*>(value661 + 0x70) = value701;
    return value701;
}
}   // namespace f4m_1427be690

// @f4 0x1427bef40
// BSShaderData::SetupTexturesTallGrassShader   bsshaderdata.cpp:543
namespace f4m_1427bef50 {
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual const char* GetName(uint32_t flags);
};

struct Owner {
    uint8_t base[0x1d0];
    Source* source;
};

class BSFixedString {
public:
    BSFixedString(const char* string) throw();
    ~BSFixedString() throw();

    const char* data;
};

void BSFixedString_op_assign(BSFixedString* destination, const BSFixedString& source) throw();

struct Destination {
    uint8_t base[0xe8];
    BSFixedString name;
};

// Copies the diffuse texture's name from the source into the destination.
// BSShaderData::SetupTexturesTallGrassShader  // src: PDB 1.10.155
void BSShaderData_SetupTexturesTallGrassShader(Owner* owner, Destination* destination)
{
    if (owner->source) {
        BSFixedString_op_assign(&destination->name, BSFixedString(owner->source->GetName(0)));
    }
}
}   // namespace f4m_1427bef50

// @f4 0x1427befa0
// BSShaderData::SetupTexturesSkyShader   bsshaderdata.cpp:556
namespace f4m_1427befb0 {
extern "C" void* BSFixedString_ctor(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSFixedString_op_assign(void* self, void* str);

struct Cls_1427befb0 {
    uint8_t unk00[0x1d0];
    void* unk1d0;
};

extern "C" void BSShaderData_SetupTexturesSkyShader(Cls_1427befb0* self, uint8_t* obj)
{
    void* ptr = self->unk1d0;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        const char* name = reinterpret_cast<const char* (*)(void*, int)>(vtbl[0x148 / 8])(ptr, 0);
        uint8_t buf[8];
        void* ret = BSFixedString_ctor(buf, name);
        BSFixedString_op_assign(obj + 0x98, ret);
        BSFixedString_dtor(buf);
    }
}
}   // namespace f4m_1427befb0

// @f4 0x1427bf020
// BSShaderData::LoadBinary   bsshaderdata.cpp:2194
namespace f4m_1427bf030 {
// Three float channels.  src: symbol map (the bound colour reader's signature names this type)
struct MaterialColor_1427bf030 {
  float red;
  float green;
  float blue;
};

// Four float channels.
struct ColorA_1427bf030 {
  float red;
  float green;
  float blue;
  float alpha;
};

// A pair of floats.
struct Point2_1427bf030 {
  float x;
  float y;
};

// A heap array of controller pointers: the allocator block, then the element count.
struct ControllerArray_1427bf030 {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
};

struct StringPoolEntry;

// A pooled string.  src: symbol map (the bound path reader's signature names this type)
struct MaterialPath_1427bf030 {
  StringPoolEntry *entry;
  const char *Text() const;
  uint32_t Length() const;
};

// src: RTTI
struct TextureSet_1427bf030;

// The virtual table of the texture set, one named entry per slot.
struct TextureSetDispatch_1427bf030 {
  const void *destructor;
  // reasoned name: called when the last reference goes away
  void (*unk08)(TextureSet_1427bf030 *);
  const void *unk010;
  const void *unk018;
  const void *unk020;
  const void *unk028;
  const void *unk030;
  const void *unk038;
  const void *unk040;
  const void *unk048;
  const void *unk050;
  const void *unk058;
  const void *unk060;
  const void *unk068;
  const void *unk070;
  const void *unk078;
  const void *unk080;
  const void *unk088;
  const void *unk090;
  const void *unk098;
  const void *unk0a0;
  const void *unk0a8;
  const void *unk0b0;
  const void *unk0b8;
  const void *unk0c0;
  const void *unk0c8;
  const void *unk0d0;
  const void *unk0d8;
  const void *unk0e0;
  const void *unk0e8;
  const void *unk0f0;
  const void *unk0f8;
  const void *unk100;
  const void *unk108;
  const void *unk110;
  const void *unk118;
  const void *unk120;
  const void *unk128;
  const void *unk130;
  const void *unk138;
  const void *unk140;
  const void *unk148;
  const void *unk150;
  const void *unk158;
  // reasoned name: stores the path of one texture slot
  void (*unk160)(TextureSet_1427bf030 *, int32_t, const char *);
};

// The texture set a material owns.
struct TextureSet_1427bf030 {
  const TextureSetDispatch_1427bf030 *dispatch;
  long refCount;
  MaterialPath_1427bf030 paths[10];

  uint32_t IncRef() { return (uint32_t)_InterlockedIncrement(&refCount); }

  uint32_t DecRef() {
    uint32_t remaining = (uint32_t)_InterlockedDecrement(&refCount);
    if (remaining == 0)
      dispatch->unk08(this);
    return remaining;
  }
};

// The serialized state of one shader material.
// src: PC_PDB_2019 0x1427bf030
struct BSShaderData_1427bf030 {
  uint32_t refCount;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eLightingShader;
  // src: PC_PDB_2019 0x1427bf030
  bool bSpecularEnabled;
  // src: PC_PDB_2019 0x1427bf030
  MaterialColor_1427bf030 SpecularColor;
  // src: PC_PDB_2019 0x1427bf030
  float fSpecularMult;
  // src: PC_PDB_2019 0x1427bf030
  MaterialColor_1427bf030 EmittanceColor;
  // src: PC_PDB_2019 0x1427bf030
  float fEmittanceColorScale;
  // src: PC_PDB_2019 0x1427bf030
  float fLightingInfluence;
  // src: PC_PDB_2019 0x1427bf030
  uint8_t ucEnvmapMinLOD;
  // src: PC_PDB_2019 0x1427bf030
  float fSmoothness;
  // src: PC_PDB_2019 0x1427bf030
  float fFresnelPower_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_SpecScale_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_SpecPowerScale_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_SpecMin_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_EnvMapScale_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_FresnelPower_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_Metalness_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  bool bWetnessControl_ScreenSpaceReflections;
  // src: PC_PDB_2019 0x1427bf030
  MaterialPath_1427bf030 rootMaterialPath;
  // src: PC_PDB_2019 0x1427bf030
  float fAlpha;
  // src: PC_PDB_2019 0x1427bf030
  float fEmittanceMult;
  // src: PC_PDB_2019 0x1427bf030
  float fLookupScale;
  // src: PC_PDB_2019 0x1427bf030
  bool bEmitEnabled;
  // src: PC_PDB_2019 0x1427bf030
  MaterialPath_1427bf030 materialPath;
  // src: PC_PDB_2019 0x1427bf030
  bool bAlphaBlend;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eAlphaSrcBlendMode;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eAlphaDestBlendMode;
  // src: PC_PDB_2019 0x1427bf030
  bool bAlphaTest;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eAlphaTestFunction;
  // src: PC_PDB_2019 0x1427bf030
  uint8_t ucAlphaTestRef;
  // src: PC_PDB_2019 0x1427bf030
  bool bEnableEditorAlphaRef;
  // src: PC_PDB_2019 0x1427bf030
  bool bVertexColors;
  // src: PC_PDB_2019 0x1427bf030
  bool bVertexAlpha;
  // src: PC_PDB_2019 0x1427bf030
  bool bModelSpaceNormals;
  // src: PC_PDB_2019 0x1427bf030
  bool bDecal;
  // src: PC_PDB_2019 0x1427bf030
  bool bExternalEmittance;
  // src: PC_PDB_2019 0x1427bf030
  bool bHideSecret;
  // src: PC_PDB_2019 0x1427bf030
  bool bNoFade;
  // src: PC_PDB_2019 0x1427bf030
  bool bDismemberment;
  // src: PC_PDB_2019 0x1427bf030
  bool bFacegen;
  // src: PC_PDB_2019 0x1427bf030
  bool SkinTint;
  // src: PC_PDB_2019 0x1427bf030
  bool bHair;
  // src: PC_PDB_2019 0x1427bf030
  bool bTwoSided;
  // src: PC_PDB_2019 0x1427bf030
  bool bTree;
  // src: PC_PDB_2019 0x1427bf030
  bool bBloodEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bUniqueAlphaProperty;
  // src: PC_PDB_2019 0x1427bf030
  bool bEffectLightingEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bCastShadows;
  // src: PC_PDB_2019 0x1427bf030
  bool bReceiveShadows;
  // src: PC_PDB_2019 0x1427bf030
  bool bDissolveFade;
  // src: PC_PDB_2019 0x1427bf030
  bool bGlowmap;
  // src: PC_PDB_2019 0x1427bf030
  bool bAssumeShadowmask;
  // src: PC_PDB_2019 0x1427bf030
  bool bScreenSpaceReflections;
  // src: PC_PDB_2019 0x1427bf030
  bool bNonOccluder;
  // src: PC_PDB_2019 0x1427bf030
  bool bSkewSpecularAlpha;
  // src: PC_PDB_2019 0x1427bf030
  bool Tessellate;
  // src: PC_PDB_2019 0x1427bf030
  bool bBackLighting;
  // src: PC_PDB_2019 0x1427bf030
  bool bSubSurfaceLighting;
  // src: PC_PDB_2019 0x1427bf030
  bool bRimLighting;
  // src: PC_PDB_2019 0x1427bf030
  float fSubSurfaceRolloff;
  // src: PC_PDB_2019 0x1427bf030
  float fRimPower;
  // src: PC_PDB_2019 0x1427bf030
  float fBackLightPower;
  // src: PC_PDB_2019 0x1427bf030
  bool bAnisoLighting;
  // src: PC_PDB_2019 0x1427bf030
  bool bZBufferWrite;
  // src: PC_PDB_2019 0x1427bf030
  bool bZBufferTest;
  // src: PC_PDB_2019 0x1427bf030
  bool bRefraction;
  // src: PC_PDB_2019 0x1427bf030
  float fRefractionPower;
  // src: PC_PDB_2019 0x1427bf030
  bool bRefractionFalloff;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray_1427bf030 pLightingFloatControllerA;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray_1427bf030 pLightingUShortControllerA;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray_1427bf030 pLightingColorControllerA;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray_1427bf030 pEffectFloatControllerA;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray_1427bf030 pEffectColorControllerA;
  // src: PC_PDB_2019 0x1427bf030
  void *pAlphaRefTestController;
  // src: PC_PDB_2019 0x1427bf030
  bool bParallax;
  // src: PC_PDB_2019 0x1427bf030
  bool bParallaxOcclusion;
  // src: PC_PDB_2019 0x1427bf030
  bool bMultiLayerParallax;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxOcclusionHeightScale;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxOcclusionMaxPasses;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxLayerThickness;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxRefractionScale;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxInnerLayerUScale;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxInnerLayerVScale;
  // src: PC_PDB_2019 0x1427bf030
  float fDisplacementTextureBias;
  // src: PC_PDB_2019 0x1427bf030
  float fDisplacementTextureScale;
  // src: PC_PDB_2019 0x1427bf030
  float fTessellationPNScale;
  // src: PC_PDB_2019 0x1427bf030
  float fTessellationFadeDistance;
  // src: PC_PDB_2019 0x1427bf030
  float fTessellationBaseFactor;
  // src: PC_PDB_2019 0x1427bf030
  bool bTessellationNeedsDominantUVs;
  // src: PC_PDB_2019 0x1427bf030
  bool bTessellationNeedsCrackFreeNormals;
  // src: PC_PDB_2019 0x1427bf030
  bool bEnvironmentMapping;
  // src: PC_PDB_2019 0x1427bf030
  bool bEnvironmentMappingEye;
  // src: PC_PDB_2019 0x1427bf030
  bool bEnvironmentMappingWindow;
  // src: PC_PDB_2019 0x1427bf030
  float fEnvironmentMappingMaskScale;
  // src: PC_PDB_2019 0x1427bf030
  int32_t iSkyTYpe;
  // src: PC_PDB_2019 0x1427bf030
  bool bReflectionsEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bSilhouetteReflectionsEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bRefractionsEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bDepthEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bVertexUVEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bVertexAlphaDepthEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bFoggingEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bFalloffEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bRGBFalloffEnabled;
  // src: PC_PDB_2019 0x1427bf030
  ColorA_1427bf030 FalloffData;
  // src: PC_PDB_2019 0x1427bf030
  bool bSoftEnabled;
  // src: PC_PDB_2019 0x1427bf030
  float fSoftDepth;
  // src: PC_PDB_2019 0x1427bf030
  Point2_1427bf030 UVoffset;
  // src: PC_PDB_2019 0x1427bf030
  Point2_1427bf030 UVScale;
  // src: PC_PDB_2019 0x1427bf030
  bool bGrayscaleToPaletteColor;
  // src: PC_PDB_2019 0x1427bf030
  bool bGrayscaleToPaletteAlpha;
  // src: PC_PDB_2019 0x1427bf030
  MaterialColor_1427bf030 HairTintColor;
  // src: PC_PDB_2019 0x1427bf030
  TextureSet_1427bf030 *spTextureSet;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eClampMode;
};
static_assert(sizeof(BSShaderData_1427bf030) == 480, "shader data size");

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern const char *BSShaderDataUtils_DefaultRootMaterialName;
extern const MaterialColor_1427bf030 NiColor_BLACK;

void MemoryManager_UpdateInitState(void *, int *);
void *MemoryManager_Allocate(void *, size_t, uint32_t, bool);
TextureSet_1427bf030 *BSShaderTextureSet_ctor(void *);
void BSFixedString_ctor_2(MaterialPath_1427bf030 *);
MaterialPath_1427bf030 *BSFixedString_ctor(MaterialPath_1427bf030 *, const char *);
MaterialPath_1427bf030 *BSFixedString_op_assign_2(MaterialPath_1427bf030 *destination, MaterialPath_1427bf030 *source);
const char *BSFixedString_QString(const MaterialPath_1427bf030 *);
void BSFixedString_dtor(MaterialPath_1427bf030 *);
void BSFixedString_op_shift_left(MaterialPath_1427bf030 *, const char *);
uint32_t BSFixedString_QLength(const MaterialPath_1427bf030 *);

inline const char *MaterialPath_1427bf030::Text() const { return BSFixedString_QString(this); }

inline uint32_t MaterialPath_1427bf030::Length() const { return BSFixedString_QLength(this); }

// A read cursor over a block of serialized bytes.  src: symbol map (the bound colour and path
// readers' signatures name this type)
struct MaterialReader_1427bf030 {
  const uint8_t *begin;
  const uint8_t *end;
  const uint8_t *cursor;

  void ReadByte(uint8_t &value) {
    value = *cursor;
    ++cursor;
  }

  // Scalars are stored byte by byte.
  template <class T> void Read(T &value) {
    uint8_t *bytes = reinterpret_cast<uint8_t *>(&value);
    for (size_t index = 0; index < sizeof(T); ++index)
      ReadByte(bytes[index]);
  }

  // A path is a length followed by that many characters; an empty one leaves the destination alone.
  void ReadPath(MaterialPath_1427bf030 &path) {
    uint32_t length;
    Read(length);
    if (length != 0) {
      MaterialPath_1427bf030 temporary;
      MaterialPath_1427bf030 *decoded =
          BSFixedString_ctor(&temporary, reinterpret_cast<const char *>(cursor));
      BSFixedString_op_assign_2(&path, decoded);
      BSFixedString_dtor(&temporary);
      cursor += length;
    }
  }
};

MaterialReader_1427bf030 *BSStreamer_BaseT_op_shift_right(MaterialReader_1427bf030 *, void *);
MaterialReader_1427bf030 *BSStreamer_BaseT_op_shift_right_2(MaterialReader_1427bf030 *, MaterialPath_1427bf030 *);

// Reads one texture path and hands it to the texture set.
inline void ReadTexture_1427bf030(MaterialReader_1427bf030 *reader, MaterialPath_1427bf030 &texName,
                        BSShaderData_1427bf030 *shaderData, int32_t slot) {
  reader->ReadPath(texName);
  TextureSet_1427bf030 *textures = shaderData->spTextureSet;
  const TextureSetDispatch_1427bf030 *dispatch = textures->dispatch;
  const char *text = texName.Text();
  dispatch->unk160(textures, slot, text);
}

// BSShaderData::LoadBinary: fills the material from its binary form; effect materials are type 0, lighting
// materials type 8.
// src: PC_PDB_2019 0x1427bf030
void BSShaderData_LoadBinary(BSShaderData_1427bf030 *shaderData, MaterialReader_1427bf030 &arStreamer,
                   uint32_t aeShaderType) {
  // src: PC_PDB_2019 0x1427bf030
  MaterialPath_1427bf030 texName;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t version = 0;
  BSFixedString_ctor_2(&texName);
  if (!shaderData->spTextureSet) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void *storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(TextureSet_1427bf030), 0, false);
    TextureSet_1427bf030 *textures = storage ? BSShaderTextureSet_ctor(storage) : nullptr;
    TextureSet_1427bf030 *oldTextures = shaderData->spTextureSet;
    if (oldTextures != textures) {
      if (textures)
        textures->IncRef();
      shaderData->spTextureSet = textures;
      if (oldTextures)
        oldTextures->DecRef();
    }
  }

  uint32_t signature;
  arStreamer.Read(signature);
  arStreamer.Read(version);
  arStreamer.Read(shaderData->eClampMode);
  arStreamer.Read(shaderData->UVoffset.x);
  arStreamer.Read(shaderData->UVoffset.y);
  arStreamer.Read(shaderData->UVScale.x);
  arStreamer.Read(shaderData->UVScale.y);
  arStreamer.Read(shaderData->fAlpha);
  arStreamer.Read(shaderData->bAlphaBlend);
  arStreamer.Read(shaderData->eAlphaSrcBlendMode);
  arStreamer.Read(shaderData->eAlphaDestBlendMode);
  arStreamer.Read(shaderData->ucAlphaTestRef);
  arStreamer.Read(shaderData->bAlphaTest);
  arStreamer.Read(shaderData->bZBufferWrite);
  arStreamer.Read(shaderData->bZBufferTest);
  arStreamer.Read(shaderData->bScreenSpaceReflections);
  arStreamer.Read(shaderData->bWetnessControl_ScreenSpaceReflections);
  arStreamer.Read(shaderData->bDecal);
  arStreamer.Read(shaderData->bTwoSided);
  arStreamer.Read(shaderData->bNoFade);
  arStreamer.Read(shaderData->bNonOccluder);
  arStreamer.Read(shaderData->bRefraction);
  arStreamer.Read(shaderData->bRefractionFalloff);
  arStreamer.Read(shaderData->fRefractionPower);
  arStreamer.Read(shaderData->bEnvironmentMapping);
  arStreamer.Read(shaderData->fEnvironmentMappingMaskScale);
  arStreamer.Read(shaderData->bGrayscaleToPaletteColor);


  if (aeShaderType == 0) {
    shaderData->bNonOccluder = shaderData->bNonOccluder || !shaderData->bZBufferWrite;
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 0);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 1);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 2);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 3);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 4);
    arStreamer.Read(shaderData->bBloodEnabled);
    arStreamer.Read(shaderData->bEffectLightingEnabled);
    arStreamer.Read(shaderData->bFalloffEnabled);
    arStreamer.Read(shaderData->bRGBFalloffEnabled);
    arStreamer.Read(shaderData->bGrayscaleToPaletteAlpha);
    arStreamer.Read(shaderData->bSoftEnabled);
    arStreamer.Read(shaderData->EmittanceColor.red);
    arStreamer.Read(shaderData->EmittanceColor.green);
    arStreamer.Read(shaderData->EmittanceColor.blue);
    arStreamer.Read(shaderData->fEmittanceColorScale);
    arStreamer.Read(shaderData->FalloffData.red);
    arStreamer.Read(shaderData->FalloffData.green);
    arStreamer.Read(shaderData->FalloffData.blue);
    arStreamer.Read(shaderData->FalloffData.alpha);
    arStreamer.Read(shaderData->fLightingInfluence);
    arStreamer.Read(shaderData->ucEnvmapMinLOD);
    arStreamer.Read(shaderData->fSoftDepth);
  } else if (aeShaderType == 8) {
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 0);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 1);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 7);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 3);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 4);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 2);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 6);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 5);
    ReadTexture_1427bf030(&arStreamer, texName, shaderData, 8);
    arStreamer.Read(shaderData->bEnableEditorAlphaRef);
    arStreamer.Read(shaderData->bRimLighting);
    arStreamer.Read(shaderData->fRimPower);
    arStreamer.Read(shaderData->fBackLightPower);
    arStreamer.Read(shaderData->bSubSurfaceLighting);
    arStreamer.Read(shaderData->fSubSurfaceRolloff);
    arStreamer.Read(shaderData->bSpecularEnabled);
    MaterialReader_1427bf030 *section = BSStreamer_BaseT_op_shift_right(&arStreamer, &shaderData->SpecularColor);
    section->Read(shaderData->fSpecularMult);
    section->Read(shaderData->fSmoothness);
    section->Read(shaderData->fFresnelPower_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_SpecScale_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_SpecPowerScale_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_SpecMin_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_EnvMapScale_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_FresnelPower_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_Metalness_ShaderDataEntry);
    BSStreamer_BaseT_op_shift_right_2(&arStreamer, &shaderData->rootMaterialPath);
    if (shaderData->rootMaterialPath.Length() == 0)
      BSFixedString_op_shift_left(&shaderData->rootMaterialPath, BSShaderDataUtils_DefaultRootMaterialName);
    arStreamer.Read(shaderData->bAnisoLighting);
    arStreamer.Read(shaderData->bEmitEnabled);
    if (shaderData->bEmitEnabled) {
      arStreamer.Read(shaderData->EmittanceColor.red);
      arStreamer.Read(shaderData->EmittanceColor.green);
      arStreamer.Read(shaderData->EmittanceColor.blue);
    } else {
      shaderData->EmittanceColor = NiColor_BLACK;
    }
    arStreamer.Read(shaderData->fEmittanceMult);
    arStreamer.Read(shaderData->bModelSpaceNormals);
    arStreamer.Read(shaderData->bExternalEmittance);
    arStreamer.Read(shaderData->bBackLighting);
    arStreamer.Read(shaderData->bReceiveShadows);
    arStreamer.Read(shaderData->bHideSecret);
    arStreamer.Read(shaderData->bCastShadows);
    arStreamer.Read(shaderData->bDissolveFade);
    arStreamer.Read(shaderData->bAssumeShadowmask);
    arStreamer.Read(shaderData->bGlowmap);
    arStreamer.Read(shaderData->bEnvironmentMappingWindow);
    arStreamer.Read(shaderData->bEnvironmentMappingEye);
    arStreamer.Read(shaderData->bHair);
    section = BSStreamer_BaseT_op_shift_right(&arStreamer, &shaderData->HairTintColor);
    section->Read(shaderData->bTree);
    section->Read(shaderData->bFacegen);
    section->Read(shaderData->SkinTint);
    section->Read(shaderData->Tessellate);
    section->Read(shaderData->fDisplacementTextureBias);
    section->Read(shaderData->fDisplacementTextureScale);
    section->Read(shaderData->fTessellationPNScale);
    section->Read(shaderData->fTessellationBaseFactor);
    section->Read(shaderData->fTessellationFadeDistance);
    section->Read(shaderData->fLookupScale);
    if (version >= 1) {
      arStreamer.Read(shaderData->bSkewSpecularAlpha);
    }
  }
  BSFixedString_dtor(&texName);
}
}   // namespace f4m_1427bf030

// @f4 0x1427c0710
// BSShaderData::SaveBinary   bsshaderdata.cpp:2309
namespace f4m_1427c0720 {
struct MaterialColor {
    float red;
    float green;
    float blue;
};

struct MaterialPath {
    const char* text;
};

struct TextureSet {
    const void* const* dispatch;
    
    const MaterialPath* GetPath(int32_t index) const
    {
        typedef const MaterialPath* (*GetTexturePath)(const TextureSet*, int32_t);
        return reinterpret_cast<GetTexturePath>(dispatch[40])(this, index);
    }

};

struct Material {
    const void* dispatch;
    bool specularEnabled;
    MaterialColor specularColor;
    float specularMult;
    MaterialColor emissiveColor;
    float baseColorScale;
    float lightingInfluence;
    uint8_t envmapMinLOD;
    float smoothness;
    float fresnelPower;
    float wetnessControlSpecScale;
    float wetnessControlSpecPowerScale;
    float wetnessControlSpecMin;
    float wetnessControlEnvMapScale;
    float wetnessControlFresnelPower;
    float wetnessControlMetalness;
    bool wetnessScreenSpaceReflections;
    MaterialPath rootMaterialPath;
    float alpha;
    float emittanceMult;
    float grayscalePaletteScale;
    bool emittanceEnabled;
    std::aligned_storage<0xb, 1>::type materialState6d;
    bool alphaBlend;
    uint32_t sourceBlend;
    uint32_t destinationBlend;
    bool alphaTest;
    std::aligned_storage<0x7, 1>::type materialState85;
    uint8_t alphaTestReference;
    bool enableEditorAlphaRef;
    std::aligned_storage<0x2, 1>::type materialState8e;
    bool modelSpaceNormals;
    bool decal;
    bool externalEmittance;
    bool hideSecret;
    bool decalNoFade;
    std::aligned_storage<1, 1>::type materialState95;
    bool facegen;
    bool skinTint;
    bool hair;
    bool twoSided;
    bool tree;
    bool bloodEnabled;
    std::aligned_storage<1, 1>::type materialState9c;
    bool effectLightingEnabled;
    bool castShadows;
    bool receiveShadows;
    bool dissolveFade;
    bool glowmap;
    bool assumeShadowmask;
    bool screenSpaceReflections;
    bool nonOccluder;
    bool skewSpecularAlpha;
    bool tessellate;
    bool backLighting;
    bool subsurfaceLighting;
    bool rimLighting;
    float subsurfaceLightingRolloff;
    float rimPower;
    float backLightPower;
    bool anisoLighting;
    bool zBufferWrite;
    bool zBufferTest;
    bool refraction;
    float refractionPower;
    bool refractionFalloff;
    std::aligned_storage<0x8b, 1>::type materialStatec1;
    float parallaxOcclusionHeightScale;
    float parallaxOcclusionMaxPasses;
    float parallaxLayerThickness;
    float parallaxRefractionScale;
    float parallaxInnerLayerUScale;
    float parallaxInnerLayerVScale;
    float displacementTextureBias;
    float displacementTextureScale;
    float tessellationPNScale;
    float tessellationFadeDistance;
    float tessellationBaseFactor;
    bool tessellationNeedsDominantUVs;
    bool tessellationNeedsCrackFreeNormals;
    bool environmentMapping;
    bool environmentMappingEye;
    bool environmentMappingWindow;
    float environmentMappingMaskScale;
    std::aligned_storage<0xb, 1>::type materialState184;
    bool falloffEnabled;
    bool falloffColorEnabled;
    float falloffStartAngle;
    float falloffStopAngle;
    float falloffStartOpacity;
    float falloffStopOpacity;
    bool softEnabled;
    float softDepth;
    float uOffset;
    float vOffset;
    float uScale;
    float vScale;
    bool grayscaleToPaletteColor;
    bool grayscaleToPaletteAlpha;
    MaterialColor hairTintColor;
    TextureSet* textures;
    uint32_t uvTiling;
};

extern const char* BSShaderDataUtils_DefaultRootMaterialName;
void BSFixedString_ctor_2(MaterialPath*);
const char* BSFixedString_QString(const MaterialPath*);
void BSFixedString_dtor(MaterialPath*);
void BSFixedString_op_shift_left(MaterialPath*, const char*);
uint32_t BSFixedString_QLength(const MaterialPath*);

struct MaterialWriter {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* cursor;

    template<class T> void Write(T value) {
        const uint8_t* source = reinterpret_cast<const uint8_t*>(&value);
        for (size_t i = 0; i < sizeof(T); ++i) {
            *cursor = *source++;
            ++cursor;
        }
    }

    MaterialWriter& operator<<(MaterialColor color) {
        const uint8_t* source = reinterpret_cast<const uint8_t*>(&color);
        for (size_t i = 0; i < sizeof(color); ++i) {
            *cursor = *source++;
            ++cursor;
        }
        return *this;
    }

    template<class T> MaterialWriter& operator<<(const T& field) {
        Write(field);
        return *this;
    }

    void WritePath(const MaterialPath& path) {
        uint32_t length = BSFixedString_QLength(&path) + 1;
        const char* text = BSFixedString_QString(&path);
        Write(length);
        for (uint32_t i = 0; i < length; ++i) {
            *cursor = *text++;
            ++cursor;
        }
    }
};

extern void BSFixedString_op_assign(MaterialPath*, const MaterialPath*);
extern MaterialWriter* BSStreamer_BaseT_op_shift_left(MaterialWriter*, const MaterialPath*);
extern bool op_equals(const MaterialPath*, const char*);
extern const MaterialPath* BSFixedString_QEmptyString();

inline void RelativePath(MaterialPath& output, const MaterialPath* path) {
    BSFixedString_ctor_2(&output);
    if (BSFixedString_QLength(path) && (*BSFixedString_QString(path) == '\\' || *BSFixedString_QString(path) == '/'))
        BSFixedString_op_shift_left(&output, BSFixedString_QString(path) + 1);
    else
        BSFixedString_op_assign(&output, path);
}

void BSShaderData_SaveBinary(Material* material, MaterialWriter* writer, uint32_t shaderType)
{
    writer->Write('B');
    writer->Write('G');
    if (shaderType == 0)
        writer->Write('E');
    else
        writer->Write('S');
    writer->Write('M');
    writer->Write(uint32_t(2));
    writer->Write(material->uvTiling);
    writer->Write(material->uOffset);
    writer->Write(material->vOffset);
    writer->Write(material->uScale);
    writer->Write(material->vScale);
    writer->Write(material->alpha);
    writer->Write(material->alphaBlend);
    writer->Write(material->sourceBlend);
    writer->Write(material->destinationBlend);
    writer->Write(material->alphaTestReference);
    writer->Write(material->alphaTest);
    writer->Write(material->zBufferWrite);
    writer->Write(material->zBufferTest);
    writer->Write(material->screenSpaceReflections);
    writer->Write(material->wetnessScreenSpaceReflections);
    writer->Write(material->decal);
    writer->Write(material->twoSided);
    writer->Write(material->decalNoFade);
    writer->Write(material->nonOccluder);
    writer->Write(material->refraction);
    writer->Write(material->refractionFalloff);
    writer->Write(material->refractionPower);
    writer->Write(material->environmentMapping);
    writer->Write(material->environmentMappingMaskScale);
    writer->Write(material->grayscaleToPaletteColor);

    MaterialPath path;
    BSFixedString_ctor_2(&path);
    if (shaderType == 0) {
        {
            MaterialPath environment;
            MaterialPath grayscale;
            MaterialPath glow;
            MaterialPath normal;
            MaterialPath diffuse;
            TextureSet* textures = material->textures;
            RelativePath(environment, textures->GetPath(4));
            RelativePath(grayscale, textures->GetPath(3));
            RelativePath(glow, textures->GetPath(2));
            RelativePath(normal, textures->GetPath(1));
            RelativePath(diffuse, textures->GetPath(0));
            writer->WritePath(diffuse);
            writer->WritePath(normal);
            writer->WritePath(glow);
            writer->WritePath(grayscale);
            writer->WritePath(environment);
            BSFixedString_dtor(&diffuse);
            BSFixedString_dtor(&normal);
            BSFixedString_dtor(&glow);
            BSFixedString_dtor(&grayscale);
            BSFixedString_dtor(&environment);
        }
        writer->Write(material->bloodEnabled);
        writer->Write(material->effectLightingEnabled);
        writer->Write(material->falloffEnabled);
        writer->Write(material->falloffColorEnabled);
        writer->Write(material->grayscaleToPaletteAlpha);
        writer->Write(material->softEnabled);
        writer->Write(material->emissiveColor.red);
        writer->Write(material->emissiveColor.green);
        writer->Write(material->emissiveColor.blue);
        writer->Write(material->baseColorScale);
        writer->Write(material->falloffStartAngle);
        writer->Write(material->falloffStopAngle);
        writer->Write(material->falloffStartOpacity);
        writer->Write(material->falloffStopOpacity);
        writer->Write(material->lightingInfluence);
        writer->Write(material->envmapMinLOD);
        writer->Write(material->softDepth);
    } else if (shaderType == 8) {
        {
            MaterialPath displacement;
            MaterialPath flow;
            MaterialPath innerLayer;
            MaterialPath glow;
            MaterialPath environment;
            MaterialPath grayscale;
            MaterialPath smoothSpec;
            MaterialPath normal;
            MaterialPath diffuse;
            TextureSet* textures = material->textures;
            RelativePath(displacement, textures->GetPath(8));
            RelativePath(flow, textures->GetPath(5));
            RelativePath(innerLayer, textures->GetPath(6));
            RelativePath(glow, textures->GetPath(2));
            RelativePath(environment, textures->GetPath(4));
            RelativePath(grayscale, textures->GetPath(3));
            RelativePath(smoothSpec, textures->GetPath(7));
            RelativePath(normal, textures->GetPath(1));
            RelativePath(diffuse, textures->GetPath(0));
            MaterialWriter* output = writer;
            output = BSStreamer_BaseT_op_shift_left(output, &diffuse);
            output = BSStreamer_BaseT_op_shift_left(output, &normal);
            output = BSStreamer_BaseT_op_shift_left(output, &smoothSpec);
            output = BSStreamer_BaseT_op_shift_left(output, &grayscale);
            output = BSStreamer_BaseT_op_shift_left(output, &environment);
            output = BSStreamer_BaseT_op_shift_left(output, &glow);
            output = BSStreamer_BaseT_op_shift_left(output, &innerLayer);
            output = BSStreamer_BaseT_op_shift_left(output, &flow);
            output = BSStreamer_BaseT_op_shift_left(output, &displacement);
            BSFixedString_dtor(&diffuse);
            BSFixedString_dtor(&normal);
            BSFixedString_dtor(&smoothSpec);
            BSFixedString_dtor(&grayscale);
            BSFixedString_dtor(&environment);
            BSFixedString_dtor(&glow);
            BSFixedString_dtor(&innerLayer);
            BSFixedString_dtor(&flow);
            BSFixedString_dtor(&displacement);
        }
        *writer << material->enableEditorAlphaRef
                << material->rimLighting
                << material->rimPower
                << material->backLightPower
                << material->subsurfaceLighting
                << material->subsurfaceLightingRolloff
                << material->specularEnabled
                << material->specularColor;
        writer->Write(material->specularMult);
        writer->Write(material->smoothness);
        writer->Write(material->fresnelPower);
        writer->Write(material->wetnessControlSpecScale);
        writer->Write(material->wetnessControlSpecPowerScale);
        writer->Write(material->wetnessControlSpecMin);
        writer->Write(material->wetnessControlEnvMapScale);
        writer->Write(material->wetnessControlFresnelPower);
        writer->Write(material->wetnessControlMetalness);
        if (op_equals(&material->rootMaterialPath, BSShaderDataUtils_DefaultRootMaterialName))
            BSStreamer_BaseT_op_shift_left(writer, BSFixedString_QEmptyString());
        else
            BSStreamer_BaseT_op_shift_left(writer, &material->rootMaterialPath);
        writer->Write(material->anisoLighting);
        writer->Write(material->emittanceEnabled);
        if (material->emittanceEnabled) {
            writer->Write(material->emissiveColor.red);
            writer->Write(material->emissiveColor.green);
            writer->Write(material->emissiveColor.blue);
        }
        *writer << material->emittanceMult
                << material->modelSpaceNormals
                << material->externalEmittance
                << material->backLighting
                << material->receiveShadows
                << material->hideSecret
                << material->castShadows
                << material->dissolveFade
                << material->assumeShadowmask
                << material->glowmap
                << material->environmentMappingWindow
                << material->environmentMappingEye
                << material->hair
                << material->hairTintColor;
        writer->Write(material->tree);
        writer->Write(material->facegen);
        writer->Write(material->skinTint);
        writer->Write(material->tessellate);
        writer->Write(material->displacementTextureBias);
        writer->Write(material->displacementTextureScale);
        writer->Write(material->tessellationPNScale);
        writer->Write(material->tessellationBaseFactor);
        writer->Write(material->tessellationFadeDistance);
        writer->Write(material->grayscalePaletteScale);
        writer->Write(material->skewSpecularAlpha);
    }
    BSFixedString_dtor(&path);
}
}   // namespace f4m_1427c0720

// @f4 0x1427c1fb0
// BSShaderData::LoadFromJSONStream   bsshaderdata.cpp:2416
namespace f4m_1427c1fc0 {
struct TempA_1427c1fc0
{
    char data[0x30];
};

struct TempB_1427c1fc0
{
    char data[0xc0];
};

TempA_1427c1fc0* Json_Value_ctor(TempA_1427c1fc0* self, void* arg) throw();
void Json_Value_dtor(TempA_1427c1fc0* self) throw();
TempB_1427c1fc0* Json_Reader_ctor(TempB_1427c1fc0* self) throw();
void Json_Reader_dtor(TempB_1427c1fc0* self) throw();
bool Json_Reader_parse(TempB_1427c1fc0* b, const char* s, const char* t, TempA_1427c1fc0* a, bool flag) throw();
bool BSShaderData_LoadFromJSON(void* self, TempA_1427c1fc0* a, uint32_t n) throw();

extern char* (*imp_strrchr)(const char*, int);

bool BSShaderData_LoadFromJSONStream(void* self, const char* path, uint32_t n)
{
    bool result = false;
    TempA_1427c1fc0 a;
    Json_Value_ctor(&a, 0);
    TempB_1427c1fc0 b;
    Json_Reader_ctor(&b);
    const char* p = imp_strrchr(path, 0x7d);
    if (p) {
        if (Json_Reader_parse(&b, path, p + 1, &a, result)) {
            result = BSShaderData_LoadFromJSON(self, &a, n);
        }
    }
    Json_Reader_dtor(&b);
    Json_Value_dtor(&a);
    return result;
}
}   // namespace f4m_1427c1fc0

// @f4 0x1427c2070
// BSShaderData::LoadFromJSON   bsshaderdata.cpp:1792
namespace f4m_1427c2080 {
struct JsonValue {
    JsonValue() {}
    JsonValue(const JsonValue& other);
    JsonValue Json_Value_get(const char* key, const JsonValue& fallback) const;
    JsonValue& Json_Value_op_assign(JsonValue value);

    uint64_t payload;
    uint32_t type : 8;
    uint32_t ownsString : 1;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

static_assert(sizeof(JsonValue) == 40, "JSON value layout");
static_assert(offsetof(JsonValue, comments) == 16, "JSON comments offset");
static_assert(offsetof(JsonValue, startOffset) == 24, "JSON start offset");
static_assert(offsetof(JsonValue, endOffset) == 32, "JSON end offset");

struct MaterialColor {
    float red;
    float green;
    float blue;
};

struct StringPoolEntry;
struct MaterialPath {
    StringPoolEntry* entry;
};

struct BSTextureSet;
struct TextureSetDispatch {
    const void* slot0;
    void (*deleteThis)(BSTextureSet*);
    const void* slots2To40[39];
    const char* (*getPath)(const BSTextureSet*, int32_t);
};
static_assert(offsetof(TextureSetDispatch, getPath) == 0x148, "texture path getter");

struct BSTextureSet {
    const TextureSetDispatch* dispatch;
    long referenceCount;

    const char* GetPath(int32_t index) const { return dispatch->getPath(this, index); }
    void Retain() { uint32_t newRefCount = _InterlockedIncrement(&referenceCount); (void)newRefCount; }
    void Release() {
        uint32_t newRefCount = _InterlockedDecrement(&referenceCount);
        if (newRefCount == 0)
            dispatch->deleteThis(this);
    }
};

// src: the concrete constructor initializes ten pooled paths after the base.
struct BSShaderTextureSet : BSTextureSet { MaterialPath paths[10]; };
static_assert(sizeof(BSShaderTextureSet) == 0x60, "shader texture set size");

namespace EffectTexture {
    enum Slot { Base, Grayscale, Environment, Normal, EnvironmentMask };
}
namespace LightingTexture {
    enum Slot { Diffuse, Normal, Glow, Grayscale, Environment, Wrinkles,
                InnerLayer, SmoothSpecular, Displacement };
}

struct Material {
    const void* dispatch;
    bool specularEnabled;
    MaterialColor specularColor;
    float specularMult;
    MaterialColor emissiveColor;
    float baseColorScale;
    float lightingInfluence;
    uint8_t envmapMinLOD;
    float smoothness;
    float fresnelPower;
    float wetnessControlSpecScale;
    float wetnessControlSpecPowerScale;
    float wetnessControlSpecMin;
    float wetnessControlEnvMapScale;
    float wetnessControlFresnelPower;
    float wetnessControlMetalness;
    bool wetnessScreenSpaceReflections;
    MaterialPath rootMaterialPath;
    float alpha;
    float emittanceMult;
    float grayscalePaletteScale;
    bool emittanceEnabled;
    std::aligned_storage<0xb, 1>::type materialState6d;
    bool alphaBlend;
    uint32_t sourceBlend;
    uint32_t destinationBlend;
    bool alphaTest;
    std::aligned_storage<0x7, 1>::type materialState85;
    uint8_t alphaTestReference;
    bool enableEditorAlphaRef;
    std::aligned_storage<0x2, 1>::type materialState8e;
    bool modelSpaceNormals;
    bool decal;
    bool externalEmittance;
    bool hideSecret;
    bool decalNoFade;
    std::aligned_storage<0x1, 1>::type materialState95;
    bool facegen;
    bool skinTint;
    bool hair;
    bool twoSided;
    bool tree;
    bool bloodEnabled;
    std::aligned_storage<0x1, 1>::type materialState9c;
    bool effectLightingEnabled;
    bool castShadows;
    bool receiveShadows;
    bool dissolveFade;
    bool glowmap;
    bool assumeShadowmask;
    bool screenSpaceReflections;
    bool nonOccluder;
    bool skewSpecularAlpha;
    bool tessellate;
    bool backLighting;
    bool subsurfaceLighting;
    bool rimLighting;
    float subsurfaceLightingRolloff;
    float rimPower;
    float backLightPower;
    bool anisoLighting;
    bool zBufferWrite;
    bool zBufferTest;
    bool refraction;
    float refractionPower;
    bool refractionFalloff;
    std::aligned_storage<0xa3, 1>::type materialStatec1;
    float displacementTextureBias;
    float displacementTextureScale;
    float tessellationPNScale;
    float tessellationFadeDistance;
    float tessellationBaseFactor;
    bool tessellationNeedsDominantUVs;
    bool tessellationNeedsCrackFreeNormals;
    bool environmentMapping;
    bool environmentMappingEye;
    bool environmentMappingWindow;
    float environmentMappingMaskScale;
    std::aligned_storage<0xb, 1>::type materialState184;
    bool falloffEnabled;
    bool falloffColorEnabled;
    float falloffStartAngle;
    float falloffStopAngle;
    float falloffStartOpacity;
    float falloffStopOpacity;
    bool softEnabled;
    float softDepth;
    float uOffset;
    float vOffset;
    float uScale;
    float vScale;
    bool grayscaleToPaletteColor;
    bool grayscaleToPaletteAlpha;
    MaterialColor hairTintColor;
    BSTextureSet* textures;
    uint32_t uvTiling;
};

struct MemoryManager;
extern "C" MemoryManager DAT_1438cc980;
extern "C" int32_t DAT_1438cce00;
extern "C" const MaterialColor NiColor_BLACK;
const float degreesToRadians = 0.01745329252f;
extern "C" const char* DAT_1438c4758;
extern "C" const char* DAT_1438c4760;
extern "C" const char* DAT_1438c4768;
extern "C" const char* DAT_1438c4770;
extern "C" const char* DAT_1438c4778;
extern "C" const char* DAT_1438c4780;
extern "C" const char* DAT_1438c4788;
extern "C" const char* DAT_1438c4790;
extern "C" const char* DAT_1438c4b28;
extern "C" const char* DAT_1438c4b30;
extern "C" const char* DAT_1438c4b38;
extern "C" const char* DAT_1438c4b40;
extern "C" const char* DAT_1438c4798;
extern "C" const char* DAT_1438c47a0;
extern "C" const char* DAT_1438c47d8;
extern "C" const char* DAT_1438c47e0;
extern "C" const char* DAT_1438c47e8;
extern "C" const char* DAT_1438c47f0;
extern "C" const char* DAT_1438c4878;
extern "C" const char* DAT_1438c4880;
extern "C" const char* DAT_1438c4898;
extern "C" const char* DAT_1438c4a78;
extern "C" const char* DAT_1438c4a80;
extern "C" const char* DAT_1438c48d0;
extern "C" const char* DAT_1438c48d8;
extern "C" const char* DAT_1438c48e0;
extern "C" const char* DAT_1438c4920;
extern "C" const char* DAT_1438c4928;
extern "C" const char* DAT_1438c4a10;
extern "C" const char* DAT_1438c4978;
extern "C" const char* DAT_1438c4980;
extern "C" const char* DAT_1438c4988;
extern "C" const char* DAT_1438c46f0;
extern "C" const char* DAT_1438c46e0;
extern "C" const char* DAT_1438c46f8;
extern "C" const char* DAT_1438c4998;
extern "C" const char* DAT_1438c49a0;
extern "C" const char* DAT_1438c49a8;
extern "C" const char* DAT_1438c49b0;
extern "C" const char* DAT_1438c4a08;
extern "C" const char* DAT_1438c4a18;
extern "C" const char* DAT_1438c4a20;
extern "C" const char* DAT_1438c4a28;
extern "C" const char* DAT_1438c4a30;
extern "C" const char* DAT_1438c4a38;
extern "C" const char* DAT_1438c4a48;
extern "C" const char* DAT_1438c4a40;
extern "C" const char* DAT_1438c4a50;
extern "C" const char* DAT_1438c4a58;
extern "C" const char* DAT_1438c4a60;
extern "C" const char* DAT_1438c4a68;
extern "C" const char* DAT_1438c46d8;
extern "C" const char* DAT_1438c46e8;
extern "C" const char* DAT_1438c4700;
extern "C" const char* DAT_1438c4708;
extern "C" const char* DAT_1438c4710;
extern "C" const char* DAT_1438c49c0;
extern "C" const char* DAT_1438c47a8;
extern "C" const char* DAT_1438c47b0;
extern "C" const char* DAT_1438c47b8;
extern "C" const char* DAT_1438c47c0;
extern "C" const char* DAT_1438c47c8;
extern "C" const char* DAT_1438c47d0;
extern "C" const char* DAT_1438c47f8;
extern "C" const char* DAT_1438c4800;
extern "C" const char* DAT_1438c4808;
extern "C" const char* DAT_1438c4810;
extern "C" const char* DAT_1438c4818;
extern "C" const char* DAT_1438c4820;
extern "C" const char* DAT_1438c4828;
extern "C" const char* DAT_1438c4830;
extern "C" const char* DAT_1438c4838;
extern "C" const char* DAT_1438c4840;
extern "C" const char* DAT_1438c4848;
extern "C" const char* DAT_1438c4a70;
extern "C" const char* BSShaderDataUtils_DefaultRootMaterialName;
extern "C" const char* DAT_1438c4850;
extern "C" const char* DAT_1438c4858;
extern "C" const char* DAT_1438c4860;
extern "C" const char* DAT_1438c4868;
extern "C" const char* DAT_1438c4870;
extern "C" const char* DAT_1438c4888;
extern "C" const char* DAT_1438c4890;
extern "C" const char* DAT_1438c48a0;
extern "C" const char* DAT_1438c48a8;
extern "C" const char* DAT_1438c48b0;
extern "C" const char* DAT_1438c48b8;
extern "C" const char* DAT_1438c48c0;
extern "C" const char* DAT_1438c48c8;
extern "C" const char* DAT_1438c48e8;
extern "C" const char* DAT_1438c48f0;
extern "C" const char* DAT_1438c48f8;
extern "C" const char* DAT_1438c4900;
extern "C" const char* DAT_1438c4908;
extern "C" const char* DAT_1438c4910;
extern "C" const char* DAT_1438c4918;
extern "C" const char* DAT_1438c4930;
extern "C" const char* DAT_1438c4938;
extern "C" const char* DAT_1438c4940;
extern "C" const char* DAT_1438c4948;
extern "C" const char* DAT_1438c4950;
extern "C" const char* DAT_1438c4958;
extern "C" const char* DAT_1438c4960;
extern "C" const char* DAT_1438c4968;
extern "C" const char* DAT_1438c4970;
extern "C" const char* DAT_1438c49d0;
extern "C" const char* DAT_1438c49d8;
extern "C" const char* DAT_1438c49e0;
extern "C" const char* DAT_1438c49e8;
extern "C" const char* DAT_1438c49f0;
extern "C" const char* DAT_1438c49f8;
extern "C" const char* DAT_1438c4a00;
extern "C" const char* DAT_1438c4b18;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BSShaderTextureSet* BSShaderTextureSet_ctor(void* storage);
void LoadJSONTexture_f(const char* property, int32_t index, JsonValue* properties, BSTextureSet* textures);
void ParseColor_f(const char* text, MaterialColor* color);

JsonValue* Json_Value_ctor(JsonValue* value, int32_t type);
JsonValue* Json_Value_ctor_2(JsonValue* value, bool fallback);
JsonValue* Json_Value_ctor_3(JsonValue* value, int32_t fallback);
JsonValue* Json_Value_ctor_4(JsonValue* value, double fallback);
JsonValue* Json_Value_ctor_5(JsonValue* value, const char* fallback);


JsonValue* Json_Value_op_at(JsonValue* value, const char* key);
void Json_Value_dtor(JsonValue* value);
bool Json_Value_isMember(JsonValue* value, const char* key);
bool Json_Value_asBool(const JsonValue* value);
float Json_Value_asFloat(const JsonValue* value);
uint32_t Json_Value_asInt(const JsonValue* value);
const char* Json_Value_asCString(const JsonValue* value);

MaterialPath* BSFixedString_ctor(MaterialPath* path, const char* text);
MaterialPath* BSFixedString_op_assign_2(MaterialPath* destination, MaterialPath* source);
void BSFixedString_dtor(MaterialPath* path);
uint32_t BSFixedString_QLength(const MaterialPath* path);
void BSFixedString_op_shift_left(MaterialPath* path, const char* text);

inline void BuildFallback(JsonValue& value, bool fallback) { Json_Value_ctor_2(&value, fallback); }
inline void BuildFallback(JsonValue& value, int32_t fallback) { Json_Value_ctor_3(&value, fallback); }
inline void BuildFallback(JsonValue& value, double fallback) { Json_Value_ctor_4(&value, fallback); }
inline void BuildFallback(JsonValue& value, const char* fallback) { Json_Value_ctor_5(&value, fallback); }

template <class T>
inline void ReadMaterialProperty(JsonValue* properties, JsonValue& current, const char* const& key, T fallback)
{
    JsonValue defaultValue;
    BuildFallback(defaultValue, fallback);
    current.Json_Value_op_assign(properties->Json_Value_get(key, defaultValue));
    Json_Value_dtor(&defaultValue);
}

inline bool ReadToggle(JsonValue* properties, JsonValue& current, const char* const& key, bool fallback)
{
    ReadMaterialProperty(properties, current, key, fallback);
    return Json_Value_asBool(&current);
}

inline float ReadFloat(JsonValue* properties, JsonValue& current, const char* const& key, double fallback)
{
    ReadMaterialProperty(properties, current, key, fallback);
    return Json_Value_asFloat(&current);
}

inline uint32_t ReadInteger(JsonValue* properties, JsonValue& current, const char* const& key, int32_t fallback)
{
    ReadMaterialProperty(properties, current, key, fallback);
    return Json_Value_asInt(&current);
}

inline const char* ReadText(JsonValue* properties, JsonValue& current, const char* const& key, const char* fallback)
{
    ReadMaterialProperty(properties, current, key, fallback);
    return Json_Value_asCString(&current);
}

inline bool HasTexture(BSTextureSet* textures, int32_t index)
{
    const char* path = textures->GetPath(index);
    return path && *path;
}

// src: JSON property reads for the lighting and effect material branches.
bool BSShaderData_LoadFromJSON(Material* material, JsonValue* properties, int32_t materialType)
{
    JsonValue empty;
    JsonValue current;
    Json_Value_ctor(&empty, 0);
    Json_Value_ctor(&current, 0);

    if (!material->textures) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(BSShaderTextureSet), 0, false);
        BSTextureSet* textureSet = storage ? BSShaderTextureSet_ctor(storage) : nullptr;
        BSTextureSet* previous = material->textures;
        if (previous != textureSet) {
            if (textureSet)
                textureSet->Retain();
            material->textures = textureSet;
            if (previous)
                previous->Release();
        }
    }

    const bool tileU = ReadToggle(properties, current, DAT_1438c4758, true);
    const bool tileV = ReadToggle(properties, current, DAT_1438c4760, true);
    if (tileU)
        material->uvTiling = (tileV ? 1u : 0u) + 2;
    else
        material->uvTiling = tileV ? 1u : 0u;

    if (Json_Value_isMember(properties, DAT_1438c4768))
        material->uOffset = Json_Value_asFloat(Json_Value_op_at(properties, DAT_1438c4768));
    if (Json_Value_isMember(properties, DAT_1438c4770))
        material->vOffset = Json_Value_asFloat(Json_Value_op_at(properties, DAT_1438c4770));
    if (Json_Value_isMember(properties, DAT_1438c4778))
        material->uScale = Json_Value_asFloat(Json_Value_op_at(properties, DAT_1438c4778));
    if (Json_Value_isMember(properties, DAT_1438c4780))
        material->vScale = Json_Value_asFloat(Json_Value_op_at(properties, DAT_1438c4780));

    material->alpha = ReadFloat(properties, current, DAT_1438c4788, 1.0);
    const char* blendMode = ReadText(properties, current, DAT_1438c4790, DAT_1438c4b28);
    material->alphaBlend = blendMode && *blendMode && _stricmp(blendMode, DAT_1438c4b28) != 0;
    if (_stricmp(blendMode, DAT_1438c4b30) == 0) {
        material->sourceBlend = 6;
        material->destinationBlend = 7;
    } else if (_stricmp(blendMode, DAT_1438c4b38) == 0) {
        material->sourceBlend = 6;
        material->destinationBlend = 0;
    } else if (_stricmp(blendMode, DAT_1438c4b40) == 0) {
        material->sourceBlend = 4;
        material->destinationBlend = 1;
    }

    material->alphaTestReference = static_cast<uint8_t>(ReadInteger(properties, current, DAT_1438c4798, 128));
    material->alphaTest = ReadToggle(properties, current, DAT_1438c47a0, false);
    material->zBufferWrite = ReadToggle(properties, current, DAT_1438c47d8, true);
    material->zBufferTest = ReadToggle(properties, current, DAT_1438c47e0, true);
    material->screenSpaceReflections = ReadToggle(properties, current, DAT_1438c47e8, false);
    material->wetnessScreenSpaceReflections = ReadToggle(properties, current, DAT_1438c47f0, false);
    material->decal = ReadToggle(properties, current, DAT_1438c4878, false);
    material->twoSided = ReadToggle(properties, current, DAT_1438c4880, false);
    material->decalNoFade = ReadToggle(properties, current, DAT_1438c4898, false);
    material->nonOccluder = ReadToggle(properties, current, DAT_1438c4a78, false);
    material->skewSpecularAlpha = ReadToggle(properties, current, DAT_1438c4a80, false);
    material->refraction = ReadToggle(properties, current, DAT_1438c48d0, false);
    material->refractionFalloff = ReadToggle(properties, current, DAT_1438c48d8, false);
    material->refractionPower = ReadFloat(properties, current, DAT_1438c48e0, 0.0);
    material->environmentMapping = ReadToggle(properties, current, DAT_1438c4920, false);
    material->environmentMappingMaskScale = ReadFloat(properties, current, DAT_1438c4928, 1.0);
    material->grayscaleToPaletteColor = ReadToggle(properties, current, DAT_1438c4a10, false);

    if (materialType == 0) {
        material->nonOccluder = material->nonOccluder || !material->zBufferWrite;
        LoadJSONTexture_f(DAT_1438c4978, EffectTexture::Base, properties, material->textures);
        if (Json_Value_isMember(properties, DAT_1438c4980))
            LoadJSONTexture_f(DAT_1438c4980, EffectTexture::Grayscale, properties, material->textures);
        else
            LoadJSONTexture_f(DAT_1438c4988, EffectTexture::Grayscale, properties, material->textures);
        LoadJSONTexture_f(DAT_1438c46f0, EffectTexture::Environment, properties, material->textures);
        if (HasTexture(material->textures, EffectTexture::Environment))
            material->environmentMapping = true;
        LoadJSONTexture_f(DAT_1438c46e0, EffectTexture::Normal, properties, material->textures);
        LoadJSONTexture_f(DAT_1438c46f8, EffectTexture::EnvironmentMask, properties, material->textures);

        material->bloodEnabled = ReadToggle(properties, current, DAT_1438c4998, false);
        material->effectLightingEnabled = ReadToggle(properties, current, DAT_1438c49a0, false);
        material->falloffEnabled = ReadToggle(properties, current, DAT_1438c49a8, false);
        material->falloffColorEnabled = ReadToggle(properties, current, DAT_1438c49b0, false);
        material->grayscaleToPaletteAlpha = ReadToggle(properties, current, DAT_1438c4a08, false);
        material->softEnabled = ReadToggle(properties, current, DAT_1438c4a18, false);
        if (Json_Value_isMember(properties, DAT_1438c4a20))
            ReadMaterialProperty(properties, current, DAT_1438c4a20, "#ffffff");
        else
            ReadMaterialProperty(properties, current, DAT_1438c4a28, "#ffffff");
        ParseColor_f(Json_Value_asCString(&current), &material->emissiveColor);
        material->baseColorScale = ReadFloat(properties, current, DAT_1438c4a30, 1.0);
        material->falloffStartAngle = cosf(ReadFloat(properties, current, DAT_1438c4a38, 0.0) * degreesToRadians);
        material->falloffStopAngle = cosf(ReadFloat(properties, current, DAT_1438c4a48, 0.0) * degreesToRadians);
        material->falloffStartOpacity = ReadFloat(properties, current, DAT_1438c4a40, 0.0);
        material->falloffStopOpacity = ReadFloat(properties, current, DAT_1438c4a50, 0.0);
        material->lightingInfluence = ReadFloat(properties, current, DAT_1438c4a58, 0.0);
        material->envmapMinLOD = static_cast<uint8_t>(ReadInteger(properties, current, DAT_1438c4a60, 0));
        material->softDepth = ReadFloat(properties, current, DAT_1438c4a68, 0.0);
    } else if (materialType == 8) {
        LoadJSONTexture_f(DAT_1438c46d8, LightingTexture::Diffuse, properties, material->textures);
        LoadJSONTexture_f(DAT_1438c46e0, LightingTexture::Normal, properties, material->textures);
        LoadJSONTexture_f(DAT_1438c46e8, LightingTexture::SmoothSpecular, properties, material->textures);
        LoadJSONTexture_f(DAT_1438c4980, LightingTexture::Grayscale, properties, material->textures);
        LoadJSONTexture_f(DAT_1438c46f0, LightingTexture::Environment, properties, material->textures);
        LoadJSONTexture_f(DAT_1438c4700, LightingTexture::Glow, properties, material->textures);
        LoadJSONTexture_f(DAT_1438c4708, LightingTexture::InnerLayer, properties, material->textures);
        LoadJSONTexture_f(DAT_1438c4710, LightingTexture::Wrinkles, properties, material->textures);
        LoadJSONTexture_f(DAT_1438c49c0, LightingTexture::Displacement, properties, material->textures);

        material->enableEditorAlphaRef = ReadToggle(properties, current, DAT_1438c47a8, false);
        material->rimLighting = ReadToggle(properties, current, DAT_1438c47b0, false);
        material->rimPower = ReadFloat(properties, current, DAT_1438c47b8, 2.0);
        material->backLightPower = ReadFloat(properties, current, DAT_1438c47c0, 0.0);
        material->subsurfaceLighting = ReadToggle(properties, current, DAT_1438c47c8, false);
        material->subsurfaceLightingRolloff = ReadFloat(properties, current, DAT_1438c47d0, 0.30000001192092896);
        material->specularEnabled = ReadToggle(properties, current, DAT_1438c47f8, true);
        ParseColor_f(ReadText(properties, current, DAT_1438c4800, "#ffffff"), &material->specularColor);
        material->specularMult = ReadFloat(properties, current, DAT_1438c4808, 80.0);
        material->smoothness = ReadFloat(properties, current, DAT_1438c4810, 1.0);
        material->fresnelPower = ReadFloat(properties, current, DAT_1438c4818, 5.0);
        material->wetnessControlSpecScale = ReadFloat(properties, current, DAT_1438c4820, -1.0);
        material->wetnessControlSpecPowerScale = ReadFloat(properties, current, DAT_1438c4828, -1.0);
        material->wetnessControlSpecMin = ReadFloat(properties, current, DAT_1438c4830, -1.0);
        material->wetnessControlEnvMapScale = ReadFloat(properties, current, DAT_1438c4838, -1.0);
        material->wetnessControlFresnelPower = ReadFloat(properties, current, DAT_1438c4840, -1.0);
        material->wetnessControlMetalness = ReadFloat(properties, current, DAT_1438c4848, -1.0);
        MaterialPath rootPath;
        MaterialPath* loadedPath = BSFixedString_ctor(&rootPath, ReadText(properties, current, DAT_1438c4a70, ""));
        BSFixedString_op_assign_2(&material->rootMaterialPath, loadedPath);
        BSFixedString_dtor(&rootPath);
        if (BSFixedString_QLength(&material->rootMaterialPath) == 0)
            BSFixedString_op_shift_left(&material->rootMaterialPath, BSShaderDataUtils_DefaultRootMaterialName);
        material->anisoLighting = ReadToggle(properties, current, DAT_1438c4850, false);
        material->emittanceEnabled = ReadToggle(properties, current, DAT_1438c4858, false);
        if (material->emittanceEnabled)
            ParseColor_f(ReadText(properties, current, DAT_1438c4860, "#ffffff"), &material->emissiveColor);
        else
            material->emissiveColor = NiColor_BLACK;
        material->emittanceMult = ReadFloat(properties, current, DAT_1438c4868, 1.0);
        material->modelSpaceNormals = ReadToggle(properties, current, DAT_1438c4870, false);
        material->externalEmittance = ReadToggle(properties, current, DAT_1438c4888, false);
        material->backLighting = ReadToggle(properties, current, DAT_1438c4890, false);
        material->receiveShadows = ReadToggle(properties, current, DAT_1438c48a0, false);
        material->hideSecret = ReadToggle(properties, current, DAT_1438c48a8, false);
        material->castShadows = ReadToggle(properties, current, DAT_1438c48b0, false);
        material->dissolveFade = ReadToggle(properties, current, DAT_1438c48b8, false);
        material->assumeShadowmask = ReadToggle(properties, current, DAT_1438c48c0, false);
        ReadMaterialProperty(properties, current, DAT_1438c48c8, false);
        const char* glowTexture = material->textures->GetPath(LightingTexture::Glow);
        material->glowmap = glowTexture && *glowTexture ? Json_Value_asBool(&current) : false;
        ReadMaterialProperty(properties, current, DAT_1438c48e8, "None");
        ReadMaterialProperty(properties, current, DAT_1438c48f0, 1.0);
        ReadMaterialProperty(properties, current, DAT_1438c48f8, 4.0);
        ReadMaterialProperty(properties, current, DAT_1438c4900, 1.0);
        ReadMaterialProperty(properties, current, DAT_1438c4908, 1.0);
        ReadMaterialProperty(properties, current, DAT_1438c4910, 1.0);
        ReadMaterialProperty(properties, current, DAT_1438c4918, 0.0);
        material->environmentMappingWindow = ReadToggle(properties, current, DAT_1438c4930, false);
        material->environmentMappingEye = ReadToggle(properties, current, DAT_1438c4938, false);
        ReadMaterialProperty(properties, current, DAT_1438c4940, true);
        material->hair = ReadToggle(properties, current, DAT_1438c4948, false);
        ParseColor_f(ReadText(properties, current, DAT_1438c4950, "#808080"), &material->hairTintColor);
        material->tree = ReadToggle(properties, current, DAT_1438c4958, false);
        material->facegen = ReadToggle(properties, current, DAT_1438c4960, false);
        material->skinTint = ReadToggle(properties, current, DAT_1438c4968, false);
        material->tessellate = ReadToggle(properties, current, DAT_1438c4970, false);
        material->displacementTextureBias = ReadFloat(properties, current, DAT_1438c49d0, -0.5);
        material->displacementTextureScale = ReadFloat(properties, current, DAT_1438c49d8, 10.0);
        material->tessellationPNScale = ReadFloat(properties, current, DAT_1438c49e0, 1.0);
        material->tessellationBaseFactor = ReadFloat(properties, current, DAT_1438c49e8, 1.0);
        material->tessellationFadeDistance = ReadFloat(properties, current, DAT_1438c49f0, 0.0);
        material->tessellationNeedsDominantUVs = ReadToggle(properties, current, DAT_1438c49f8, false);
        material->tessellationNeedsCrackFreeNormals = ReadToggle(properties, current, DAT_1438c4a00, false);
        if (Json_Value_isMember(properties, DAT_1438c4b18))
            material->grayscalePaletteScale = ReadFloat(properties, current, DAT_1438c4b18, material->grayscalePaletteScale);
        else
            material->grayscalePaletteScale = material->hairTintColor.red;
    }

    Json_Value_dtor(&current);
    Json_Value_dtor(&empty);
    return true;
}
}   // namespace f4m_1427c2080

// @f4 0x1427c43b0
// BSShaderData::SetupAlphaProperty   bsshaderdata.cpp:2439
namespace f4m_1427c43c0 {
struct StateSource
{
    uint8_t m_auUnk000[0x78];
    uint8_t m_bFlag0;     // 0x78
    uint8_t m_auUnk079[0x03];
    uint16_t m_uiBits14;  // 0x7c
    uint16_t m_auUnk07E;  // 0x7e
    uint16_t m_uiBits58;  // 0x80
    uint16_t m_auUnk082;  // 0x82
    uint8_t m_bFlag9;     // 0x84
    uint8_t m_auUnk085[0x07];
    uint8_t m_uiByte2A;   // 0x8c
    uint8_t m_bFlag15;    // 0x8d
};

struct StateTarget
{
    uint8_t m_auUnk000[0x28];
    uint16_t m_uiFlags;   // 0x28
    uint8_t m_uiByte2A;   // 0x2a
};

void BSShaderData_SetupAlphaProperty(StateSource* pSource, StateTarget* pTarget)
{
    if (pTarget == NULL)
        return;
    pTarget->m_uiFlags = (pTarget->m_uiFlags & 0xFFE1) | (pSource->m_uiBits14 << 1);
    pTarget->m_uiFlags = (pTarget->m_uiFlags & 0xFE1F) | (pSource->m_uiBits58 << 5);
    if (pSource->m_bFlag0)
        pTarget->m_uiFlags |= 1;
    else
        pTarget->m_uiFlags &= 0xFFFE;
    if (pSource->m_bFlag9)
        pTarget->m_uiFlags |= 0x200;
    else
        pTarget->m_uiFlags &= 0xFDFF;
    pTarget->m_uiByte2A = pSource->m_uiByte2A;
    if (pSource->m_bFlag15)
        pTarget->m_uiFlags |= 0x8000;
    else
        pTarget->m_uiFlags &= 0x7FFF;
}
}   // namespace f4m_1427c43c0

// @f4 0x1427c4460
// BSShaderData::ApplyMaterials   bsshaderdata.cpp:2609
namespace f4m_1427c4470 {
// src: PC_PDB_2019 static void BSShaderData::ApplyMaterials(NiAVObject*) (bsshaderdata.cpp:2609)
// Loads and applies the material of every geometry under a scene object. The visitor stands in for the original
// lambda: it holds no state (its work is inlined in the walk).

struct WalkVisitor
{
};

namespace BSVisit {
int TraverseScenegraphGeometries(void* object, const WalkVisitor& visitor);
}

struct BSShaderData
{
    static int ApplyMaterials(void* object);
};

int BSShaderData::ApplyMaterials(void* object)
{
    return BSVisit::TraverseScenegraphGeometries(object, WalkVisitor());
}
}   // namespace f4m_1427c4470

// @f4 0x1427c4480
// BSShaderData::LoadAndApplyMaterialData   bsshaderdata.cpp:2454
namespace f4m_1427c4490 {
// src: PC_PDB_2019 static void BSShaderData::LoadAndApplyMaterialData(BSGeometry*) (bsshaderdata.cpp:2454)
// Loads the material named by the geometry's shader property and applies it to the geometry.
extern "C" int BSFixedString_QLength(void* self);
extern "C" int BSShaderData_ctor(void* self);
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSMaterialDB_Demand(void* self, void* a, uint32_t b);
extern "C" void BSShaderData_ApplyMaterialData(void* self, void* a, uint32_t b);
extern "C" void BSShaderData_dtor(void* self);

struct Cls_1427c4490 {
    uint8_t unk00[0x138];
    void* unk138;
};

struct Vtbl_1427c4490 {
    uint8_t unk00[0x1b0];
    int (*fn1b0)(void*);
};

struct BSShaderData {
    static void LoadAndApplyMaterialData(Cls_1427c4490* self);
};

void BSShaderData::LoadAndApplyMaterialData(Cls_1427c4490* self)
{
    if (self == nullptr) {
        return;
    }
    void* rbx = self->unk138;
    if (rbx == nullptr) {
        return;
    }
    if (BSFixedString_QLength(reinterpret_cast<uint8_t*>(rbx) + 0x10) == 0) {
        return;
    }
    Vtbl_1427c4490* vtbl = *reinterpret_cast<Vtbl_1427c4490**>(rbx);
    int v = vtbl->fn1b0(rbx);
    if (v != 8) {
        Vtbl_1427c4490* vtbl2 = *reinterpret_cast<Vtbl_1427c4490**>(rbx);
        if (vtbl2->fn1b0(rbx) != 0) {
            return;
        }
    }
    uint8_t buf[0x1e0];
    BSShaderData_ctor(buf);
    void* p = BSFixedString_QString(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    if (BSMaterialDB_Demand(p, buf, 0) == 0) {
        BSShaderData_ApplyMaterialData(buf, self, 0);
    }
    BSShaderData_dtor(buf);
}
}   // namespace f4m_1427c4490

// @f4 0x1427c4540
// BSShaderData::ApplyMaterialData   bsshaderdata.cpp:2480
namespace f4m_1427c4550 {
class BSEffectShaderProperty;
class BSGeometry;
class BSLightingShaderProperty;
class BSShaderData;
class BSShaderProperty;
class NiAVObject;
class NiAlphaProperty;
void * AllocateDefaultAlignedBytes(unsigned __int64);
class BSEffectShaderProperty {
public:
    void LoadTextures(bool);
};
class BSLightingShaderProperty {
public:
    void MakeValidForRendering(BSGeometry *);
    void LoadTextureSet(unsigned int);
};
class BSShaderData {
public:
    void SetupShaderFlags(BSShaderProperty *, NiAVObject *, bool, bool);
    void SetupDataEffectMaterial(BSEffectShaderProperty *);
    void SetupTexturesLightingShader(BSLightingShaderProperty *);
    void SetupDataLightingShader(BSLightingShaderProperty *);
    void SetupEffectShaderProperty(BSEffectShaderProperty *);
    void SetupAlphaProperty(NiAlphaProperty *) const;
    void ApplyMaterialData(BSGeometry * apTarget, bool abSwap);
};
class BSShaderProperty {
public:
    void SetFlag(unsigned int, bool);
};

uint64_t NiAlphaProperty_ctor(uint8_t *);

// src: PC_PDB_2019 0x1427c4550
void BSShaderData::ApplyMaterialData(BSGeometry * apTarget, bool abSwap)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apTarget;
    uint8_t *v1;
    int64_t *v2;
    uint32_t v3;
    int v4;
    uint8_t *v5;
    uint8_t *v6;
    uint8_t *this_00;
    uint8_t *this_01;

    if (((a1 != (uint8_t *)0x0) && (v1 = *(uint8_t **)(a1 + 0x138), v1 != (uint8_t *)0x0)) && (v3 = ((BSFixedString *)((uint8_t *)(v1 + 0x10)))->QLength(), v3 != 0)) {
        v4 = (*(int (**)(uint8_t *))(*(int64_t *)v1 + 0x1b0))(v1);
        this_00 = (uint8_t *)0x0;
        if (v4 == 8) {
            this_00 = (uint8_t *)v1;
        }
        v4 = (*(int (**)(uint8_t *))(*(int64_t *)v1 + 0x1b0))(v1);
        this_01 = (uint8_t *)0x0;
        if (v4 == 0) {
            this_01 = (uint8_t *)v1;
        }
        if ((this_00 != (uint8_t *)0x0) || (this_01 != (uint8_t *)0x0)) {
            ((BSShaderData *)(self))->SetupShaderFlags((BSShaderProperty *)(v1), (NiAVObject *)((uint8_t *)a1), true, abSwap);
            if (this_00 != (uint8_t *)0x0) {
                ((BSShaderData *)(self))->SetupDataLightingShader((BSLightingShaderProperty *)(this_00));
                ((BSShaderData *)(self))->SetupTexturesLightingShader((BSLightingShaderProperty *)(this_00));
                ((BSLightingShaderProperty *)(this_00))->LoadTextureSet(0);
                v5 = (uint8_t *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)a1 + 0x40))(a1);
                ((BSLightingShaderProperty *)(this_00))->MakeValidForRendering((BSGeometry *)(v5));
                v2 = *(int64_t **)(this_00 + 0x58);
                if ((v2 != (int64_t *)0x0) && (v4 = (*(int (**)(int64_t *))(*v2 + 0x28))(v2), v4 == 1)) {
                    if (self[0xa3] != (uint8_t)0x0) {
                        *(uint8_t *)((int64_t)v2 + 0xd4) = 1;
                    }
                    if (self[0x54] != (uint8_t)0x0) {
                        *(uint8_t *)((int64_t)v2 + 0xd5) = 1;
                    }
                }
            }
            else {
                ((BSShaderData *)(self))->SetupDataEffectMaterial((BSEffectShaderProperty *)(this_01));
                ((BSShaderData *)(self))->SetupEffectShaderProperty((BSEffectShaderProperty *)(this_01));
                ((BSEffectShaderProperty *)(this_01))->LoadTextures(true);
                ((BSShaderProperty *)((uint8_t *)this_01))->SetFlag(0x1d, (*(uint64_t *)(this_01 + 0x30) & 0x4000000000000000) > 0);
            }
            v6 = *(uint8_t **)(a1 + 0x130);
            if ((((self[0x78] != (uint8_t)0x0) && (abSwap)) && (this_00 != (uint8_t *)0x0)) && (self[0x91] == (uint8_t)0x0)) {
                self[0x78] = (uint8_t)0x0;
            }
            if ((self[0x84] == (uint8_t)0x0) && (self[0x78] == (uint8_t)0x0)) {
                if ((v6 != (uint8_t *)0x0) && (((uint8_t)v6[0x28] & 1) == 0)) {
                    (*(void (**)(uint8_t *, uint64_t))(*(int64_t *)a1 + 0x150))(a1,0);
                }
            }
            else {
                if (v6 == (uint8_t *)0x0) {
                    v6 = ((uint8_t *)(AllocateDefaultAlignedBytes(0x30)));
                    if (v6 != (uint8_t *)0x0) {
                        v6 = (uint8_t *)NiAlphaProperty_ctor(v6);
                    }
                    else {
                        v6 = (uint8_t *)0x0;
                    }
                    (*(void (**)(uint8_t *, uint8_t *))(*(int64_t *)a1 + 0x150))(a1,v6);
                }
                ((BSShaderData *)(self))->SetupAlphaProperty((NiAlphaProperty *)(v6));
            }
            (*(void (**)(uint8_t *, uint8_t *))(*(int64_t *)v1 + 0x150))(v1,a1);
        }
    }
    return;
}
}   // namespace f4m_1427c4550

// @f4 0x1427c47f0
// BSShaderData::CopyTemplateData   bsshaderdata.cpp:57
namespace f4m_1427c4800 {
// src: PC_PDB_2019 0x1427c4800

struct TexCoord { float u; float v; };
struct MaterialTextureSet {
    virtual void Destroy();
    virtual void Release();

    void IncRefCount() { _InterlockedIncrement(&referenceCount); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&referenceCount);
        if (newRefCount == 0)
            Release();
    }

    long referenceCount;
};

// Reference-counted pointer to a texture set.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* previous = pointer;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            pointer = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pointer; }

    T* pointer;
};

struct Material {
    uint32_t format;
    uint32_t version;
    bool specularEnabled;
    float specularRed;
    float specularGreen;
    float specularBlue;
    float specularMult;
    float emittanceRed;
    float emittanceGreen;
    float emittanceBlue;
    float fBaseColorScale;
    float fLightingInfluence;
    uint8_t iEnvmapMinLOD;
    float smoothness;
    float fresnelPower;
    float wetnessControlSpecScale;
    float wetnessControlSpecPowerScale;
    float wetnessControlSpecMin;
    float wetnessControlEnvMapScale;
    float wetnessControlFresnelPower;
    float wetnessControlMetalness;
    bool wetnessControlScreenSpaceReflections;
    BSFixedString rootMaterialPath;
    float alpha;
    float emittanceMult;
    float grayscaleToPaletteScale;
    bool emitEnabled;
    BSFixedString materialName;
    bool blending;
    uint32_t sourceBlend;
    uint32_t destinationBlend;
    bool alphaTest;
    uint32_t alphaTestFunction;
    uint8_t alphaTestRef;
    bool enableEditorAlphaRef;
    bool shaderOption08E;
    bool shaderOption08F;
    bool modelSpaceNormals;
    bool decal;
    bool externalEmittance;
    bool hideSecret;
    bool decalNoFade;
    bool shaderOption095;
    bool facegen;
    bool skinTint;
    bool hair;
    bool twoSided;
    bool tree;
    bool bBloodEnabled;
    bool shaderOption09C;
    bool bEffectLightingEnabled;
    bool castShadows;
    bool receiveShadows;
    bool dissolveFade;
    bool glowMap;
    bool assumeShadowmask;
    bool screenSpaceReflections;
    bool nonOccluder;
    bool skewSpecularAlpha;
    bool tessellate;
    bool backLighting;
    bool subsurfaceLighting;
    bool rimLighting;
    float subsurfaceLightingRolloff;
    float rimPower;
    float backLightPower;
    bool anisoLighting;
    bool zBufferWrite;
    bool zBufferTest;
    bool refraction;
    float refractionPower;
    bool refractionFalloff;
    uint8_t stateBeforeCachedShader[0x7f];
    void* cachedShader;
    bool shaderOption148;
    bool shaderOption149;
    bool shaderOption14A;
    float parallaxOcclusionHeightScale;
    float parallaxOcclusionMaxPasses;
    float parallaxLayerThickness;
    float parallaxRefractionScale;
    float parallaxInnerLayerUScale;
    float parallaxInnerLayerVScale;
    float displacementTextureBias;
    float displacementTextureScale;
    float tessellationPNScale;
    float tessellationFadeDistance;
    float tessellationBaseFactor;
    bool tessellationNeedsDominantUVs;
    bool tessellationNeedsCrackFreeNormals;
    bool environmentMapping;
    bool environmentMappingEye;
    bool environmentMappingWindow;
    float environmentMappingMaskScale;
    float shaderParameter184;
    bool shaderOption188;
    bool shaderOption189;
    bool shaderOption18A;
    bool shaderOption18B;
    bool shaderOption18C;
    bool shaderOption18D;
    bool shaderOption18E;
    bool bFalloffEnabled;
    bool bFalloffColorEnabled;
    float fFalloffStartAngle;
    float fFalloffStopAngle;
    float fFalloffStartOpacity;
    float fFalloffStopOpacity;
    bool bSoftEnabled;
    float fSoftDepth;
    TexCoord uvOffset;
    TexCoord uvScale;
    bool grayscaleToPaletteColor;
    bool bGrayscaleToPaletteAlpha;
    float hairTintRed;
    float hairTintGreen;
    float hairTintBlue;
    NiPointer<MaterialTextureSet> textureSet;
    uint32_t tilingMode;

    void BSShaderData_CopyTemplateData(const Material* arRhs);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool aligned);
MaterialTextureSet* BSShaderTextureSet_ctor(void* storage);
void BSShaderTextureSet_CopyTextureFileNames(MaterialTextureSet* target, const MaterialTextureSet* source);
void BSFixedString_op_assign(BSFixedString* target, const BSFixedString* source);

void Material::BSShaderData_CopyTemplateData(const Material* arRhs)
{
    Material* target = this;
    target->version = arRhs->version;
    target->specularEnabled = arRhs->specularEnabled;
    target->specularRed = arRhs->specularRed;
    target->specularGreen = arRhs->specularGreen;
    target->specularBlue = arRhs->specularBlue;
    target->specularMult = arRhs->specularMult;
    target->emittanceRed = arRhs->emittanceRed;
    target->emittanceGreen = arRhs->emittanceGreen;
    target->emittanceBlue = arRhs->emittanceBlue;
    target->fBaseColorScale = arRhs->fBaseColorScale;
    target->fLightingInfluence = arRhs->fLightingInfluence;
    target->iEnvmapMinLOD = arRhs->iEnvmapMinLOD;
    target->smoothness = arRhs->smoothness;
    target->alpha = arRhs->alpha;
    target->emittanceMult = arRhs->emittanceMult;
    target->grayscaleToPaletteScale = arRhs->grayscaleToPaletteScale;
    target->emitEnabled = arRhs->emitEnabled;
    BSFixedString_op_assign(&target->materialName, &arRhs->materialName);
    target->blending = arRhs->blending;
    target->sourceBlend = arRhs->sourceBlend;
    target->destinationBlend = arRhs->destinationBlend;
    target->alphaTest = arRhs->alphaTest;
    target->alphaTestFunction = arRhs->alphaTestFunction;
    target->alphaTestRef = arRhs->alphaTestRef;
    target->enableEditorAlphaRef = arRhs->enableEditorAlphaRef;
    target->shaderOption08E = arRhs->shaderOption08E;
    target->shaderOption08F = arRhs->shaderOption08F;
    target->modelSpaceNormals = arRhs->modelSpaceNormals;
    target->decal = arRhs->decal;
    target->externalEmittance = arRhs->externalEmittance;
    target->hideSecret = arRhs->hideSecret;
    target->decalNoFade = arRhs->decalNoFade;
    target->shaderOption095 = arRhs->shaderOption095;
    target->facegen = arRhs->facegen;
    target->skinTint = arRhs->skinTint;
    target->hair = arRhs->hair;
    target->twoSided = arRhs->twoSided;
    target->tree = arRhs->tree;
    target->bBloodEnabled = arRhs->bBloodEnabled;
    target->shaderOption09C = arRhs->shaderOption09C;
    target->bEffectLightingEnabled = arRhs->bEffectLightingEnabled;
    target->castShadows = arRhs->castShadows;
    target->receiveShadows = arRhs->receiveShadows;
    target->dissolveFade = arRhs->dissolveFade;
    target->glowMap = arRhs->glowMap;
    target->assumeShadowmask = arRhs->assumeShadowmask;
    target->screenSpaceReflections = arRhs->screenSpaceReflections;
    target->nonOccluder = arRhs->nonOccluder;
    target->skewSpecularAlpha = arRhs->skewSpecularAlpha;
    target->tessellate = arRhs->tessellate;
    target->backLighting = arRhs->backLighting;
    target->subsurfaceLighting = arRhs->subsurfaceLighting;
    target->rimLighting = arRhs->rimLighting;
    target->subsurfaceLightingRolloff = arRhs->subsurfaceLightingRolloff;
    target->rimPower = arRhs->rimPower;
    target->backLightPower = arRhs->backLightPower;
    target->anisoLighting = arRhs->anisoLighting;
    target->zBufferWrite = arRhs->zBufferWrite;
    target->zBufferTest = arRhs->zBufferTest;
    target->refraction = arRhs->refraction;
    target->refractionPower = arRhs->refractionPower;
    target->refractionFalloff = arRhs->refractionFalloff;
    target->cachedShader = 0;
    target->shaderOption148 = arRhs->shaderOption148;
    target->shaderOption149 = arRhs->shaderOption149;
    target->shaderOption14A = arRhs->shaderOption14A;
    target->parallaxOcclusionHeightScale = arRhs->parallaxOcclusionHeightScale;
    target->parallaxOcclusionMaxPasses = arRhs->parallaxOcclusionMaxPasses;
    target->parallaxLayerThickness = arRhs->parallaxLayerThickness;
    target->parallaxRefractionScale = arRhs->parallaxRefractionScale;
    target->parallaxInnerLayerUScale = arRhs->parallaxInnerLayerUScale;
    target->parallaxInnerLayerVScale = arRhs->parallaxInnerLayerVScale;
    target->environmentMapping = arRhs->environmentMapping;
    target->environmentMappingEye = arRhs->environmentMappingEye;
    target->environmentMappingWindow = arRhs->environmentMappingWindow;
    target->environmentMappingMaskScale = arRhs->environmentMappingMaskScale;
    target->shaderParameter184 = arRhs->shaderParameter184;
    target->shaderOption188 = arRhs->shaderOption188;
    target->shaderOption189 = arRhs->shaderOption189;
    target->shaderOption18A = arRhs->shaderOption18A;
    target->shaderOption18B = arRhs->shaderOption18B;
    target->shaderOption18C = arRhs->shaderOption18C;
    target->shaderOption18D = arRhs->shaderOption18D;
    target->shaderOption18E = arRhs->shaderOption18E;
    target->bFalloffEnabled = arRhs->bFalloffEnabled;
    target->bFalloffColorEnabled = arRhs->bFalloffColorEnabled;
    target->fFalloffStartAngle = arRhs->fFalloffStartAngle;
    target->fFalloffStopAngle = arRhs->fFalloffStopAngle;
    target->fFalloffStartOpacity = arRhs->fFalloffStartOpacity;
    target->fFalloffStopOpacity = arRhs->fFalloffStopOpacity;
    target->bSoftEnabled = arRhs->bSoftEnabled;
    target->fSoftDepth = arRhs->fSoftDepth;
    target->uvOffset = arRhs->uvOffset;
    target->uvScale = arRhs->uvScale;
    target->grayscaleToPaletteColor = arRhs->grayscaleToPaletteColor;
    target->bGrayscaleToPaletteAlpha = arRhs->bGrayscaleToPaletteAlpha;
    target->hairTintRed = arRhs->hairTintRed;
    target->hairTintGreen = arRhs->hairTintGreen;
    target->hairTintBlue = arRhs->hairTintBlue;
    target->tilingMode = arRhs->tilingMode;
    target->fresnelPower = arRhs->fresnelPower;
    target->wetnessControlSpecScale = arRhs->wetnessControlSpecScale;
    target->wetnessControlSpecPowerScale = arRhs->wetnessControlSpecPowerScale;
    target->wetnessControlSpecMin = arRhs->wetnessControlSpecMin;
    target->wetnessControlEnvMapScale = arRhs->wetnessControlEnvMapScale;
    target->wetnessControlFresnelPower = arRhs->wetnessControlFresnelPower;
    target->wetnessControlMetalness = arRhs->wetnessControlMetalness;
    target->wetnessControlScreenSpaceReflections = arRhs->wetnessControlScreenSpaceReflections;
    BSFixedString_op_assign(&target->rootMaterialPath, &arRhs->rootMaterialPath);

    if (arRhs->textureSet) {
        if (!target->textureSet) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x60, 0, false);
            target->textureSet = memory ? BSShaderTextureSet_ctor(memory) : 0;
        }
        BSShaderTextureSet_CopyTextureFileNames(target->textureSet, arRhs->textureSet);
    }
}
}   // namespace f4m_1427c4800

// @f4 0x1427c4d90
// `anonymous namespace'::ParseColorHelper   bsshaderdata.cpp:777
namespace f4m_1427c4da0 {
extern float DAT_142c5b73c;

float ParseColorHelper_f(const uint8_t* text)
{
    uint8_t high = text[1];
    if ((uint8_t)(high - 'A') <= 5)
        high = (uint8_t)(high + 0xC9);
    else if ((uint8_t)(high - 'a') <= 5)
        high = (uint8_t)(high + 0xA9);
    else
        high = (uint8_t)(high + 0xD0);

    uint8_t low = text[0];
    if ((uint8_t)(low - 'A') <= 5)
        low = (uint8_t)(low + 0xC9);
    else if ((uint8_t)(low - 'a') <= 5)
        low = (uint8_t)(low + 0xA9);
    else
        low = (uint8_t)(low + 0xD0);

    int value = ((int8_t)low << 4) + (int8_t)high;
    return (float)value * DAT_142c5b73c;
}
}   // namespace f4m_1427c4da0

// @f4 0x1427c4df0
// `anonymous namespace'::ParseColor   bsshaderdata.cpp:788
namespace f4m_1427c4e00 {
// src: RTTI
class NiColor
{
public:
    float r;
    float g;
    float b;
};

extern NiColor NiColor_WHITE; // white
extern NiColor NiColor_BLACK; // black

float ParseColorHelper_f(const char* text); // reads one two-digit hex channel as 0..1

// Parses a colour written as "fff", "000" or six hex digits, with an optional leading '#'.
void ParseColor_f(const char* text, NiColor* color)
{
    if (*text == '#')
    {
        ++text;
    }
    if (!_stricmp(text, "fff"))
    {
        *color = NiColor_WHITE;
    }
    else if (!_stricmp(text, "000"))
    {
        *color = NiColor_BLACK;
    }
    else
    {
        color->r = ParseColorHelper_f(text);
        color->g = ParseColorHelper_f(text + 2);
        color->b = ParseColorHelper_f(text + 4);
    }
}
}   // namespace f4m_1427c4e00

// @f4 0x1427c4fb0
// BSShader_Util::BSShader_MetaData   bsshaderdata.cpp:1017
namespace f4m_1427c4fc0 {
struct JsonValue {
    uint64_t payload;
    uint32_t typeAndFlags;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

extern const char* DAT_1438c4a88;
extern const char* DAT_1438c4758;
extern const char* DAT_1438c4760;
extern const char* DAT_1438c4768;
extern const char* DAT_1438c4770;
extern const char* DAT_1438c4778;
extern const char* DAT_1438c4780;
extern const char* DAT_1438c4a90;
extern const char* DAT_1438c4788;
extern const char* const DAT_1467218d0[];
extern const char* DAT_1438c4790;
extern const char* DAT_1438c4798;
extern const char* DAT_1438c47a0;
extern const char* DAT_1438c4ab0;
extern const char* DAT_1438c47d8;
extern const char* DAT_1438c47e0;
extern const char* DAT_1438c47e8;
extern const char* DAT_1438c4878;
extern const char* DAT_1438c4880;
extern const char* DAT_1438c4898;
extern const char* DAT_1438c4a78;
extern const char* DAT_1438c4ac8;
extern const char* DAT_1438c48d0;
extern const char* DAT_1438c48d8;
extern const char* DAT_1438c48e0;
extern const char* DAT_1438c4ad8;
extern const char* DAT_1438c4920;
extern const char* DAT_1438c4928;
extern const char* DAT_1438c46f0;
extern const char* DAT_1438c4b20;
extern const char* DAT_1438c4a10;

void BSShader_Util_BSShader_MetaData(JsonValue* schema);
JsonValue* Json_Value_ctor(JsonValue* value, int32_t type);
JsonValue* Json_Value_ctor_6(JsonValue* destination, const JsonValue* value);
JsonValue* Json_Value_op_at(JsonValue* value, const char* key);
JsonValue* Json_Value_op_assign(JsonValue* destination, JsonValue* value);
void Json_Value_clear(JsonValue* value);
void Json_Value_dtor(JsonValue* value);

JsonValue* BGSJSONUtil_CreateFilenameType(JsonValue* property, const char* extension);
JsonValue* BGSJSONUtil_CreateBoolType(JsonValue* property);
JsonValue* BGSJSONUtil_CreateFloatType(JsonValue* property);
JsonValue* BGSJSONUtil_CreateColorType(JsonValue* property);
JsonValue* BGSJSONUtil_CreateRangedUnsignedType(JsonValue* property, int32_t minimum, int32_t maximum, int32_t step);
JsonValue* BGSJSONUtil_CreateRangedType(JsonValue* property, float minimum, float maximum, int32_t precision);
JsonValue* BGSJSONUtil_AddSpinnerData(JsonValue* property, float minimum, float maximum, float step, int32_t precision);
JsonValue* BGSJSONUtil_CreateEnumeratedType(JsonValue* property, const char* const* choices, uint32_t count);
JsonValue* BGSJSONUtil_AttachHelpData(JsonValue* property, const char* label, const char* description);
JsonValue* BGSJSONUtil_AddGroup(JsonValue* property, const char* section);

inline void PublishProperty(JsonValue* schema, JsonValue& property, JsonValue& copy,
                            const char* const& key, const JsonValue* configuredProperty)
{
    JsonValue* value = Json_Value_ctor_6(&copy, configuredProperty);
    Json_Value_op_assign(Json_Value_op_at(schema, key), value);
    Json_Value_clear(&property);
}

void BSShader_Util_BSShader_MetaData(JsonValue* schema)
{
    JsonValue property;
    JsonValue copy;
    Json_Value_ctor(&property, 0);

    PublishProperty(schema, property, copy, DAT_1438c4758,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Tile U", "Whether to tile the U coordinate"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4760,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Tile V", "Whether to tile the V coordinate"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4768,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFloatType(&property),
            "U offset", "U offset"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4770,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFloatType(&property),
            "V offset", "V offset"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4778,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFloatType(&property),
            "U scale", "U scale"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4780,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFloatType(&property),
            "V scale", "V scale"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4788,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFloatType(&property),
            "Alpha Value", "Alpha value"), DAT_1438c4a90));

    PublishProperty(schema, property, copy, DAT_1438c4790,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateEnumeratedType(&property, DAT_1467218d0, 4),
            "Blend Mode", "Alpha blend mode"), DAT_1438c4a90));

    PublishProperty(schema, property, copy, DAT_1438c4798,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateRangedUnsignedType(&property, 0, 255, 3),
            "Alpha Test Ref", "Alpha test reference value"), DAT_1438c4a90));

    PublishProperty(schema, property, copy, DAT_1438c47a0,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Alpha Testing", "Whether to test alpha"), DAT_1438c4a90));

    PublishProperty(schema, property, copy, DAT_1438c47d8,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Z Write", "Whether Z Write is enabled"), DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c47e0,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Z Test", "Whether Z Test is enabled"), DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c47e8,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Screen Space Reflections", "Whether Screen Space Reflections are used"), DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4878,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Decal", "Whether this is a decal"), DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4880,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Two Sided", "Whether this is a two sided material"), DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4898,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Decal No Fade", "Decal no fade"), DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4a78,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Non-occluder", "Whether this material is a nonoccluder"), DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c48d0,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Refraction", "Whether refraction is enabled"), DAT_1438c4ac8));

    PublishProperty(schema, property, copy, DAT_1438c48d8,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Refraction Falloff", "Whether refraction falloff is enabled"), DAT_1438c4ac8));

    PublishProperty(schema, property, copy, DAT_1438c48e0,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.001f, 3),
            "Power", "Refraction power"), DAT_1438c4ac8));

    PublishProperty(schema, property, copy, DAT_1438c4920,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Environment Mapping", "Whether environment mapping is enabled"), DAT_1438c4ad8));

    PublishProperty(schema, property, copy, DAT_1438c4928,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 10.0f, 3), 0.0f, 10.0f, 0.0099999998f, 2),
            "Mask Scale", "Environment mapping mask scale"), DAT_1438c4ad8));

    PublishProperty(schema, property, copy, DAT_1438c46f0,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
            "Envmap", "Path to the environment map texture"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4a10,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Color", "Grayscale to palette color"), DAT_1438c4b20));

    Json_Value_dtor(&property);
}
}   // namespace f4m_1427c4fc0

// @f4 0x1427c5980
// BSShader_Util::BSEffectShader_MetaData   bsshaderdata.cpp:1104
namespace f4m_1427c5990 {
struct JsonValue {
    uint64_t payload;
    uint32_t typeAndFlags;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

extern const char* DAT_1438c4af0;
extern const char* DAT_1438c4998;
extern const char* DAT_1438c4a88;
extern const char* DAT_1438c4978;
extern const char* DAT_1438c4980;
extern const char* DAT_1438c46f8;
extern const char* DAT_1438c46e0;
extern const char* DAT_1438c4b00;
extern const char* DAT_1438c49a0;
extern const char* DAT_1438c4a58;
extern const char* DAT_1438c4b08;
extern const char* DAT_1438c49a8;
extern const char* DAT_1438c49b0;
extern const char* DAT_1438c4a38;
extern const char* DAT_1438c4a40;
extern const char* DAT_1438c4a48;
extern const char* DAT_1438c4a50;
extern const char* DAT_1438c4b20;
extern const char* DAT_1438c4a08;
extern const char* DAT_1438c4b10;
extern const char* DAT_1438c4a18;
extern const char* DAT_1438c4a68;
extern const char* DAT_1438c4af8;
extern const char* DAT_1438c4a20;
extern const char* DAT_1438c4a30;
extern const char* DAT_1438c4ad8;
extern const char* DAT_1438c4a60;

void BSShader_Util_BSShader_MetaData(JsonValue* schema);
JsonValue* Json_Value_ctor(JsonValue* value, int32_t type);
JsonValue* Json_Value_ctor_6(JsonValue* destination, const JsonValue* value);
JsonValue* Json_Value_op_at(JsonValue* value, const char* key);
JsonValue* Json_Value_op_assign(JsonValue* destination, JsonValue* value);
void Json_Value_clear(JsonValue* value);
void Json_Value_dtor(JsonValue* value);

JsonValue* BGSJSONUtil_CreateFilenameType(JsonValue* property, const char* extension);
JsonValue* BGSJSONUtil_CreateBoolType(JsonValue* property);
JsonValue* BGSJSONUtil_CreateFloatType(JsonValue* property);
JsonValue* BGSJSONUtil_CreateColorType(JsonValue* property);
JsonValue* BGSJSONUtil_CreateRangedUnsignedType(JsonValue* property, int32_t minimum, int32_t maximum, int32_t step);
JsonValue* BGSJSONUtil_CreateRangedType(JsonValue* property, float minimum, float maximum, int32_t precision);
JsonValue* BGSJSONUtil_AddSpinnerData(JsonValue* property, float minimum, float maximum, float step, int32_t precision);
JsonValue* BGSJSONUtil_CreateEnumeratedType(JsonValue* property, const char* const* choices, uint32_t count);
JsonValue* BGSJSONUtil_AttachHelpData(JsonValue* property, const char* label, const char* description);
JsonValue* BGSJSONUtil_AddGroup(JsonValue* property, const char* section);

inline void PublishProperty(JsonValue* schema, JsonValue& property, JsonValue& copy,
                            const char* const& key, const JsonValue* configuredProperty)
{
    JsonValue* value = Json_Value_ctor_6(&copy, configuredProperty);
    Json_Value_op_assign(Json_Value_op_at(schema, key), value);
    Json_Value_clear(&property);
}

void BSShader_Util_BSEffectShader_MetaData(JsonValue* schema)
{
    BSShader_Util_BSShader_MetaData(schema);
    JsonValue property;
    JsonValue copy;
    Json_Value_ctor(&property, 0);

    PublishProperty(schema, property, copy, DAT_1438c4998,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Enable", "Whether blood is enabled"), DAT_1438c4af0));

    PublishProperty(schema, property, copy, DAT_1438c4978,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
            "Base Texture", "Path to the base texture"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4980,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
            "Palette", "Path to the palette texture"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c46f8,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
            "Envmap Mask", "Path to the environment map mask texture"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c46e0,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
            "Normal", "Path to the normal texture"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c49a0,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Enable", "Whether effect lighting is enabled"), DAT_1438c4b00));

    PublishProperty(schema, property, copy, DAT_1438c4a58,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.01f, 2),
            "Influence", "Material lighting influence"), DAT_1438c4b00));

    PublishProperty(schema, property, copy, DAT_1438c49a8,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Alpha", "Whether falloff settings drive alpha"), DAT_1438c4b08));

    PublishProperty(schema, property, copy, DAT_1438c49b0,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Color", "Whether falloff settings drive color"), DAT_1438c4b08));

    PublishProperty(schema, property, copy, DAT_1438c4a38,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 1.0f, 3), 0.0f, 360.0f, 0.1f, 2),
            "Start Angle", "Falloff start angle"), DAT_1438c4b08));

    PublishProperty(schema, property, copy, DAT_1438c4a40,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.01f, 2),
            "Start Opacity", "Falloff start opacity"), DAT_1438c4b08));

    PublishProperty(schema, property, copy, DAT_1438c4a48,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 1.0f, 3), 0.0f, 360.0f, 0.1f, 2),
            "Stop Angle", "Falloff stop angle"), DAT_1438c4b08));

    PublishProperty(schema, property, copy, DAT_1438c4a50,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.01f, 2),
            "Stop Opacity", "Falloff stop opacity"), DAT_1438c4b08));

    PublishProperty(schema, property, copy, DAT_1438c4a08,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Alpha", "Grayscale to palette alpha"), DAT_1438c4b20));

    PublishProperty(schema, property, copy, DAT_1438c4a18,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Soft", "Whether softness is enabled"), DAT_1438c4b10));

    PublishProperty(schema, property, copy, DAT_1438c4a68,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 9999.0f, 3), 0.0f, 9999.0f, 1.0f, 1),
            "Depth", "Material softness depth"), DAT_1438c4b10));

    PublishProperty(schema, property, copy, DAT_1438c4a20,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateColorType(&property),
            "Base Color", "Base color for material"), DAT_1438c4af8));

    PublishProperty(schema, property, copy, DAT_1438c4a30,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 360.0f, 3), 0.0f, 360.0f, 0.01f, 2),
            "Color Scale", "Base color scale for material"), DAT_1438c4af8));

    PublishProperty(schema, property, copy, DAT_1438c4a60,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 16.0f, 3), 0.0f, 16.0f, 1.0f, 1),
            "Min LOD", "Min LOD"), DAT_1438c4ad8));

    Json_Value_dtor(&property);
}
}   // namespace f4m_1427c5990

// @f4 0x1427c62a0
// BSShader_Util::BSLightingShader_MetaData   bsshaderdata.cpp:1209
namespace f4m_1427c62b0 {
struct JsonValue {
    uint64_t payload;
    uint32_t typeAndFlags;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

extern const char* DAT_1438c4a88;
extern const char* DAT_1438c46d8;
extern const char* DAT_1438c46e0;
extern const char* DAT_1438c4980;
extern const char* DAT_1438c46e8;
extern const char* DAT_1438c4700;
extern const char* DAT_1438c4708;
extern const char* DAT_1438c4710;
extern const char* DAT_1438c4a90;
extern const char* DAT_1438c47a8;
extern const char* DAT_1438c4a98;
extern const char* DAT_1438c47b0;
extern const char* DAT_1438c47b8;
extern const char* DAT_1438c4aa0;
extern const char* DAT_1438c4890;
extern const char* DAT_1438c47c0;
extern const char* DAT_1438c4aa8;
extern const char* DAT_1438c47c8;
extern const char* DAT_1438c47d0;
extern const char* DAT_1438c4ab8;
extern const char* DAT_1438c47f8;
extern const char* DAT_1438c4800;
extern const char* DAT_1438c4808;
extern const char* DAT_1438c4810;
extern const char* DAT_1438c4818;
extern const char* DAT_1438c4820;
extern const char* DAT_1438c4828;
extern const char* DAT_1438c4830;
extern const char* DAT_1438c4838;
extern const char* DAT_1438c4840;
extern const char* DAT_1438c4848;
extern const char* DAT_1438c4a70;
extern const char* DAT_1438c4850;
extern const char* DAT_1438c4ac0;
extern const char* DAT_1438c4858;
extern const char* DAT_1438c4860;
extern const char* DAT_1438c4868;
extern const char* DAT_1438c4ab0;
extern const char* DAT_1438c4870;
extern const char* DAT_1438c4888;
extern const char* DAT_1438c48a8;
extern const char* DAT_1438c48b0;
extern const char* DAT_1438c48b8;
extern const char* DAT_1438c4ae8;
extern const char* DAT_1438c48c8;
extern const char* DAT_1438c4ad0;
extern const char* DAT_1438c48e8;
extern const char* DAT_1438c48f0;
extern const char* DAT_1438c48f8;
extern const char* DAT_1438c4900;
extern const char* DAT_1438c4908;
extern const char* DAT_1438c4910;
extern const char* DAT_1438c4918;
extern const char* DAT_1438c4ad8;
extern const char* DAT_1438c4930;
extern const char* DAT_1438c4938;
extern const char* DAT_1438c4940;
extern const char* DAT_1438c4ae0;
extern const char* DAT_1438c4948;
extern const char* DAT_1438c4950;
extern const char* DAT_1438c4958;
extern const char* DAT_1438c4960;
extern const char* DAT_1438c4968;
extern const char* DAT_1438c4970;
extern const char* DAT_1438c4b20;
extern const char* DAT_1438c4b18;
extern const char* DAT_1438c49e0;
extern const char* DAT_1438c49f0;
extern const char* DAT_1438c49d0;
extern const char* DAT_1438c49d8;
extern const char* DAT_1438c49f8;
extern const char* DAT_1438c4a00;
extern const char* const DAT_1438c4b48[];

void BSShader_Util_BSShader_MetaData(JsonValue* schema);
JsonValue* Json_Value_ctor(JsonValue* value, int32_t type);
JsonValue* Json_Value_ctor_6(JsonValue* destination, const JsonValue* value);
JsonValue* Json_Value_op_at(JsonValue* value, const char* key);
JsonValue* Json_Value_op_assign(JsonValue* destination, JsonValue* value);
void Json_Value_clear(JsonValue* value);
void Json_Value_dtor(JsonValue* value);

JsonValue* BGSJSONUtil_CreateFilenameType(JsonValue* property, const char* extension);
JsonValue* BGSJSONUtil_CreateBoolType(JsonValue* property);
JsonValue* BGSJSONUtil_CreateFloatType(JsonValue* property);
JsonValue* BGSJSONUtil_CreateColorType(JsonValue* property);
JsonValue* BGSJSONUtil_CreateRangedUnsignedType(JsonValue* property, int32_t minimum, int32_t maximum, int32_t step);
JsonValue* BGSJSONUtil_CreateRangedType(JsonValue* property, float minimum, float maximum, int32_t precision);
JsonValue* BGSJSONUtil_AddSpinnerData(JsonValue* property, float minimum, float maximum, float step, int32_t precision);
JsonValue* BGSJSONUtil_CreateEnumeratedType(JsonValue* property, const char* const* choices, uint32_t count);
JsonValue* BGSJSONUtil_AttachHelpData(JsonValue* property, const char* label, const char* description);
JsonValue* BGSJSONUtil_AddGroup(JsonValue* property, const char* section);

inline void PublishProperty(JsonValue* schema, JsonValue& property, JsonValue& copy,
                            const char* const& key, const JsonValue* configuredProperty)
{
    JsonValue* value = Json_Value_ctor_6(&copy, configuredProperty);
    Json_Value_op_assign(Json_Value_op_at(schema, key), value);
    Json_Value_clear(&property);
}

void BSShader_Util_BSLightingShader_MetaData(JsonValue* schema)
{
    BSShader_Util_BSShader_MetaData(schema);
    JsonValue property;
    JsonValue copy;
    Json_Value_ctor(&property, 0);

    PublishProperty(schema, property, copy, DAT_1438c46d8,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
                "Diffuse", "Path to the diffuse texture"),
            DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c46e0,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
                "Normal", "Path to the normal texture"),
            DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4980,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
                "Palette", "Path to the palette texture"),
            DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c46e8,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
                "Smoothness/Specular mask", "Path to the smoothness mask/specular mask texture"),
            DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4700,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
                "Glow", "Path to the glow or other specialty texture"),
            DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4708,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
                "InnerLayer", "Path to the inner layer texture"),
            DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4710,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
                "Wrinkles", "Path to the wrinkles texture"),
            DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c47a8,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Editor Alpha Test Ref", "Whether to enable editor alpha test ref"),
            DAT_1438c4a90));

    PublishProperty(schema, property, copy, DAT_1438c47b0,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Rim Lighting", "Whether or not rim lighting is enabled"),
            DAT_1438c4a98));

    PublishProperty(schema, property, copy, DAT_1438c47b8,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateFloatType(&property), 0.1f, 1e+01f, 0.1f, 1),
                "Power", "Rim lighting power"),
            DAT_1438c4a98));

    PublishProperty(schema, property, copy, DAT_1438c4890,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Back lighting", "Back lighting"),
            DAT_1438c4aa0));

    PublishProperty(schema, property, copy, DAT_1438c47c0,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateFloatType(&property), 0.0f, 1e+03f, 0.01f, 2),
                "Power", "Back lighting power"),
            DAT_1438c4aa0));

    PublishProperty(schema, property, copy, DAT_1438c47c8,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Subsurface Lighting", "Whether or not subsurface lighting is enabled"),
            DAT_1438c4aa8));

    PublishProperty(schema, property, copy, DAT_1438c47d0,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateFloatType(&property), 0.0f, 1e+01f, 0.1f, 1),
                "Rolloff", "Subsurface lighting rolloff"),
            DAT_1438c4aa8));

    PublishProperty(schema, property, copy, DAT_1438c47f8,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Specular", "Whether Specular is enabled"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4800,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateColorType(&property),
                "Specular color", "Specular color"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4808,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 255.0f, 3), 0.0f, 1e+01f, 0.01f, 2),
                "Specular Scale", "Specular Scale"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4810,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Smoothness", "Smoothness scale"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4818,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Fresnel Power", "Base Fresnel Power"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4820,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Spec Scale", "World Wetness Control Parms"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4828,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Spec Power Scale", "World Wetness Control Parms"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4830,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Spec Min Scale", "World Wetness Control Parms"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4838,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Env Map Scale", "World Wetness Control Parms"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4840,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Fresnel Power", "World Wetness Control Parms"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4848,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Metalness", "World Wetness Control Parms"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4a70,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "bgsm"),
                "RootMaterialPath", "Path to the root bgsm file"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4850,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Anisotropic lighting", "Whether anisotropic lighting is enabled"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4858,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Emit", "Whether emittance is enabled"),
            DAT_1438c4ac0));

    PublishProperty(schema, property, copy, DAT_1438c4860,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateColorType(&property),
                "Color", "Emittance is color"),
            DAT_1438c4ac0));

    PublishProperty(schema, property, copy, DAT_1438c4868,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 1e+01f, 3), 0.0f, 1e+01f, 0.1f, 1),
                "Scale", "Emittance scale"),
            DAT_1438c4ac0));

    PublishProperty(schema, property, copy, DAT_1438c4870,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Model Space Normals", "Whether model space normals are enabled"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4888,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "External emittance", "External emittance"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c48a8,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Hide Secret", "Hide secret... yeah, no clue"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c48b0,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Cast Shadows", "Whether this casts shadows"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c48b8,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Dissolve Fade", "Dissolve Fade"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c48c8,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Apply Glowmap to Emit", "Apply glowmap to emittance"),
            DAT_1438c4ae8));

    PublishProperty(schema, property, copy, DAT_1438c48e8,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateEnumeratedType(&property, DAT_1438c4b48, 4),
                "Type", "Type of parallax"),
            DAT_1438c4ad0));

    PublishProperty(schema, property, copy, DAT_1438c48f0,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 1e+01f, 3), 0.0f, 1e+01f, 0.1f, 1),
                "Height Scale", "Parallax occlusion height scale"),
            DAT_1438c4ad0));

    PublishProperty(schema, property, copy, DAT_1438c48f8,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedUnsignedType(&property, 1, 320, 3), 1.0f, 3.2e+02f, 1.0f, 0),
                "Num Steps", "Parallax occlusion max pases"),
            DAT_1438c4ad0));

    PublishProperty(schema, property, copy, DAT_1438c4900,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, -1e+02f, 1e+02f, 3), -1e+02f, 1e+02f, 0.1f, 1),
                "Inner Layer U Scale", "Parallax inner layer U scale"),
            DAT_1438c4ad0));

    PublishProperty(schema, property, copy, DAT_1438c4908,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, -1e+02f, 1e+02f, 3), -1e+02f, 1e+02f, 0.1f, 1),
                "Inner Layer V Scale", "Parallax inner layer V scale"),
            DAT_1438c4ad0));

    PublishProperty(schema, property, copy, DAT_1438c4910,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Refraction Scale", "Parallax inner refraction scale"),
            DAT_1438c4ad0));

    PublishProperty(schema, property, copy, DAT_1438c4918,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 5.0f, 5e+02f, 3), 5.0f, 5e+02f, 0.1f, 1),
                "Layer Thickness", "Parallax layer thickness"),
            DAT_1438c4ad0));

    PublishProperty(schema, property, copy, DAT_1438c4930,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Window", "Window environment mapping"),
            DAT_1438c4ad8));

    PublishProperty(schema, property, copy, DAT_1438c4938,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Eye", "Eye environment mapping"),
            DAT_1438c4ad8));

    PublishProperty(schema, property, copy, DAT_1438c4940,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Light Fade", "Environment mapping light fade"),
            DAT_1438c4ad8));

    PublishProperty(schema, property, copy, DAT_1438c4948,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Hair", "Whether or not hair is enabled"),
            DAT_1438c4ae0));

    PublishProperty(schema, property, copy, DAT_1438c4950,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateColorType(&property),
                "Hair Tint", "Hair tint color"),
            DAT_1438c4ae0));

    PublishProperty(schema, property, copy, DAT_1438c4958,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Enable Tree", "Whether or not tree is enabled"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4960,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Enable Facegen", "Whether or not facegen is enabled"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4968,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Skin Tint", "Whether or not this is a skin tint material"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4970,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Tessellate", "Whether or not this object should be tessellated"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4b18,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 3.6e+02f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Scale", "Grayscale to palette scale"),
            DAT_1438c4b20));

    PublishProperty(schema, property, copy, DAT_1438c49e0,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.01f, 1),
                "PN Triangles Scale", "0 ==  flat tessellation, 1 == full PN Triangles."),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c49f0,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.01f, 1e+06f, 3), 0.01f, 1e+06f, 1.0f, 1),
                "Distance(m) at which Tessellation starts to fade in", "## is distance in meters"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c49d0,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, -1.0f, 1.0f, 3), -1.0f, 1.0f, 0.01f, 1),
                "Displacement Texture  Bias", "Value to add to the displacement before scale."),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c49d8,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType(&property, 0.0f, 2e+01f, 3), 0.0f, 1.0f, 0.01f, 1),
                "Displacement Texture Scale", "Value to multiply the biased displacement by before offsetting tessellated verts"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c49f8,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Needs Dominant UV", "Whether or not this mesh needs dominant data generated for displacement"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4a00,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Needs Crackfree Normals", "Whether or not this mesh needs crackfree normals data generated"),
            DAT_1438c4ab0));

    Json_Value_dtor(&property);
}
}   // namespace f4m_1427c62b0

// @f4 0x1427c7d90
// BSShader_Util::SetJSONTextureName   bsshaderdata.cpp:1469
namespace f4m_1427c7da0 {
struct StringToken141489d30 {
    StringToken141489d30* InitFromString(const char* str);
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
};

struct Source_1427c7da0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual const char* getName(int index);
};

extern "C" {
    extern char DAT_142c4bb83;
}

void* Json_Value_op_at(void* manager, void* key);
void Json_Value_op_assign(void* holder, StringToken141489d30* token);
StringToken141489d30* Json_Value_ctor_2(StringToken141489d30* token, bool flag);

void BSShader_Util_SetJSONTextureName(void* arg1, void* arg2, void* arg3, Source_1427c7da0* arg4, int index)
{
    StringToken141489d30 token;
    const char* name = arg4->getName(index);
    StringToken141489d30* first = token.InitFromString(name ? name : &DAT_142c4bb83);
    Json_Value_op_assign(Json_Value_op_at(arg1, arg2), first);
    int empty = (name == 0) || (*name == 0);
    StringToken141489d30* second = Json_Value_ctor_2(&token, !(uint8_t)empty);
    Json_Value_op_assign(Json_Value_op_at(arg1, arg3), second);
}
}   // namespace f4m_1427c7da0

// @f4 0x1427c7e60
// BSShader_Util::BSShader_CollectValues   bsshaderdata.cpp:1492
namespace f4m_1427c7e70 {
struct JsonValue {
    uint64_t data;
    uint32_t kind;
    void* comments;
    intptr_t start;
    intptr_t limit;
};

struct Material {
    uint8_t stateBeforeWetnessControlScreenSpaceReflections[0x54];
    bool wetnessControlScreenSpaceReflections;
    uint8_t stateBeforeAlpha[0xb];
    float alpha;
    uint8_t stateBeforeBlending[0x14];
    bool blending;
    uint8_t stateBeforeSourceBlend[0x3];
    uint32_t sourceBlend;
    uint32_t destinationBlend;
    bool alphaTest;
    uint8_t stateBeforeAlphaTestRef[0x7];
    uint8_t alphaTestRef;
    uint8_t stateBeforeDecal[0x4];
    bool decal;
    uint8_t stateBeforeDecalNoFade[0x2];
    bool decalNoFade;
    uint8_t stateBeforeTwoSided[0x4];
    bool twoSided;
    uint8_t stateBeforeScreenSpaceReflections[0x9];
    bool screenSpaceReflections;
    bool nonOccluder;
    bool skewSpecularAlpha;
    uint8_t stateBeforeZBufferWrite[0x13];
    bool zBufferWrite;
    bool zBufferTest;
    bool refraction;
    float refractionPower;
    bool refractionFalloff;
    uint8_t stateBeforeEnvironmentMapping[0xb9];
    bool environmentMapping;
    uint8_t stateBeforeEnvironmentMappingMaskScale[0x5];
    float environmentMappingMaskScale;
    uint8_t stateBeforeUOffset[0x28];
    float uOffset;
    float vOffset;
    float uScale;
    float vScale;
    bool grayscaleToPaletteColor;
    uint8_t stateBeforeTilingMode[0x1b];
    uint32_t tilingMode;
};

extern const char* DAT_1438c4758;
extern const char* DAT_1438c4760;
extern const char* DAT_1438c4768;
extern const char* DAT_1438c4770;
extern const char* DAT_1438c4778;
extern const char* DAT_1438c4780;
extern const char* DAT_1438c4788;
extern const char* DAT_1438c4790;
extern const char* DAT_1438c4798;
extern const char* DAT_1438c47a0;
extern const char* DAT_1438c47d8;
extern const char* DAT_1438c47e0;
extern const char* DAT_1438c47e8;
extern const char* DAT_1438c47f0;
extern const char* DAT_1438c4878;
extern const char* DAT_1438c4880;
extern const char* DAT_1438c4898;
extern const char* DAT_1438c48d0;
extern const char* DAT_1438c48d8;
extern const char* DAT_1438c48e0;
extern const char* DAT_1438c4920;
extern const char* DAT_1438c4928;
extern const char* DAT_1438c4a10;
extern const char* DAT_1438c4a78;
extern const char* DAT_1438c4a80;
extern const char* DAT_1438c4b28;
extern const char* DAT_1438c4b30;
extern const char* DAT_1438c4b38;
extern const char* DAT_1438c4b40;

JsonValue* Json_Value_ctor_5(JsonValue* value, const char* text);
JsonValue* Json_Value_ctor_4(JsonValue* value, double number);
JsonValue* Json_Value_ctor_2(JsonValue* value, bool flag);
JsonValue* Json_Value_ctor_3(JsonValue* value, unsigned number);
JsonValue* Json_Value_op_at(JsonValue* object, const char* key);
JsonValue* Json_Value_op_assign(JsonValue* value, const JsonValue* other);

void BSShader_Util_BSShader_CollectValues(JsonValue* root, const Material* material)
{
    JsonValue value;
    bool tileU = false;
    bool tileV = false;
    switch (material->tilingMode) {
        case 1: tileV = true; break;
        case 2: tileU = true; break;
        case 3: tileU = tileV = true; break;
    }
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4758), Json_Value_ctor_2(&value, tileU));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4760), Json_Value_ctor_2(&value, tileV));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4768), Json_Value_ctor_4(&value, material->uOffset));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4770), Json_Value_ctor_4(&value, material->vOffset));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4778), Json_Value_ctor_4(&value, material->uScale));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4780), Json_Value_ctor_4(&value, material->vScale));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4788), Json_Value_ctor_4(&value, material->alpha));
    const char* blendMode = DAT_1438c4b28;
    if (material->blending) {
        if (material->sourceBlend == 6) {
            if (material->destinationBlend == 7)
                blendMode = DAT_1438c4b30;
            else if (material->destinationBlend == 0)
                blendMode = DAT_1438c4b38;
        } else if (material->sourceBlend == 4 && material->destinationBlend == 1) {
            blendMode = DAT_1438c4b40;
        }
    }
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4790), Json_Value_ctor_5(&value, blendMode));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4798), Json_Value_ctor_3(&value, material->alphaTestRef));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c47a0), Json_Value_ctor_2(&value, material->alphaTest));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c47d8), Json_Value_ctor_2(&value, material->zBufferWrite));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c47e0), Json_Value_ctor_2(&value, material->zBufferTest));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c47e8), Json_Value_ctor_2(&value, material->screenSpaceReflections));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c47f0), Json_Value_ctor_2(&value, material->wetnessControlScreenSpaceReflections));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4878), Json_Value_ctor_2(&value, material->decal));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4880), Json_Value_ctor_2(&value, material->twoSided));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4898), Json_Value_ctor_2(&value, material->decalNoFade));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4a78), Json_Value_ctor_2(&value, material->nonOccluder));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4a80), Json_Value_ctor_2(&value, material->skewSpecularAlpha));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c48d0), Json_Value_ctor_2(&value, material->refraction));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c48d8), Json_Value_ctor_2(&value, material->refractionFalloff));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c48e0), Json_Value_ctor_4(&value, material->refractionPower));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4920), Json_Value_ctor_2(&value, material->environmentMapping));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4928), Json_Value_ctor_4(&value, material->environmentMappingMaskScale));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4a10), Json_Value_ctor_2(&value, material->grayscaleToPaletteColor));
}
}   // namespace f4m_1427c7e70

// @f4 0x1427c8380
// BSShader_Util::BSEffectShader_CollectValues   bsshaderdata.cpp:1560
namespace f4m_1427c8390 {
extern float RAD_TO_DEG;

struct JsonValue
{
    uint64_t data;
    uint32_t kind;
    void* comments;
    intptr_t start;
    intptr_t limit;
};

struct MaterialTextureSet;

struct EffectMaterial {
    uint8_t materialStateBeforeBaseColorRed[0x1c];
    float baseColorRed;
    float baseColorGreen;
    float baseColorBlue;
    float fBaseColorScale;
    float fLightingInfluence;
    uint8_t iEnvmapMinLOD;
    uint8_t materialStateBeforeBBloodEnabled[0x6a];
    bool bBloodEnabled;
    uint8_t materialStateBeforeBEffectLightingEnabled[0x1];
    bool bEffectLightingEnabled;
    uint8_t materialStateBeforeBFalloffEnabled[0xf1];
    bool bFalloffEnabled;
    bool bFalloffColorEnabled;
    uint8_t materialStateBeforeFFalloffStartAngle[0x3];
    float fFalloffStartAngle;
    float fFalloffStopAngle;
    float fFalloffStartOpacity;
    float fFalloffStopOpacity;
    bool bSoftEnabled;
    uint8_t materialStateBeforeFSoftDepth[0x3];
    float fSoftDepth;
    uint8_t materialStateBeforeBGrayscaleToPaletteAlpha[0x11];
    bool bGrayscaleToPaletteAlpha;
    uint8_t materialStateBeforeTextureSet[0x12];
    MaterialTextureSet* textureSet;
};

extern const char* DAT_1438c46e0;
extern const char* DAT_1438c46f0;
extern const char* DAT_1438c46f8;
extern const char* DAT_1438c4720;
extern const char* DAT_1438c4730;
extern const char* DAT_1438c4738;
extern const char* DAT_1438c4978;
extern const char* DAT_1438c4980;
extern const char* DAT_1438c4990;
extern const char* DAT_1438c4998;
extern const char* DAT_1438c49a0;
extern const char* DAT_1438c49a8;
extern const char* DAT_1438c49b0;
extern const char* DAT_1438c49b8;
extern const char* DAT_1438c4a08;
extern const char* DAT_1438c4a18;
extern const char* DAT_1438c4a20;
extern const char* DAT_1438c4a30;
extern const char* DAT_1438c4a38;
extern const char* DAT_1438c4a40;
extern const char* DAT_1438c4a48;
extern const char* DAT_1438c4a50;
extern const char* DAT_1438c4a58;
extern const char* DAT_1438c4a60;
extern const char* DAT_1438c4a68;


void BSShader_Util_BSShader_CollectValues(JsonValue* root, const EffectMaterial* material);
void BSShader_Util_SetJSONTextureName(JsonValue* root, const char* textureKey, const char* enableKey, MaterialTextureSet* textures, int32_t slot);
JsonValue* Json_Value_ctor_5(JsonValue* value, const char* text);
JsonValue* Json_Value_ctor_4(JsonValue* value, double number);
JsonValue* Json_Value_ctor_2(JsonValue* value, bool flag);
JsonValue* Json_Value_op_at(JsonValue* object, const char* key);
JsonValue* Json_Value_op_assign(JsonValue* value, const JsonValue* other);

JsonValue* Json_Value_ctor_3(JsonValue* value, unsigned number);

// Writes a color as "#rrggbb".
static inline void FormatColor(char* text, float red, float green, float blue)
{
    text[0] = '#';
    text[7] = 0;
    const uint32_t redByte = static_cast<uint32_t>(red * 255.0f);
    text[1] = "0123456789abcdef"[(redByte >> 4) & 0xf];
    text[2] = "0123456789abcdef"[redByte & 0xf];
    const uint32_t greenByte = static_cast<uint32_t>(green * 255.0f);
    text[3] = "0123456789abcdef"[(greenByte >> 4) & 0xf];
    text[4] = "0123456789abcdef"[greenByte & 0xf];
    const uint32_t blueByte = static_cast<uint32_t>(blue * 255.0f);
    text[5] = "0123456789abcdef"[(blueByte >> 4) & 0xf];
    text[6] = "0123456789abcdef"[blueByte & 0xf];
}


void BSShader_Util_BSEffectShader_CollectValues(JsonValue* root, const EffectMaterial* material) {
    JsonValue value;
    char color[8];
    if (MaterialTextureSet* textures = material->textureSet) {
        BSShader_Util_SetJSONTextureName(root, DAT_1438c4978, DAT_1438c4990, textures, 0);
        BSShader_Util_SetJSONTextureName(root, DAT_1438c4980, DAT_1438c49b8, textures, 1);
        BSShader_Util_SetJSONTextureName(root, DAT_1438c46f0, DAT_1438c4730, textures, 2);
        BSShader_Util_SetJSONTextureName(root, DAT_1438c46e0, DAT_1438c4720, textures, 3);
        BSShader_Util_SetJSONTextureName(root, DAT_1438c46f8, DAT_1438c4738, textures, 4);
    } else {
        Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4978), Json_Value_ctor_5(&value, ""));
        Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4980), Json_Value_ctor_5(&value, ""));
        Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c46f0), Json_Value_ctor_5(&value, ""));
        Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c46e0), Json_Value_ctor_5(&value, ""));
        Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c46f8), Json_Value_ctor_5(&value, ""));
    }
    BSShader_Util_BSShader_CollectValues(root, material);
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4998), Json_Value_ctor_2(&value, material->bBloodEnabled));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c49a0), Json_Value_ctor_2(&value, material->bEffectLightingEnabled));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c49a8), Json_Value_ctor_2(&value, material->bFalloffEnabled));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c49b0), Json_Value_ctor_2(&value, material->bFalloffColorEnabled));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4a08), Json_Value_ctor_2(&value, material->bGrayscaleToPaletteAlpha));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4a18), Json_Value_ctor_2(&value, material->bSoftEnabled));
    FormatColor(color, material->baseColorRed, material->baseColorGreen, material->baseColorBlue);
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4a20), Json_Value_ctor_5(&value, color));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4a30), Json_Value_ctor_4(&value, material->fBaseColorScale));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4a38), Json_Value_ctor_4(&value, acosf(material->fFalloffStartAngle) * RAD_TO_DEG));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4a48), Json_Value_ctor_4(&value, acosf(material->fFalloffStopAngle) * RAD_TO_DEG));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4a40), Json_Value_ctor_4(&value, material->fFalloffStartOpacity));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4a50), Json_Value_ctor_4(&value, material->fFalloffStopOpacity));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4a58), Json_Value_ctor_4(&value, material->fLightingInfluence));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4a60), Json_Value_ctor_3(&value, material->iEnvmapMinLOD));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4a68), Json_Value_ctor_4(&value, material->fSoftDepth));
}
}   // namespace f4m_1427c8390

// @f4 0x1427c88d0
// BSShader_Util::BSLightingShader_CollectValues   bsshaderdata.cpp:1598
namespace f4m_1427c88e0 {
struct JsonValue
{
    uint64_t data;
    uint32_t kind;
    void* comments;
    intptr_t start;
    intptr_t limit;
};

struct MaterialTextureSet;
typedef const char* (*TexturePath)(MaterialTextureSet* textures, uint32_t slot);

struct MaterialTextureSet
{
    const TexturePath* vtable;
};

// Lighting shader material settings, as saved to a material (BGSM) file.
struct LightingMaterial
{
    uint8_t unmapped0[0x8];
    bool specularEnabled;
    uint8_t unmapped9[0x3];
    float specularRed;
    float specularGreen;
    float specularBlue;
    float specularMult;
    float emittanceRed;
    float emittanceGreen;
    float emittanceBlue;
    uint8_t unmapped28[0xc];
    float smoothness;
    float fresnelPower;
    float wetnessControlSpecScale;
    float wetnessControlSpecPowerScale;
    float wetnessControlSpecMin;
    float wetnessControlEnvMapScale;
    float wetnessControlFresnelPower;
    float wetnessControlMetalness;
    uint8_t unmapped54[0x4];
    BSFixedString rootMaterialPath;
    uint8_t unmapped60[0x4];
    float emittanceMult;
    float grayscaleToPaletteScale;
    bool emitEnabled;
    uint8_t unmapped6d[0x20];
    bool enableEditorAlphaRef;
    uint8_t unmapped8e[0x2];
    bool modelSpaceNormals;
    uint8_t unmapped91[0x1];
    bool externalEmittance;
    bool hideSecret;
    uint8_t unmapped94[0x2];
    bool facegen;
    bool skinTint;
    bool hair;
    uint8_t unmapped99[0x1];
    bool tree;
    uint8_t unmapped9b[0x3];
    bool castShadows;
    bool receiveShadows;
    bool dissolveFade;
    uint8_t unmappeda1[0x1];
    bool assumeShadowmask;
    uint8_t unmappeda3[0x3];
    bool tessellate;
    bool backLighting;
    bool subsurfaceLighting;
    bool rimLighting;
    uint8_t unmappedaa[0x2];
    float subsurfaceLightingRolloff;
    float rimPower;
    float backLightPower;
    bool anisoLighting;
    uint8_t unmappedb9[0x93];
    float parallaxOcclusionHeightScale;
    float parallaxOcclusionMaxPasses;
    float parallaxLayerThickness;
    float parallaxRefractionScale;
    float parallaxInnerLayerUScale;
    float parallaxInnerLayerVScale;
    uint8_t unmapped164[0x17];
    bool environmentMappingEye;
    bool environmentMappingWindow;
    uint8_t unmapped17d[0x43];
    float hairTintRed;
    float hairTintGreen;
    float hairTintBlue;
    uint8_t unmapped1cc[0x4];
    MaterialTextureSet* textureSet;
};

extern const char* DAT_1438c46d8;
extern const char* DAT_1438c46e0;
extern const char* DAT_1438c46e8;
extern const char* DAT_1438c46f0;
extern const char* DAT_1438c4700;
extern const char* DAT_1438c4708;
extern const char* DAT_1438c4710;
extern const char* DAT_1438c4718;
extern const char* DAT_1438c4720;
extern const char* DAT_1438c4728;
extern const char* DAT_1438c4730;
extern const char* DAT_1438c4740;
extern const char* DAT_1438c4748;
extern const char* DAT_1438c4750;
extern const char* DAT_1438c47a8;
extern const char* DAT_1438c47b0;
extern const char* DAT_1438c47b8;
extern const char* DAT_1438c47c0;
extern const char* DAT_1438c47c8;
extern const char* DAT_1438c47d0;
extern const char* DAT_1438c47f8;
extern const char* DAT_1438c4800;
extern const char* DAT_1438c4808;
extern const char* DAT_1438c4810;
extern const char* DAT_1438c4818;
extern const char* DAT_1438c4820;
extern const char* DAT_1438c4828;
extern const char* DAT_1438c4830;
extern const char* DAT_1438c4838;
extern const char* DAT_1438c4840;
extern const char* DAT_1438c4848;
extern const char* DAT_1438c4850;
extern const char* DAT_1438c4858;
extern const char* DAT_1438c4860;
extern const char* DAT_1438c4868;
extern const char* DAT_1438c4870;
extern const char* DAT_1438c4888;
extern const char* DAT_1438c4890;
extern const char* DAT_1438c48a0;
extern const char* DAT_1438c48a8;
extern const char* DAT_1438c48b0;
extern const char* DAT_1438c48b8;
extern const char* DAT_1438c48c0;
extern const char* DAT_1438c48c8;
extern const char* DAT_1438c48f0;
extern const char* DAT_1438c48f8;
extern const char* DAT_1438c4900;
extern const char* DAT_1438c4908;
extern const char* DAT_1438c4910;
extern const char* DAT_1438c4918;
extern const char* DAT_1438c4930;
extern const char* DAT_1438c4938;
extern const char* DAT_1438c4948;
extern const char* DAT_1438c4950;
extern const char* DAT_1438c4958;
extern const char* DAT_1438c4960;
extern const char* DAT_1438c4968;
extern const char* DAT_1438c4970;
extern const char* DAT_1438c4980;
extern const char* DAT_1438c49b8;
extern const char* DAT_1438c49c0;
extern const char* DAT_1438c49c8;
extern const char* DAT_1438c4a70;
extern const char* DAT_1438c4b18;

void BSShader_Util_BSShader_CollectValues(JsonValue* root);
void BSShader_Util_SetJSONTextureName(JsonValue* root, const char* textureKey, const char* enableKey, MaterialTextureSet* textures, int32_t slot);
JsonValue* Json_Value_ctor_5(JsonValue* value, const char* text);
JsonValue* Json_Value_ctor_4(JsonValue* value, double number);
JsonValue* Json_Value_ctor_2(JsonValue* value, bool flag);
JsonValue* Json_Value_op_at(JsonValue* object, const char* key);
JsonValue* Json_Value_op_assign(JsonValue* value, const JsonValue* other);
const char* BSFixedString_QString(const BSFixedString* text);

// Writes a color as "#rrggbb".
static inline void FormatColor(char* text, float red, float green, float blue)
{
    text[0] = '#';
    text[7] = 0;
    const uint32_t redByte = static_cast<uint32_t>(red * 255.0f);
    text[1] = "0123456789abcdef"[(redByte >> 4) & 0xf];
    text[2] = "0123456789abcdef"[redByte & 0xf];
    const uint32_t greenByte = static_cast<uint32_t>(green * 255.0f);
    text[3] = "0123456789abcdef"[(greenByte >> 4) & 0xf];
    text[4] = "0123456789abcdef"[greenByte & 0xf];
    const uint32_t blueByte = static_cast<uint32_t>(blue * 255.0f);
    text[5] = "0123456789abcdef"[(blueByte >> 4) & 0xf];
    text[6] = "0123456789abcdef"[blueByte & 0xf];
}

// Saves the material settings into a JSON object, one key per setting; the key names are the extern strings.
void BSShader_Util_BSLightingShader_CollectValues(JsonValue* root, const LightingMaterial* material)
{
    BSShader_Util_BSShader_CollectValues(root);
    JsonValue value;
    char color[8];
    if (MaterialTextureSet* textures = material->textureSet)
    {
        BSShader_Util_SetJSONTextureName(root, DAT_1438c46d8, DAT_1438c4718, textures, 0);
        BSShader_Util_SetJSONTextureName(root, DAT_1438c46e0, DAT_1438c4720, textures, 1);
        BSShader_Util_SetJSONTextureName(root, DAT_1438c46e8, DAT_1438c4728, textures, 7);
        BSShader_Util_SetJSONTextureName(root, DAT_1438c4980, DAT_1438c49b8, textures, 3);
        BSShader_Util_SetJSONTextureName(root, DAT_1438c46f0, DAT_1438c4730, textures, 4);
        BSShader_Util_SetJSONTextureName(root, DAT_1438c4700, DAT_1438c4740, textures, 2);
        BSShader_Util_SetJSONTextureName(root, DAT_1438c4708, DAT_1438c4748, textures, 6);
        BSShader_Util_SetJSONTextureName(root, DAT_1438c4710, DAT_1438c4750, textures, 5);
        BSShader_Util_SetJSONTextureName(root, DAT_1438c49c0, DAT_1438c49c8, textures, 8);
    }
    else
    {
        Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c46d8), Json_Value_ctor_5(&value, ""));
        Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c46e0), Json_Value_ctor_5(&value, ""));
        Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c46e8), Json_Value_ctor_5(&value, ""));
        Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4980), Json_Value_ctor_5(&value, ""));
        Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c46f0), Json_Value_ctor_5(&value, ""));
        Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4700), Json_Value_ctor_5(&value, ""));
        Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4708), Json_Value_ctor_5(&value, ""));
        Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4710), Json_Value_ctor_5(&value, ""));
        Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c49c0), Json_Value_ctor_5(&value, ""));
    }

    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c47a8), Json_Value_ctor_2(&value, material->enableEditorAlphaRef));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c47b0), Json_Value_ctor_2(&value, material->rimLighting));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c47b8), Json_Value_ctor_4(&value, material->rimPower));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c47c0), Json_Value_ctor_4(&value, material->backLightPower));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c47c8), Json_Value_ctor_2(&value, material->subsurfaceLighting));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c47d0), Json_Value_ctor_4(&value, material->subsurfaceLightingRolloff));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c47f8), Json_Value_ctor_2(&value, material->specularEnabled));
    FormatColor(color, material->specularRed, material->specularGreen, material->specularBlue);
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4800), Json_Value_ctor_5(&value, color));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4808), Json_Value_ctor_4(&value, material->specularMult));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4810), Json_Value_ctor_4(&value, material->smoothness));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4818), Json_Value_ctor_4(&value, material->fresnelPower));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4820), Json_Value_ctor_4(&value, material->wetnessControlSpecScale));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4828), Json_Value_ctor_4(&value, material->wetnessControlSpecPowerScale));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4830), Json_Value_ctor_4(&value, material->wetnessControlSpecMin));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4838), Json_Value_ctor_4(&value, material->wetnessControlEnvMapScale));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4840), Json_Value_ctor_4(&value, material->wetnessControlFresnelPower));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4848), Json_Value_ctor_4(&value, material->wetnessControlMetalness));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4a70), Json_Value_ctor_5(&value, BSFixedString_QString(&material->rootMaterialPath)));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4850), Json_Value_ctor_2(&value, material->anisoLighting));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4858), Json_Value_ctor_2(&value, material->emitEnabled));
    FormatColor(color, material->emittanceRed, material->emittanceGreen, material->emittanceBlue);
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4860), Json_Value_ctor_5(&value, color));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4868), Json_Value_ctor_4(&value, material->emittanceMult));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4870), Json_Value_ctor_2(&value, material->modelSpaceNormals));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4888), Json_Value_ctor_2(&value, material->externalEmittance));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4890), Json_Value_ctor_2(&value, material->backLighting));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c48a0), Json_Value_ctor_2(&value, material->receiveShadows));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c48a8), Json_Value_ctor_2(&value, material->hideSecret));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c48b0), Json_Value_ctor_2(&value, material->castShadows));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c48b8), Json_Value_ctor_2(&value, material->dissolveFade));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c48c0), Json_Value_ctor_2(&value, material->assumeShadowmask));
    // Texture slot 2 holds the glow map.
    MaterialTextureSet* textures = material->textureSet;
    const char* glowPath = textures ? textures->vtable[41](textures, 2) : 0;
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c48c8), Json_Value_ctor_2(&value, glowPath && *glowPath));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c48f0), Json_Value_ctor_4(&value, material->parallaxOcclusionHeightScale));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c48f8), Json_Value_ctor_4(&value, material->parallaxOcclusionMaxPasses));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4900), Json_Value_ctor_4(&value, material->parallaxInnerLayerUScale));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4908), Json_Value_ctor_4(&value, material->parallaxInnerLayerVScale));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4910), Json_Value_ctor_4(&value, material->parallaxRefractionScale));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4918), Json_Value_ctor_4(&value, material->parallaxLayerThickness));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4930), Json_Value_ctor_2(&value, material->environmentMappingWindow));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4938), Json_Value_ctor_2(&value, material->environmentMappingEye));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4948), Json_Value_ctor_2(&value, material->hair));
    FormatColor(color, material->hairTintRed, material->hairTintGreen, material->hairTintBlue);
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4950), Json_Value_ctor_5(&value, color));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4b18), Json_Value_ctor_4(&value, material->grayscaleToPaletteScale));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4958), Json_Value_ctor_2(&value, material->tree));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4960), Json_Value_ctor_2(&value, material->facegen));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4968), Json_Value_ctor_2(&value, material->skinTint));
    Json_Value_op_assign(Json_Value_op_at(root, DAT_1438c4970), Json_Value_ctor_2(&value, material->tessellate));
}
}   // namespace f4m_1427c88e0

// @f4 0x1427c9610
// `anonymous namespace'::LoadJSONTexture   bsshaderdata.cpp:1726
namespace f4m_1427c9620 {
namespace Json {
class Value {
public:
    bool isMember(const char* key) const;
    const Value& operator[](const char* key) const;
    const char* asCString() const;
};
}

class BSShaderProperty {
public:
    enum TextureTypeEnum {
        kTextureType_Diffuse = 0
    };
};

class BSShaderTextureSet {
public:
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void V10() = 0;
    virtual void V11() = 0;
    virtual void V12() = 0;
    virtual void V13() = 0;
    virtual void V14() = 0;
    virtual void V15() = 0;
    virtual void V16() = 0;
    virtual void V17() = 0;
    virtual void V18() = 0;
    virtual void V19() = 0;
    virtual void V20() = 0;
    virtual void V21() = 0;
    virtual void V22() = 0;
    virtual void V23() = 0;
    virtual void V24() = 0;
    virtual void V25() = 0;
    virtual void V26() = 0;
    virtual void V27() = 0;
    virtual void V28() = 0;
    virtual void V29() = 0;
    virtual void V30() = 0;
    virtual void V31() = 0;
    virtual void V32() = 0;
    virtual void V33() = 0;
    virtual void V34() = 0;
    virtual void V35() = 0;
    virtual void V36() = 0;
    virtual void V37() = 0;
    virtual void V38() = 0;
    virtual void V39() = 0;
    virtual void V40() = 0;
    virtual void V41() = 0;
    virtual void V42() = 0;
    virtual void V43() = 0;
    virtual void SetTextureFilename(BSShaderProperty::TextureTypeEnum aeType, const char* apFilename) = 0;
};

// src: PC_PDB_2019 0x1427c9620
void LoadJSONTexture(
    const char* apFieldName,
    BSShaderProperty::TextureTypeEnum aeType,
    const Json::Value& arRoot,
    BSShaderTextureSet* aspTextureSet) {
    if (arRoot.isMember(apFieldName)) {
        const char* pPath = arRoot[apFieldName].asCString();
        if (pPath && *pPath != '\0') {
            if (*pPath == '\\' || *pPath == '/') {
                ++pPath;
            }
            char tempPath[260];
            char* pDst = tempPath;
            while (*pPath != '\0') {
                if (*pPath == '\\' && pPath[1] == '\\') {
                    *pDst++ = '\\';
                    pPath += 2;
                } else {
                    *pDst++ = *pPath++;
                }
            }
            *pDst = '\0';
            aspTextureSet->SetTextureFilename(aeType, tempPath);
        } else {
            aspTextureSet->SetTextureFilename(aeType, "");
        }
    }
}
}   // namespace f4m_1427c9620

// @f4 0x1427c96f0
// <lambda_5c5aac7f311412368e59c8096927f8fe>::operator()   bsshaderdata.cpp:2327
namespace f4m_1427c9700 {
// Heap string: text pointer and lengths.
struct PathString
{
    char* text;
    uint16_t length;
    uint16_t capacity;

    void BSFixedString_ctor_2();                             // empty string
    uint32_t BSFixedString_QLength() const;                   // length
    const char* BSFixedString_QString() const;                // text
    void BSFixedString_op_shift_left(const char* other);            // assign text
    void BSFixedString_op_assign(const PathString& other);      // assign string
};

struct PathUtility
{
    PathString lambda_5c5aac7f_op_call(const PathString& path);
};

// Returns the path without a leading slash or backslash.
PathString PathUtility::lambda_5c5aac7f_op_call(const PathString& path)
{
    PathString result;
    result.BSFixedString_ctor_2();
    if (path.BSFixedString_QLength() && (path.BSFixedString_QString()[0] == '\\' || path.BSFixedString_QString()[0] == '/'))
        result.BSFixedString_op_shift_left(path.BSFixedString_QString() + 1);
    else
        result.BSFixedString_op_assign(path);
    return result;
}
}   // namespace f4m_1427c9700

// @f4 0x1427c9770
// <lambda_5c5aac7f311412368e59c8096927f8fe>::<helper_func_cdecl>   bsshaderdata.cpp:2338
namespace f4m_1427c9780 {
void lambda_5c5aac7f_op_call(int, void*, void*);

void* lambda_5c5aac7f(void* apArg1, void* apArg2)
{
    lambda_5c5aac7f_op_call(0, apArg1, apArg2);
    return apArg1;
}
}   // namespace f4m_1427c9780

// @f4 0x1427c97b0
// <lambda_7c49c534e887e60561c30b4c17d33e30>::operator()   bsshaderdata.cpp:2610
namespace f4m_1427c97c0 {
// src: PC_PDB_2019 operator() of the lambda in BSShaderData::ApplyMaterials (bsshaderdata.cpp:2610)
struct BSShaderData {
    static void LoadAndApplyMaterialData(void*, void*);
};

int lambda_7c49c534_op_call(void* apArg1, void* apArg2)
{
    BSShaderData::LoadAndApplyMaterialData(apArg2, apArg2);
    return 0;
}
}   // namespace f4m_1427c97c0

// @f4 0x1427c97d0
// <lambda_7c49c534e887e60561c30b4c17d33e30>::<helper_func_cdecl>   bsshaderdata.cpp:2613
namespace f4m_1427c97e0 {
// src: PC_PDB_2019 cdecl helper of the lambda in BSShaderData::ApplyMaterials (bsshaderdata.cpp:2613)
struct BSShaderData {
    static void LoadAndApplyMaterialData();
};

int lambda_7c49c534()
{
    BSShaderData::LoadAndApplyMaterialData();
    return 0;
}
}   // namespace f4m_1427c97e0

// @f4 0x1427c9810
// <lambda_dd84045ee7ac6ed7839ce019de8f350e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1427c9820 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_dd84045e_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1427c9820

// @f4 0x1427c9890
// <lambda_46d5e3f6d184a163d338fa97c4dfcc49>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1427c98a0 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_46d5e3f6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1427c98a0

// @f4 0x1427c9920
// <lambda_c59051889d951e2ec9cf2057cd5fd444>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1427c9930 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c5905188_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1427c9930

// @f4 0x1427c9940
// <lambda_c59051889d951e2ec9cf2057cd5fd444>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1427c9950 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_c5905188(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1427c9950

// @f4 0x1427c9990
// <lambda_45173be8f26577fd6540a88e8272ddf8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1427c99a0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_45173be8_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1427c99a0

// @f4 0x1427c99b0
// <lambda_45173be8f26577fd6540a88e8272ddf8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1427c99c0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458cf070;

void BSResource_EntryDB_Force_2(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_45173be8(void* item)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_1427c99c0

// @f4 0x1427c99e0
// BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><NiColor>   bsbasicstreamer.h:157
namespace f4m_1427c99f0 {
struct MaterialReader {
  const uint8_t *begin;
  const uint8_t *end;
  const uint8_t *cursor;
};

struct MaterialColor {
  float red, green, blue;
};

// src: the lighting material reader uses this routine to deserialize its
// specular RGB color.
MaterialReader &ReadMaterialColor(MaterialReader &reader,
                                  MaterialColor &color) {
  uint8_t *destination = reinterpret_cast<uint8_t *>(&color);
  for (uint32_t i = 0; i < sizeof(color); ++i) {
    *destination++ = *reader.cursor;
    ++reader.cursor;
  }
  return reader;
}
}   // namespace f4m_1427c99f0

// @f4 0x1427c9a60
// BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><enum NiAlphaProperty::AlphaFunction>   bsbasicstreamer.h:157
namespace f4m_1427c9a70 {
struct FUN_1427c9a70_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;
};

extern "C" void* BSStreamer_BaseT_op_shift_right_3(FUN_1427c9a70_Struct* self, uint8_t* out)
{
    out[0] = *self->cursor;
    ++self->cursor;
    out[1] = *self->cursor;
    ++self->cursor;
    out[2] = *self->cursor;
    ++self->cursor;
    out[3] = *self->cursor;
    ++self->cursor;
    return self;
}
}   // namespace f4m_1427c9a70

// @f4 0x1427c9ab0
// BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><enum BSGraphics::TextureAddressMode>   bsbasicstreamer.h:157
namespace f4m_1427c9ac0 {
// Stand-in for the byte-stream reader object. The read cursor lives at offset 0x10.
struct ByteStreamReader {
    uint64_t reserved00;
    uint64_t reserved08;
    uint8_t* cursor;
};

// Read four consecutive bytes from the stream into dst, advancing the cursor.
// src: reasoned name - byte-wise 4-byte read from a stream cursor
ByteStreamReader* ReadStreamBytes4(ByteStreamReader* self, uint8_t* dst)
{
    dst[0] = *self->cursor;
    ++self->cursor;
    dst[1] = *self->cursor;
    ++self->cursor;
    dst[2] = *self->cursor;
    ++self->cursor;
    dst[3] = *self->cursor;
    ++self->cursor;
    return self;
}
}   // namespace f4m_1427c9ac0

// @f4 0x1427c9b00
// BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<<char>   bsbasicstreamer.h:141
namespace f4m_1427c9b10 {
// Reasoned: a byte writer (write position at 0x10); appends one byte and returns itself.
struct FUN_1427c9b10_Writer
{
    FUN_1427c9b10_Writer& BSStreamer_BaseT_op_shift_left_2(char c);

    uint8_t unk00[0x10];
    char*   cursor; // 0x10
};

FUN_1427c9b10_Writer& FUN_1427c9b10_Writer::BSStreamer_BaseT_op_shift_left_2(char c)
{
    *cursor = c;
    ++cursor;
    return *this;
}
}   // namespace f4m_1427c9b10

// @f4 0x1427c9b10
// BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<<NiColor>   bsbasicstreamer.h:141
namespace f4m_1427c9b20 {
struct FUN_1405c4340_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" FUN_1405c4340_Struct* BSStreamer_BaseT_op_shift_left_3(FUN_1405c4340_Struct* self, const uint8_t* src)
{
    const uint8_t* p = src + 2;
    uint64_t count = 2;
    do
    {
        self->unk10[0] = p[-2];
        ++self->unk10;
        self->unk10[0] = p[-1];
        ++self->unk10;
        self->unk10[0] = p[0];
        ++self->unk10;
        self->unk10[0] = p[1];
        ++self->unk10;
        self->unk10[0] = p[2];
        ++self->unk10;
        self->unk10[0] = p[3];
        ++self->unk10;
        p += 6;
        --count;
    } while (count != 0);
    return self;
}
}   // namespace f4m_1427c9b20

// @f4 0x1427c9b90
// BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<<enum NiAlphaProperty::AlphaFunction>   bsbasicstreamer.h:141
namespace f4m_1427c9ba0 {
struct ByteWriter_1427c9ba0
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;   
};

ByteWriter_1427c9ba0* BSStreamer_BaseT_op_shift_left_4(ByteWriter_1427c9ba0* writer, uint32_t value)
{
    uint8_t* bytes = (uint8_t*)&value;
    *writer->cursor++ = bytes[0];
    *writer->cursor++ = bytes[1];
    *writer->cursor++ = bytes[2];
    *writer->cursor++ = bytes[3];
    return writer;
}
}   // namespace f4m_1427c9ba0

// @f4 0x1427c9bd0
// BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<<enum BSGraphics::TextureAddressMode>   bsbasicstreamer.h:141
namespace f4m_1427c9be0 {
struct ByteWriter
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;   
};

ByteWriter* BSStreamer_BaseT_op_shift_left_5(ByteWriter* writer, uint32_t value)
{
    uint8_t* bytes = (uint8_t*)&value;
    *writer->cursor++ = bytes[0];
    *writer->cursor++ = bytes[1];
    *writer->cursor++ = bytes[2];
    *writer->cursor++ = bytes[3];
    return writer;
}
}   // namespace f4m_1427c9be0

// @f4 0x1427c9c10
// BSVisit::TraverseScenegraphGeometries<<lambda_7c49c534e887e60561c30b4c17d33e30> >   bsnodevisitation.h:165
namespace f4m_1427c9c20 {
// src: PC_PDB_2019 BSVisit::TraverseScenegraphGeometries<lambda>(NiAVObject*, const lambda&) (bsnodevisitation.h:165)
// The instantiation for the lambda in BSShaderData::ApplyMaterials: loads and applies the material of each geometry
// and visits each child of a node.
struct Node_1427c9c20;
struct Leaf_1427c9c20;

class Object_1427c9c20 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_1427c9c20* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf_1427c9c20* unk40();
};

struct Node_1427c9c20 {
    uint8_t unk00[0x128];
    Object_1427c9c20** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

struct BSShaderData {
    static int LoadAndApplyMaterialData(Leaf_1427c9c20* leaf);
};

namespace BSVisit {
int TraverseScenegraphGeometries(Object_1427c9c20* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1427c9c20* leaf = object->unk40()) {
            BSShaderData::LoadAndApplyMaterialData(leaf);
        } else if (Node_1427c9c20* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1427c9c20* child = node->children[i];
                result = TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace BSVisit
}   // namespace f4m_1427c9c20

// @f4 0x1427c9cd0
// BSTArray<BSEffectShaderPropertyColorController *,BSTArrayHeapAllocator>::BSTArray<BSEffectShaderPropertyColorController *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1427c9ce0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1427c9ce0

// @f4 0x1427c9cf0
// BSTArray<BSEffectShaderPropertyFloatController *,BSTArrayHeapAllocator>::BSTArray<BSEffectShaderPropertyFloatController *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1427c9d00 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427c9d00

// @f4 0x1427c9d10
// BSTArray<BSLightingShaderPropertyColorController *,BSTArrayHeapAllocator>::BSTArray<BSLightingShaderPropertyColorController *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1427c9d20 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427c9d20

// @f4 0x1427c9d30
// BSTArray<BSLightingShaderPropertyFloatController *,BSTArrayHeapAllocator>::BSTArray<BSLightingShaderPropertyFloatController *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1427c9d40 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_4: construct the array allocator and base, then return it.
void* BSTArray_ctor_4(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427c9d40

// @f4 0x1427c9d50
// BSTArray<BSLightingShaderPropertyUShortController *,BSTArrayHeapAllocator>::BSTArray<BSLightingShaderPropertyUShortController *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1427c9d60 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_5: construct the array allocator and base, then return it.
void* BSTArray_ctor_5(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427c9d60

// @f4 0x1427c9d70
// BSLightingShaderMaterial::BSLightingShaderMaterial
namespace f4m_1427c9d80 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void BSLightingShaderMaterialBase_ctor(ConstructedObject* object);

extern const char DAT_143084598;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSLightingShaderMaterial_ctor(ConstructedObject* object)
{
    BSLightingShaderMaterialBase_ctor(object);
    object->vtable = &DAT_143084598;
    return object;
}
}   // namespace f4m_1427c9d80

// @f4 0x1427c9dc0
// BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>>   bsbasicstreamer.h:195
namespace f4m_1427c9dd0 {
struct StringPoolEntry;
struct MaterialPath {
  StringPoolEntry *entry;
};
MaterialPath *BSFixedString_ctor(MaterialPath *, const char *);
void BSFixedString_dtor(MaterialPath *);
MaterialPath *BSFixedString_op_assign_2(MaterialPath *destination, MaterialPath *source);
struct MaterialReader {
  const uint8_t *begin;
  const uint8_t *end;
  const uint8_t *cursor;
};

// src: used to read the root material path from a length-prefixed material
// stream.
MaterialReader &ReadMaterialPath(MaterialReader &reader, MaterialPath &path) {
  uint32_t length;
  uint8_t *bytes = reinterpret_cast<uint8_t *>(&length);
  for (size_t i = 0; i < sizeof(length); ++i) {
    *bytes++ = *reader.cursor;
    ++reader.cursor;
  }
  if (length) {
    {
      MaterialPath temporary;
      MaterialPath *decoded = BSFixedString_ctor(
          &temporary, reinterpret_cast<const char *>(reader.cursor));
      BSFixedString_op_assign_2(&path, decoded);
      BSFixedString_dtor(&temporary);
    }
    reader.cursor += length;
  }
  return reader;
}
}   // namespace f4m_1427c9dd0

// @f4 0x1427c9e50
// BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<   bsbasicstreamer.h:176
namespace f4m_1427c9e60 {
// src: PC_PDB_2019 0x1427c9e60
// Writes a fixed string to the stream as a 32-bit length (including the terminator)
// followed by the characters and their terminating zero.

namespace BSStreamer
{
    class ScrapAllocator
    {
    };

    template <class Allocator>
    class BaseT
    {
    public:
        BaseT& operator<<(const BSFixedString& arString);

        void WriteBytes(const void* apSource, unsigned int auiCount)
        {
            const char* source = static_cast<const char*>(apSource);
            for (unsigned int i = 0; i < auiCount; ++i)
            {
                *pCursor = source[i];
                ++pCursor;
            }
        }

        char* pStart;
        char* pEnd;
        char* pCursor;
    };

    template <>
    BaseT<ScrapAllocator>& BaseT<ScrapAllocator>::operator<<(const BSFixedString& arString)
    {
        unsigned int uilen = arString.QLength() + 1;
        const char* text = arString.QString();
        WriteBytes(&uilen, sizeof(uilen));
        WriteBytes(text, uilen);
        return *this;
    }
}
}   // namespace f4m_1427c9e60

// @f4 0x1427c9f60
// BSLightingShaderMaterial::`scalar deleting destructor'
namespace f4m_1427c9f70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialBase_dtor(void*, int);

void* BSLightingShaderMaterial_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSLightingShaderMaterialBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427c9f70

// @f4 0x1427c9fe0
// BSLightingShaderMaterialBase::IsLightingShaderMaterialEnvmap   bslightingshadermaterial.h:67
namespace f4m_1427c9ff0 {
class BSLightingShaderMaterial;

int BSLightingShaderMaterialBase_IsLightingShaderMaterialEnvmap(const BSLightingShaderMaterial*)
{
    return 0;
}
}   // namespace f4m_1427c9ff0

// @f4 0x1427c9ff0
// BSLightingShaderProperty::SetBackLightPower   bslightingshaderproperty.h:554
namespace f4m_1427ca000 {
// BSLightingShaderProperty_SetBackLightPower: sets the float at +0xB4 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_1427ca000 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint32_t unkB0;  // B0
    float    value;  // B4
};

struct Object_1427ca000 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner_1427ca000* inner;  // 58

    void BSLightingShaderProperty_SetBackLightPower(float a_value);
};

void Object_1427ca000::BSLightingShaderProperty_SetBackLightPower(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_1427ca000

// @f4 0x1427ca000
// BSEffectShaderProperty::SetBaseColor   bseffectshaderproperty.h:201
namespace f4m_1427ca010 {
uint32_t BSEffectShaderProperty_SetBaseColor(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    *reinterpret_cast<uint32_t*>(value2 + 0x48) = value1;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(value2 + 0x4c) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(value2 + 0x50) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(value2 + 0x54) = value8;
    return value8;
}
}   // namespace f4m_1427ca010

// @f4 0x1427ca020
// BSEffectShaderProperty::SetBaseColorScale   bseffectshaderproperty.h:221
namespace f4m_1427ca030 {
// BSEffectShaderProperty_SetBaseColorScale: sets the float at +0x84 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_1427ca030 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint32_t unk80;  // 80
    float    value;  // 84
};

struct Object_1427ca030 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner_1427ca030* inner;  // 58

    void BSEffectShaderProperty_SetBaseColorScale(float a_value);
};

void Object_1427ca030::BSEffectShaderProperty_SetBaseColorScale(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_1427ca030

// @f4 0x1427ca030
// BSEffectShaderProperty::SetBaseTextureFilename   bseffectshaderproperty.h:120
namespace f4m_1427ca040 {
struct Arr {
    char m_arr[0x89];
};
struct Obj {
    char m_pad_0[0x58];
    Arr* m_p;
};

extern "C" void BSFixedString_op_assign(void*);
void BSEffectShaderProperty_SetBaseTextureFilename(Obj* self) { BSFixedString_op_assign(&self->m_p->m_arr[0x88]); }
}   // namespace f4m_1427ca040

// @f4 0x1427ca040
// BSLightingShaderProperty::SetClampNI   bslightingshaderproperty.h:357
namespace f4m_1427ca050 {
// src: REASONED writes the provided value through the stored pointer.
void SetNestedDwordAt58Offset70(uint32_t* const* fields, uint32_t value) {
    fields[11][28] = value;
}
}   // namespace f4m_1427ca050

// @f4 0x1427ca050
// NiAlphaProperty::SetEnableEditorAlphaRef   nialphaproperty.inl:115
namespace f4m_1427ca060 {
// NiAlphaProperty_SetEnableEditorAlphaRef: sets or clears flag 0x8000 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_1427ca060 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void NiAlphaProperty_SetEnableEditorAlphaRef(bool a_set);
};

void Object_1427ca060::NiAlphaProperty_SetEnableEditorAlphaRef(bool a_set)
{
    if (a_set) {
        flags |= 0x8000;
    } else {
        flags &= ~0x8000;
    }
}
}   // namespace f4m_1427ca060

// @f4 0x1427ca070
// BSEffectShaderProperty::SetEnvMapScale   bseffectshaderproperty.h:191
namespace f4m_1427ca080 {
// BSEffectShaderProperty_SetEnvMapScale: sets the float at +0xB0 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_1427ca080 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    float    value;  // B0
};

struct Object_1427ca080 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner_1427ca080* inner;  // 58

    void BSEffectShaderProperty_SetEnvMapScale(float a_value);
};

void Object_1427ca080::BSEffectShaderProperty_SetEnvMapScale(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_1427ca080

// @f4 0x1427ca080
// BSEffectShaderProperty::SetEnvmapMaskTextureFilename   bseffectshaderproperty.h:100
namespace f4m_1427ca090 {
struct Arr {
    char m_arr[0xa1];
};
struct Obj {
    char m_pad_0[0x58];
    Arr* m_p;
};

extern "C" void BSFixedString_op_assign(void*);
void BSEffectShaderProperty_SetEnvmapMaskTextureFilename(Obj* self) { BSFixedString_op_assign(&self->m_p->m_arr[0xa0]); }
}   // namespace f4m_1427ca090

// @f4 0x1427ca090
// BSEffectShaderProperty::SetEnvmapMinLOD   bseffectshaderproperty.h:256
namespace f4m_1427ca0a0 {
// src: REASONED writes the provided value through the stored pointer.
void SetNestedByteAt58OffsetB6(uint8_t* const* fields, uint8_t value) {
    fields[11][182] = value;
}
}   // namespace f4m_1427ca0a0

// @f4 0x1427ca0a0
// BSEffectShaderProperty::SetEnvmapTextureFilename   bseffectshaderproperty.h:95
namespace f4m_1427ca0b0 {
struct Arr {
    char m_arr[0x99];
};
struct Obj {
    char m_pad_0[0x58];
    Arr* m_p;
};

extern "C" void BSFixedString_op_assign(void*);
void BSEffectShaderProperty_SetEnvmapTextureFilename(Obj* self) { BSFixedString_op_assign(&self->m_p->m_arr[0x98]); }
}   // namespace f4m_1427ca0b0

// @f4 0x1427ca0b0
// BSEffectShaderProperty::SetFalloffData   bseffectshaderproperty.h:159
namespace f4m_1427ca0c0 {
uint32_t BSEffectShaderProperty_SetFalloffData(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    *reinterpret_cast<uint32_t*>(value2 + 0x38) = value1;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(value2 + 0x3c) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(value2 + 0x40) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(value2 + 0x44) = value8;
    return value8;
}
}   // namespace f4m_1427ca0c0

// @f4 0x1427ca0d0
// BSLightingShaderProperty::SetFresnelPower   bslightingshaderproperty.h:437
namespace f4m_1427ca0e0 {
// BSLightingShaderProperty_SetFresnelPower: sets the float at +0x90 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_1427ca0e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    float    value;  // 90
};

struct Object_1427ca0e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner_1427ca0e0* inner;  // 58

    void BSLightingShaderProperty_SetFresnelPower(float a_value);
};

void Object_1427ca0e0::BSLightingShaderProperty_SetFresnelPower(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_1427ca0e0

// @f4 0x1427ca0e0
// BSEffectShaderProperty::SetGrayscaleTextureFilename   bseffectshaderproperty.h:137
namespace f4m_1427ca0f0 {
struct Arr {
    char m_arr[0x91];
};
struct Obj {
    char m_pad_0[0x58];
    Arr* m_p;
};

extern "C" void BSFixedString_op_assign(void*);
void BSEffectShaderProperty_SetGrayscaleTextureFilename(Obj* self) { BSFixedString_op_assign(&self->m_p->m_arr[0x90]); }
}   // namespace f4m_1427ca0f0

// @f4 0x1427ca0f0
// BSEffectShaderProperty::SetLightingInfluence   bseffectshaderproperty.h:251
namespace f4m_1427ca100 {
struct Object;
struct Type1_58;

struct Object
{
	char pad00[0x58];
	Type1_58* p58;
};

struct Type1_58
{
	char pad00[0xb5];
	unsigned char ub5;
};



void BSEffectShaderProperty_SetLightingInfluence(Object* apThis, float afArg1)
{
	Type1_58* v0 = apThis->p58;
	apThis->p58->ub5 = (unsigned char)((__int64)(afArg1 * 255.0f));
}
}   // namespace f4m_1427ca100

// @f4 0x1427ca110
// NiAVObject::SetNoOcclusion   niavobject.h:260
namespace f4m_1427ca120 {
struct Object_1427ca120 {
    char pad00[0x108];
    uint64_t flags;  // 108
};

// Sets or clears bit 48 of the flags at +0x108.
void NiAVObject_SetNoOcclusion(Object_1427ca120* object, bool set)
{
    if (set) {
        object->flags |= 0x1000000000000ull;
    } else {
        object->flags &= ~0x1000000000000ull;
    }
}
}   // namespace f4m_1427ca120

// @f4 0x1427ca140
// BSEffectShaderProperty::SetNormalTextureFilename   bseffectshaderproperty.h:105
namespace f4m_1427ca150 {
void BSFixedString_op_assign(void *adjusted);

void BSEffectShaderProperty_SetNormalTextureFilename(void *object) {
  char *nested = static_cast<char *>(
      *reinterpret_cast<void **>(static_cast<char *>(object) + 0x58));
  BSFixedString_op_assign(nested + 0xa8);
}
}   // namespace f4m_1427ca150

// @f4 0x1427ca190
// BSLightingShaderProperty::SetRimLightPower   bslightingshaderproperty.h:548
namespace f4m_1427ca1a0 {
// BSLightingShaderProperty_SetRimLightPower: sets the float at +0xB0 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_1427ca1a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    float    value;  // B0
};

struct Object_1427ca1a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner_1427ca1a0* inner;  // 58

    void BSLightingShaderProperty_SetRimLightPower(float a_value);
};

void Object_1427ca1a0::BSLightingShaderProperty_SetRimLightPower(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_1427ca1a0

// @f4 0x1427ca1a0
// BSLightingShaderProperty::SetRootName   bslightingshaderproperty.h:529
namespace f4m_1427ca1b0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
};

void BSFixedString_op_assign(void*);

void BSLightingShaderProperty_SetRootName(Object* apArg1)
{
    BSFixedString_op_assign(&apArg1->mc0);
}
}   // namespace f4m_1427ca1b0

// @f4 0x1427ca1b0
// BSLightingShaderProperty::SetSmoothness   bslightingshaderproperty.h:430
namespace f4m_1427ca1c0 {
// BSLightingShaderProperty_SetSmoothness: sets the float at +0x88 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_1427ca1c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    float    value;  // 88
};

struct Object_1427ca1c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner_1427ca1c0* inner;  // 58

    void BSLightingShaderProperty_SetSmoothness(float a_value);
};

void Object_1427ca1c0::BSLightingShaderProperty_SetSmoothness(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_1427ca1c0

// @f4 0x1427ca1c0
// BSEffectShaderProperty::SetSoftFalloffDepth   bseffectshaderproperty.h:245
namespace f4m_1427ca1d0 {
// BSEffectShaderProperty_SetSoftFalloffDepth: sets the float at +0x80 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_1427ca1d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    float    value;  // 80
};

struct Object_1427ca1d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner_1427ca1d0* inner;  // 58

    void BSEffectShaderProperty_SetSoftFalloffDepth(float a_value);
};

void Object_1427ca1d0::BSEffectShaderProperty_SetSoftFalloffDepth(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_1427ca1d0

// @f4 0x1427ca1d0
// BSLightingShaderProperty::SetSpecularColor   bslightingshaderproperty.h:508
namespace f4m_1427ca1e0 {
struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct DestStruct
{
    uint8_t unk00[0x58];
    void* target;
};

struct TargetStruct
{
    uint8_t unk00[0x38];
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

extern "C" void BSLightingShaderProperty_SetSpecularColor(DestStruct* dest, SourceStruct* src)
{
    TargetStruct* target = *(TargetStruct**)((uint8_t*)dest + 0x58);

    target->unk38 = src->unk00;
    target->unk3c = src->unk04;
    target->unk40 = src->unk08;
}
}   // namespace f4m_1427ca1e0

// @f4 0x1427ca1f0
// BSLightingShaderProperty::SetSpecularColorScale   bslightingshaderproperty.h:514
namespace f4m_1427ca200 {
struct Settings {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint32_t unk88;
    float value;
};

struct Owner {
    void BSLightingShaderProperty_SetSpecularColorScale(float value);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Settings* settings;
};

// Stores the value in the owner's settings at 0x8C.
void Owner::BSLightingShaderProperty_SetSpecularColorScale(float value)
{
    settings->value = value;
}
}   // namespace f4m_1427ca200

// @f4 0x1427ca200
// BSLightingShaderProperty::SetSubSurfaceLightRolloff   bslightingshaderproperty.h:542
namespace f4m_1427ca210 {
// BSLightingShaderProperty_SetSubSurfaceLightRolloff: sets the float at +0xAC of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_1427ca210 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint32_t unkA8;  // A8
    float    value;  // AC
};

struct Object_1427ca210 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner_1427ca210* inner;  // 58

    void BSLightingShaderProperty_SetSubSurfaceLightRolloff(float a_value);
};

void Object_1427ca210::BSLightingShaderProperty_SetSubSurfaceLightRolloff(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_1427ca210

// @f4 0x1427ca210
// BSGrassShaderProperty::SetTextureFile   bsgrassshaderproperty.h:70
namespace f4m_1427ca220 {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
};

void BSFixedString_op_assign(void*);

void BSGrassShaderProperty_SetTextureFile(Object* apArg1)
{
    BSFixedString_op_assign(&apArg1->me8);
}
}   // namespace f4m_1427ca220

// @f4 0x1427ca220
// BSLightingShaderProperty::SetTextureSet   bslightingshaderproperty.h:330
namespace f4m_1427ca230 {
class RefObject_1427ca230 {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // slot 1
    volatile long refCount;     // 08
};
struct Data_1427ca230 {
    char pad00[0x78];
    RefObject_1427ca230* object;  // 78
};
struct Owner_1427ca230 {
    char pad00[0x58];
    Data_1427ca230* data;  // 58
};

// Sets the reference-counted object at +0x78 of the data.
void BSLightingShaderProperty_SetTextureSet(Owner_1427ca230* owner, RefObject_1427ca230* object)
{
    Data_1427ca230* data = owner->data;
    RefObject_1427ca230* old = data->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        data->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_1427ca230

// @f4 0x1427ca250
// NiAlphaProperty::SetUnique   nialphaproperty.h:102
namespace f4m_1427ca260 {
// An object with 16-bit flags at +0x28.
struct Flags_1427ca260
{
	void* unk00;             // 00
	void* unk08;             // 08
	void* unk10;             // 10
	void* unk18;             // 18
	void* unk20;             // 20
	unsigned short m_flags;  // 28

	void NiAlphaProperty_SetUnique();
};

// Sets flag 0x4000.
void Flags_1427ca260::NiAlphaProperty_SetUnique()
{
	m_flags |= 0x4000;
}
}   // namespace f4m_1427ca260

// @f4 0x1427ca2c0
// BSLightingShaderProperty::SetWetnessControl_ScreenSpaceReflection   bslightingshaderproperty.h:496
namespace f4m_1427ca2d0 {
struct Target_1427ca2d0
{
    char pad[0xd5];
    uint8_t flag;            // 0xd5
};

struct Obj_1427ca2d0
{
    char pad[0x58];
    Target_1427ca2d0* target;   // 0x58

    void BSLightingShaderProperty_SetWetnessControl_ScreenSpaceReflection(uint8_t value);
};

void Obj_1427ca2d0::BSLightingShaderProperty_SetWetnessControl_ScreenSpaceReflection(uint8_t value)
{
    if (value == 1)
        target->flag = value;
}
}   // namespace f4m_1427ca2d0

// @f4 0x142b49be0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142b49bf0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b49bf0

// @f4 0x142b49bf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b49c00 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142b49c00

// @f4 0x142b49c00
// `anonymous namespace'::`dynamic initializer for 'ALPHA_MODE_BLEND_NAMES''   bsshaderdata.cpp:997
namespace f4m_142b49c10 {
extern void* DAT_1438c4b28;
extern void* DAT_1438c4b30;
extern void* DAT_1438c4b38;
extern void* DAT_1438c4b40;
extern void* DAT_1467218d0;
extern void* DAT_1467218d8;
extern void* DAT_1467218e0;
extern void* DAT_1467218e8;

void* init_ALPHA_MODE_BLEND_NAMES()
{
    DAT_1467218d0 = DAT_1438c4b28;
    DAT_1467218d8 = DAT_1438c4b30;
    DAT_1467218e0 = DAT_1438c4b38;
    DAT_1467218e8 = DAT_1438c4b40;
    return DAT_1438c4b40;
}
}   // namespace f4m_142b49c10

// @f4 0x142c07fd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142c07fe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c07fe0

// @f4 0x142c07fe0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c07ff0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142c07ff0
