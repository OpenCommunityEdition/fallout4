#pragma once
#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/bsshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicolor.h"

class BSGeometry;
class BSLightingShaderMaterialBase;
class BSLightingShaderProperty;
class BSRenderPass;
class BSShaderAccumulator;
class BSShaderData;
class BSTArrayHeapAllocator;
class BSTextureSet;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiColor;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;
class NiTexture;
struct D3DXMATRIX;
template <class T, class U> class BSTArray;

class BSLightingShaderProperty : public BSShaderProperty {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSLightingShaderProperty * pDest, NiCloningProcess & arCloneData);
    static NiObject * CreateObject();
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject *);
    virtual void PostLinkObject(NiStream & kStream);
    BSLightingShaderProperty();
    virtual ~BSLightingShaderProperty();
    virtual int QShader() const;
    static void InitINISettings();
    virtual bool SetupGeometry(BSGeometry * apGeometry);
    virtual NiTexture * GetBaseTexture() const;
    void MakeValidForRendering(BSGeometry * apGeometry);
    virtual void ClearUnusedMaterialValues();
    virtual bool CanMerge(const BSShaderProperty * apProp) const;
    BSGraphics::TextureAddressMode QClampMode() const;
    void SetClampNI(BSGraphics::TextureAddressMode aeClampMode);
    NiTexture * QDiffuseTexture() const;
    NiTexture * QNormalTexture() const;
    void SetDiffuseTexture(NiTexture * apTexture);
    void SetNormalTexture(NiTexture * apTexture);
    void SetTextureSet(BSTextureSet * apTextureSet);
    void SetLandscapeTextureSet(unsigned int aiIndex, BSTextureSet * apTexSet, BSShaderData & shaderData);
    void LoadTextureSet(const char * apcfilename);
    static BSLightingShaderProperty * FindPerPixelLighting(NiNode * apNode);
    static BSLightingShaderProperty * FindPerPixelLighting_Recurse(NiNode * apNode);
    virtual float QMaterialAlpha() const;
    float QSmoothness() const;
    float QFresnelPower() const;
    float QWetnessControl_SpecScale() const;
    float QWetnessControl_SpecPowerScale() const;
    float QWetnessControl_SpecMin() const;
    float QWetnessControl_EnvMapScale() const;
    float QWetnessControl_FresnelPower() const;
    float QWetnessControl_Metalness() const;
    NiColor GetSpecularColor() const;
    float QEnvmapScale() const;
    float QRefractionPower() const { return pMaterial[2].kTexCoordOffset[1].x; }
    const NiColor & QTintColor() const;
    const NiColorA & QLandBlendParams() const;
    float GetTerrainTexOffsetX() const;
    float GetTerrainTexOffsetY() const;
    float GetTerrainTexFade() const;
    const NiColorA & QGlitterParams() const;
    const NiColorA & QSparkleParams() const;
    float GetSubSurfaceLightRolloff() const;
    float GetRimLightPower() const;
    virtual void SetMaterialAlpha(float afAlpha);
    void SetSmoothness(float afSmoothness);
    void SetFresnelPower(float afFresnelPower);
    void SetWetnessControl_SpecScale(float afWetnessControl_SpecScale);
    void SetWetnessControl_SpecPowerScale(float afWetnessControl_SpecPowerScale);
    void SetWetnessControl_SpecMin(float afWetnessControl_SpecMin) {
        if (afWetnessControl_SpecMin != -1.0f)
            *reinterpret_cast<float *>(&pMaterial[2].uiHashKey) = afWetnessControl_SpecMin;
    }
    void SetWetnessControl_EnvMapScale(float afWetnessControl_EnvMapScale) {
        if (afWetnessControl_EnvMapScale != -1.0f)
            *reinterpret_cast<float *>(&pMaterial[2].uiUniqueCode) = afWetnessControl_EnvMapScale;
    }
    void SetWetnessControl_FresnelPower(float afWetnessControl_FresnelPower);
    void SetWetnessControl_Metalness(float afWetnessControl_Metalness);
    void SetWetnessControl_ScreenSpaceReflection(bool abWetnessControl_ScreenSpaceReflection);
    void SetSpecularColor(const NiColor & akColor);
    void SetSpecularColorScale(float afScale);
    void SetEmitColorScale(float afScale) { fEmitColorScale = afScale; }
    void SetRefractionPower(float afRefractionPower);
    void SetRootName(const BSFixedString & afRootName) { rootName = afRootName; }
    void SetParallaxOccMaxPasses(unsigned int);
    void SetParallaxOccScale(float);
    void SetLandBlendParams(const NiColorA &);
    void SetTerrainTexParams(float, float, float);
    void SetSubSurfaceLightRolloff(float afRolloff);
    void SetRimLightPower(float afPower);
    void SetBackLightPower(float afPower);
    NiColor GetEmitColor() const;
    NiColor * QEmitColorPtr() const { return pEmitColor; }
    float QEmitColorScale() const { return fEmitColorScale; }
    virtual const BSFixedString & GetRootName() const;
    void SetEmitColor(const NiColor & akColor) {
        NiColor *pEmitColor2 = pEmitColor;
        *pEmitColor2 = akColor;
    }
    void ReplaceEmitColor(NiColor * apColor);
    static void SetRefractionRecurse(NiAVObject * apObject, bool abEnable, float afRefractionPower, bool abTinted);
    float QSpecularLODFade() const { return fSpecularLODFade; }
    float QEnvmapLODFade() const { return fEnvmapLODFade; }
    static void SetSpecularLODFadeStart(float);
    static void SetSpecularLODFadeEnd(float);
    static void SetEnvmapLODFadeStart(float);
    static void SetEnvmapLODFadeEnd(float);
    static void SetDecalLODFadeStart(float);
    static void SetDecalLODFadeEnd(float);
    static void SetEyeEnvmapLODEnd(float);
    const D3DXMATRIX & QModelSpaceProjection() const;
    const NiColorA & QProjectedUVParams() const { return kProjectedUVParams; }
    void SetProjectedUVParams(const NiColorA & akParams) {
        kProjectedUVParams.r = akParams.r;
        kProjectedUVParams.g = akParams.g;
        kProjectedUVParams.b = akParams.b;
        kProjectedUVParams.a = akParams.a;
    }
    const NiColorA & QProjectedUVColor() const { return kProjectedUVColor; }
    void SetProjectedUVColor(const NiColorA & akColor) {
        kProjectedUVColor.r = akColor.r;
        kProjectedUVColor.g = akColor.g;
        kProjectedUVColor.b = akColor.b;
        kProjectedUVColor.a = akColor.a;
    }
    void SetForcedDarkness(float afDarkness) { fForcedDarkness = afDarkness; }
    float QForcedDarkness() const;
    unsigned int DetermineBaseTechnique(BSGeometry * apGeom) const;
    virtual unsigned int DetermineUtilityShaderDecl() const;
    virtual BSShaderProperty::RenderPassArray * GetRenderPasses(BSGeometry * apGeom, unsigned int auiRenderMode, BSShaderAccumulator * apAccumulator);
    void GetRenderPasses_Forward(BSGeometry * apGeom, unsigned int auiRenderMode, BSShaderAccumulator * apAccumulator);
    virtual BSShaderProperty::RenderPassArray * GetRenderPasses_ShadowMapOrMask(BSGeometry * apGeom, unsigned int auiRenderMode, BSShaderAccumulator * apAccumulator);
    virtual BSShaderProperty::RenderPassArray * GetRenderPasses_LocalMap(BSGeometry *, unsigned int, BSShaderAccumulator *);
    virtual BSRenderPass * GetRenderDepthPass(BSGeometry * apGeom);
    virtual BSRenderPass * CreateVatsMaskRenderPass(BSGeometry * apGeom);
    static unsigned int AddToDebugTintTable(const NiColor & aColor);
    unsigned int QDebugTintIndex() const;
    const NiColor & QDebugTintColor() const;
    void SetDebugTintIndex(unsigned int);
    const unsigned short QStencilRef() const { return uiStencilRef; }
    void SetStencilRef(unsigned short auiValue) { uiStencilRef = auiValue; }
    void UpdateStencilRef(unsigned short auiValue);
    virtual bool AcceptsEffectData() const;
    virtual int ForEachTexture(BSShaderProperty::ForEachVisitor & arVisitor);
    const BSLightingShaderMaterialBase * QLightingShaderMaterial() const;
    BSLightingShaderMaterialBase * QWritableLightingShaderMaterial();
    unsigned int ComputeCRC32(NiAlphaProperty * apAlphaProperty) const;
