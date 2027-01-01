#pragma once
#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bseffectshadermaterial.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

class BSEffectShaderMaterial;
class BSEffectShaderProperty;
class BSFixedString;
class BSGeometry;
class BSParticleShaderCubeEmitter;
class BSRenderPass;
class BSShaderAccumulator;
class BSShaderNoLightingProperty;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiColor;
class NiColorA;
class NiObject;
class NiRTTI;
class NiStream;

class BSEffectShaderProperty : public BSShaderProperty {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSEffectShaderProperty * pDest, NiCloningProcess & arCloneData);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    virtual void PostLinkObject(NiStream & kStream);
    BSEffectShaderProperty(BSShaderNoLightingProperty *);
    BSEffectShaderProperty();
    virtual ~BSEffectShaderProperty();
    virtual int QShader() const;
    virtual bool SetupGeometry(BSGeometry * apGeometry);
    virtual BSShaderProperty::RenderPassArray * GetRenderPasses(BSGeometry * apGeom, unsigned int auiRenderMode, BSShaderAccumulator * apAccumulator);
    virtual BSRenderPass * CreateVatsMaskRenderPass(BSGeometry * apGeom);
    virtual void ClearUnusedMaterialValues();
    virtual int ForEachTexture(BSShaderProperty::ForEachVisitor & arVisitor);
    virtual NiTexture * GetBaseTexture() const;
    void LoadTextures(bool abCheckHD);
    NiTexture * QBaseTexture() const;
    void SetBaseTexture(NiTexture *);
    NiTexture * QEnvMap() const;
    NiTexture * QEnvMapMask() const;
    void SetEnvMap(NiTexture * apTex) { QEffectShaderMaterial()->spEnvMap = apTex; }
    void SetEnvMapMask(NiTexture *);
    void SetEnvmapTextureFilename(const BSFixedString & arFilename);
    void SetEnvmapMaskTextureFilename(const BSFixedString & arFilename);
    void SetNormalTextureFilename(const BSFixedString & arFilename);
    NiTexture * QNormalMap();
    void SetNormalMap(NiTexture * apTex) { QEffectShaderMaterial()->spNormalMap = apTex; }
    void SetBaseTextureFilename(const BSFixedString & arFilename);
    NiTexture * QGrayscaleTexture() const;
    void SetGrayscaleTexture(NiTexture *);
    void SetGrayscaleTextureFilename(const BSFixedString & arFilename);
    BSGraphics::TextureAddressMode QClampMode() const;
    void SetClampMode(BSGraphics::TextureAddressMode aeClampMode);
    const NiColorA & QFalloffData() const;
    void SetFalloffData(const NiColorA & aFalloffData);
    const NiColorA & QBaseColor() const;
    float QBaseColorScale() const;
    NiColorA GetBaseColor() const {
        const BSEffectShaderMaterial *pEffectMaterial = QEffectShaderMaterial();
        return NiColorA(pEffectMaterial->kBaseColor.r * pEffectMaterial->fBaseColorScale,
                        pEffectMaterial->kBaseColor.g * pEffectMaterial->fBaseColorScale,
                        pEffectMaterial->kBaseColor.b * pEffectMaterial->fBaseColorScale, pEffectMaterial->kBaseColor.a);
    }
    float QEnvMapScale() const;
    void SetEnvMapScale(const float afScale);
    virtual float QMaterialAlpha() const;
    void SetBaseColor(const NiColor & aBaseColor);
    void SetBaseColor(const NiColorA & aBaseColor);
    void SetBaseColorAlpha(const float afBaseColorAlpha) { QEffectShaderMaterial()->kBaseColor.a = afBaseColorAlpha; }
    void SetBaseColorScale(float afScale);
    virtual void SetMaterialAlpha(float afAlpha) { pMaterial[1].kTexCoordScale[0].x = afAlpha < 0.0f ? 0.0f : afAlpha; }
    void SetSharedMaterialAlpha(float afAlpha) { QEffectShaderMaterial()->kBaseColor.a = afAlpha; }
    float QSoftFalloffDepth() const;
    void SetSoftFalloffDepth(float afDepth);
    void SetLightingInfluence(float afLightingInf);
    void SetEnvmapMinLOD(unsigned int auiEnvmapMinLOD);
    unsigned int QEnvmapMinLOD() const;
    void SetBaseTextureIndex(unsigned int);
    unsigned int QBaseTextureIndex() const;
    static void SetBaseColorRecurse(NiAVObject * apObject, const NiColorA & aBaseColor);
    static void SetBaseColorAlphaRecurse(NiAVObject * apObject, const float afBaseColorAlpha);
    void SetExternalEmitColor(const NiColor * apColor) {
        pExternalEmitColor = apColor;
        SetFlag(62, !apColor);
        iLastRenderPassState = 0x7FFFFFFF;
    }
    void SetEnvCubeEmitter(BSParticleShaderCubeEmitter * apEmitter) { pEnvCubeEmitter = apEmitter; }
    BSParticleShaderCubeEmitter * QEnvCubeEmitter() const { return pEnvCubeEmitter; }
    const NiColor * QExternalEmitColor() const { return pExternalEmitColor; }
    static void SetLightingEnabled(bool abLighting) { bLightingEnabled = abLighting; }
    static bool QLightingEnabled() { return bLightingEnabled; }
    static void SetShadowLightingEnabled(bool abShadowLighting) { bShadowLightingEnabled = abShadowLighting; }
    static bool QShadowLightingEnabled() { return bShadowLightingEnabled; }
    unsigned int DetermineTechniqueID(BSGeometry * apGeom, NiAlphaProperty * apAlpha) const;
protected:
    BSEffectShaderMaterial * QEffectShaderMaterial() { return static_cast<BSEffectShaderMaterial *>(pMaterial); }
    const BSEffectShaderMaterial * QEffectShaderMaterial() const { return static_cast<const BSEffectShaderMaterial *>(pMaterial); }
    virtual unsigned int GetMaterialType() const { return 1; }
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
protected:
    static bool bLightingEnabled;
    static bool bShadowLightingEnabled;
    BSParticleShaderCubeEmitter * pEnvCubeEmitter;  // 0x70
    const NiColor * pExternalEmitColor;  // 0x78
    unsigned int uiBaseTextureIndex;  // 0x80
};