protected:
    virtual unsigned int GetMaterialType() const { return 2; }
private:
    virtual void DoClearRenderPasses();
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
private:
#endif
public:
    static const NiRTTI ms_RTTI;
protected:
    static BSTArray<NiColor, BSTArrayHeapAllocator> DebugTintColorTableS;
    static float fSpecularLODFadeStart;
    static float fSpecularLODFadeEnd;
    static float fEnvmapLODFadeStart;
    static float fEnvmapLODFadeEnd;
    static float fDecalLODFadeStart;
    static float fDecalLODFadeEnd;
    static float fEyeEnvmapLODEnd;
    NiColorA kProjectedUVParams;  // 0x70
    NiColorA kProjectedUVColor;  // 0x80
    BSShaderProperty::RenderPassArray kDepthMapRenderPassListA[3];  // 0x90
    BSRenderPass * pDepthRenderPass;  // 0xa8
    BSShaderProperty::RenderPassArray kForwardPassList;  // 0xb0
    NiColor * pEmitColor;  // 0xb8
    BSFixedString rootName;  // 0xc0
    float fEmitColorScale;  // 0xc8
    float fForcedDarkness;  // 0xcc
    float fSpecularLODFade;  // 0xd0
    float fEnvmapLODFade;  // 0xd4
    unsigned int uiBaseTechniqueID;  // 0xd8
    unsigned int ClearCommandBufferCount;  // 0xdc
    unsigned short usDebugTintIndex;  // 0xe0
    unsigned short uiStencilRef;  // 0xe2
#ifdef BETAVERSION
public:
    void CheckForMultipleUniqueFeatures(const char *apObjectName, const char *apGeometryName) const;
#endif
};
