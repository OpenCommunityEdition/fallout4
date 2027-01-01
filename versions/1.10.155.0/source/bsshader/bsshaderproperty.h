#pragma once
#include "bscore/bsnonreentrantspinlock.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshadermaterial.h"
#include "gamebryo/corelibs/nimain/nishadeproperty.h"

class BSEffectShaderData;
class BSFixedString;
class BSGeometry;
class BSLight;
class BSRenderPass;
class BSShader;
class BSShaderAccumulator;
class BSShaderProperty;
class BSShaderPropertyLightData;
class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiPoint2;
class NiRTTI;
class NiStream;
class NiTexture;

class BSShaderProperty : public NiShadeProperty {
public:
    enum etAccumulationHint {
        BSSP_HINT_NORMAL,
        BSSP_HINT_SORT,
        BSSP_HINT_GROUP_OPAQUE_DECAL,
        BSSP_HINT_GROUP_BLENDED_DECAL,
        BSSP_HINT_GROUP_DEBUG_DECAL,
        BSSP_HINT_GROUP_REFRACT,
        BSSP_HINT_GROUP_1STPERSONNOREFRACT,
        BSSP_HINT_GROUP_LODLAND,
        BSSP_HINT_GROUP_LODOBJECTS,
        BSSP_HINT_GROUP_FADING,
        BSSP_HINT_SCREENDOOR_ALPHA,
        BSSP_HINT_GROUP_LOW_ANISO,
        BSSP_HINT_GROUP_MULTI_INDEX,
        BSSP_HINT_GROUP_UNDERWATER_FOG,
        BSSP_HINT_GROUP_SSLR,
        BSSP_HINT_GROUP_SSLR_WATER_DISPLACEMENT,
        BSSP_HINT_GROUP_ZONLY,
        BSSP_HINT_GROUP_NO_SHADOW,
        BSSP_HINT_GROUP_POSTZONLY,
        BSSP_HINT_GROUP_SKYCLOUDS,
        BSSP_HINT_GROUP_SKYCLOUDS_OBJECT,
        BSSP_HINT_SUBINDEX_DISABLE,
        BSSP_HINT_GROUP_SMOOTHALPHATEST,
        BSSP_HINT_GROUP_SUNGLARE,
        BSSP_HINT_BLOOD_SPLATTER,
        BSSP_HINT_Z_PRE_PASS,
        BSSP_HINT_ALPHA_TEST_Z_PRE_PASS,
        BSSP_HINT_GROUP_WATER_STENCIL_DISPLACEMENT,
        BSSP_HINT_GROUP_WATER_STENCIL,
        BSSP_HINT_GROUP_WATER_DEPTH,
    };
    enum TextureTypeEnum {
        TEXTYPE_DIFFUSE,
        TEXTYPE_BASE = 0,
        TEXTYPE_NORMAL,
        TEXTYPE_GLOSS = 1,
        TEXTYPE_GLOW,
        TEXTYPE_HAIR_LAYER = 2,
        TEXTYPE_HEIGHT,
        TEXTYPE_LOOKUP = 3,
        TEXTYPE_ENV,
        TEXTYPE_WRINKLES,
        TEXTYPE_MULTILAYER,
        TEXTYPE_SMOOTHSPEC,
        TEXTYPE_DISPLACEMENT,
        TEXTYPE_NOISE,
        TEXTYPE_COUNT,
    };
    class ForEachVisitor {
    public:
        virtual ~ForEachVisitor() {}
        virtual int operator()(NiTexture *) = 0;
        ForEachVisitor() {}
    };
    class RenderPassArray {
    public:
        RenderPassArray() : pPassList(0) {}
        ~RenderPassArray() { Clear(); }
        void Clear();
        void ClearAfter(BSRenderPass * apStart);
        bool IsEmpty() const { return !pPassList; }
        void AddHead(BSRenderPass * apPass);
        BSRenderPass * Add(BSShader * apShader, BSShaderProperty * apShaderProperty, BSGeometry * apGeometry, unsigned int auiPassEnum, unsigned char aucNumLights, BSLight * apSceneLight, BSLight * apSceneLight1, BSLight * apSceneLight2, BSLight * apSceneLight3);
        BSRenderPass * Replace(BSRenderPass * apPass, BSShader * apShader, BSShaderProperty * apShaderProperty, BSGeometry * apGeometry, unsigned int auiPassEnum);
        BSRenderPass * MoveHeadToOtherArray(BSShaderProperty::RenderPassArray * apOtherArray);
        BSRenderPass * QHead() const { return pPassList; }
        unsigned int CountSize() const;
    private:
        BSRenderPass * pPassList;  // 0x0
    };
    enum EShaderPropertyFlag {
        BSSP_SPECULAR,
        BSSP_SKINNED,
        BSSP_FLAG_TEMP_REFRACTION,
        BSSP_VERTEX_ALPHA,
        BSSP_GRAYSCALE_TO_PALETTE_COLOR,
        BSSP_GRAYSCALE_TO_PALETTE_ALPHA,
        BSSP_FALLOFF,
        BSSP_ENVMAP,
        BSSP_FLAG_RGB_FALLOFF,
        BSSP_FLAG_CAST_SHADOWS,
        BSSP_FLAG_FACE,
        BSSP_FLAG_UI_MASK_RECTS,
        BSSP_FLAG_MODELSPACENORMALS,
        BSSP_FLAG_REFRACTION_CLAMP,
        BSSP_FLAG_MULTI_TEXTURE_LANDSCAPE,
        BSSP_FLAG_REFRACTION,
        BSSP_FLAG_REFRACTION_FALLOFF,
        BSSP_FLAG_EYEREFLECT,
        BSSP_FLAG_HAIRTINT,
        BSSP_FLAG_SCREENDOOR_ALPHA_FADE,
        BSSP_FLAG_LOCALMAP_CLEAR,
        BSSP_FLAG_SKIN_TINT,
        BSSP_FLAG_OWN_EMIT,
        BSSP_FLAG_PROJECTED_UV,
        BSSP_FLAG_MULTIPLE_TEXTURES,
        BSSP_FLAG_TESSELLATE,
        BSSP_FLAG_DECAL,
        BSSP_FLAG_DYNAMIC_DECAL,
        BSSP_FLAG_CHARACTER_LIGHT,
        BSSP_FLAG_EXTERNAL_EMITTANCE,
        BSSP_FLAG_SOFT_EFFECT,
        BSSP_FLAG_ZBUFFER_TEST,
        BSSP_FLAG_ZBUFFER_WRITE,
        BSSP_FLAG_LOD_LANDSCAPE,
        BSSP_FLAG_LOD_OBJECTS,
        BSSP_FLAG_NOFADE,
        BSSP_FLAG_TWO_SIDED,
        BSSP_FLAG_VERTEXCOLORS,
        BSSP_FLAG_GLOWMAP,
        BSSP_FLAG_TRANSFORM_CHANGED,
        BSSP_FLAG_DISMEMBERMENT_MEATCUFF,
        BSSP_FLAG_TINT,
        TGSP_FLAG_VERTEX_LIGHTING,
        TGSP_FLAG_UNIFORM_SCALE,
        TGSP_FLAG_FIT_SLOPE,
        TGSP_FLAG_BILLBOARD,
        BSSP_FLAG_LOD_LAND_BLEND,
        BSSP_FLAG_DISMEMBERMENT,
        BSSP_FLAG_WIREFRAME,
        BSSP_FLAG_WEAPON_BLOOD,
        BSSP_FLAG_HIDE_ON_LOCAL_MAP,
        BSSP_FLAG_PREMULT_ALPHA,
        BSSP_FLAG_VATS_TARGET,
        BSSP_FLAG_ANISOTROPIC_LIGHTING,
        BSSP_FLAG_SKEW_SPECULAR_ALPHA,
        BSSP_FLAG_MENU_SCREEN,
        BSSP_FLAG_MULTI_LAYER_PARALLAX,
        BSSP_FLAG_ALPHA_TEST,
        BSSP_FLAG_INVERTED_FADE_PATTERN,
        BSSP_FLAG_VATS_TARGET_DRAW_ALL,
        BSSP_FLAG_PIPBOY_SCREEN,
        BSSP_FLAG_TREE_ANIM,
        BSSP_FLAG_EFFECT_LIGHTING,
        BSSP_FLAG_REFRACTION_WRITES_DEPTH,
        BSSP_FLAG_COUNT,
    };
    virtual BSShaderProperty::RenderPassArray * GetRenderPasses(BSGeometry *, unsigned int, BSShaderAccumulator *) = 0;
    virtual BSShaderProperty::RenderPassArray * GetRenderPasses_ShadowMapOrMask(BSGeometry *, unsigned int, BSShaderAccumulator *);
    virtual BSShaderProperty::RenderPassArray * GetRenderPasses_LocalMap(BSGeometry *, unsigned int, BSShaderAccumulator *);
    virtual BSRenderPass * CreateVatsMaskRenderPass(BSGeometry *) { return 0; }
    virtual unsigned short GetNumberofPasses(BSGeometry * apGeom) { return 1; }
    virtual BSRenderPass * GetRenderDepthPass(BSGeometry *) { return 0; }
    virtual bool CanMerge(const BSShaderProperty * apProp) const;
#ifdef BETAVERSION
    virtual unsigned __int64 Compare(const BSShaderProperty &) const;
    virtual bool DiffToString(const BSShaderProperty &, unsigned __int64, char *, unsigned int) const;
#endif
    virtual void SetMaterialAlpha(float) {}
    virtual float QMaterialAlpha() const { return 1.0f; }
    virtual const BSFixedString & GetRootName() const;
    virtual int ForEachTexture(BSShaderProperty::ForEachVisitor &) { return 1; }
    virtual int QShader() const { return 0; }
    virtual void ClearUnusedMaterialValues() {}
    virtual BSShaderProperty * ClarifyShader(BSGeometry *, bool, bool) { return 0; }
    virtual NiTexture * GetBaseTexture() const { return 0; }
    virtual BSShaderProperty::RenderPassArray * GetWaterFogPassList(BSGeometry *) { return 0; }
    virtual bool AcceptsEffectData() const { return false; }
    virtual void PrecacheTextures() {}
protected:
    virtual unsigned int DetermineUtilityShaderDecl() const { return 0; }
    virtual unsigned int GetMaterialType() const { return 0; }
private:
    virtual void DoClearRenderPasses();
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSShaderProperty * pDest, NiCloningProcess & arCloneData);
    void LoadBinary(NiStream & kStream, BSShaderMaterial * apMaterial);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject *);
    static NiObject * CreateObject();
    virtual void PostLinkObject(NiStream & kStream);
    BSShaderProperty();
    virtual ~BSShaderProperty();
    virtual bool SetupGeometry(BSGeometry *);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    const BSShaderProperty::RenderPassArray * QRenderPasses() const { return &kRenderPassList; }
    BSShaderProperty::RenderPassArray * GetDebugRenderPasses(BSGeometry * apGeom, unsigned int auiRenderMode);
    BSShaderProperty::RenderPassArray * GetSilhouetteRenderPass(BSGeometry * apGeom);
    bool CompareFlags(BSShaderProperty *);
    bool GetFlag(unsigned int auiFlag) const { return (ulFlags & (1ULL << auiFlag)) > 0; }
    unsigned int GetTwoSidedBatchRendererFlag() const;
    void SetFlags(unsigned __int64 auiFlags) { ulFlags = auiFlags; }
    unsigned __int64 QFlags() const { return ulFlags; }
    void SetFlag(unsigned int aiFlag, bool abSetFlag);
    void SetFlagNoRenderPassClear(unsigned int aiFlag, bool abSetFlag);
protected:
    void SetAlpha(float afAlpha);
public:
    float GetAlpha() const { return fAlpha; }
    float GetFadeAlpha() const;
    float GetMeshLODFadeAlpha() const;
    void SetFadeNode(BSFadeNode * apFadeNode) { pFadeNode = apFadeNode; }
    const BSFadeNode * QFadeNode() const { return pFadeNode; }
    BSFadeNode * GetFadeNode() const { return pFadeNode == BSFadeNode::spNullFadeNode ? 0 : pFadeNode; }
    float GetFadeNodeLODLevel() const;
    void SetLODFade(float afLODFade) { fLODFade = afLODFade; }
    const BSEffectShaderData * QEffectShaderData() const { return pEffectData; }
    void SetEffectShaderData(BSEffectShaderData * apData);
    BSShaderPropertyLightData * QLightData();
    const BSShaderPropertyLightData * QLightData() const;
    void InvalidateRenderPasses() { iLastRenderPassState = 0x7FFFFFFF; }
    void ClearRenderPasses();
    void DeepCopyMaterial() { SetMaterial(pMaterial, true); }
    bool MakeUnique() {
        bool bResult = pMaterial->uiUniqueCode == 0;
        if (bResult)
            SetMaterial(pMaterial, true);
        return bResult;
    }
    void SetMaterial(BSShaderMaterial * apMaterial, bool abUnique);
    void SetPreRegisteredMaterial(BSShaderMaterial * apMaterial);
    const BSShaderMaterial * QMaterial() const { return pMaterial; }
    BSShaderMaterial * GetWritableMaterial() { return pMaterial; }
    const NiPoint2 & QTexCoordOffset() const { return pMaterial->QTexCoordOffset(); }
    void SetTexCoordOffset(const NiPoint2 & aOffset);
    const NiPoint2 & QTexCoordScale() const;
    void SetTexCoordScale(const NiPoint2 & aScale) {
        pMaterial->kTexCoordScale[0] = aScale;
        pMaterial->kTexCoordScale[1] = aScale;
    }
    static void ToggleMotionBlurRecurse(NiAVObject * apObject);
    static void SetMotionBlurRecurse(NiAVObject * apObject, bool abMotionBlur);
    static bool SetFlagRecurse(NiAVObject * apObject, BSShaderProperty::EShaderPropertyFlag aeFlag, bool abEnable, bool abLightingShaderOnly, BSShaderProperty::EShaderPropertyFlag aDontSetFlag);
    static void ClearDebugStats() {}
    static void GetDebugStats(unsigned int & auiNewRenderPassCount) {}
    void SetLastAccumTime(unsigned int auiTime) { uiLastAccumTime = auiTime; }
    unsigned int QLastAccumTime() const { return uiLastAccumTime; }
    void SetMotionBlurred(bool abIsMotionBlurred);
    bool QCanBeAffectedByLight(BSLight * apLight) const;
protected:
    static int MakePassState(unsigned int auiShadowAccumFlags, unsigned int auiRenderMode) {
        return auiRenderMode << 8 | auiShadowAccumFlags;
    }
    static bool ProcessFadingLODFeature(float afCurrentLod, float afPreviousLOD, float afFadeStart, float afFadeEnd, float & afFadeAmount, int & aiLastRenderPassState);
    static bool ProcessFadingLODFeature(float afCurrentLod, float afFadeStart, float afFadeEnd, float & afFadeAmount);
    static bool ProcessLODFeature(float afCurrentLod, float afPreviousLOD, float afEnd, int & aiLastRenderPassState);
public:
    static const NiRTTI ms_RTTI;
    static BSFadeNode * pIsolateFadeNode;
    static float fDepthBiasUnit;
    static const int CLEAR_RENDER_PASS_STATE;
    float fAlpha;  // 0x28
    int iLastRenderPassState;  // 0x2c
protected:
    unsigned __int64 ulFlags;  // 0x30
    BSShaderProperty::RenderPassArray kRenderPassList;  // 0x38
    BSShaderProperty::RenderPassArray kDebugRenderPassList;  // 0x40
    BSFadeNode * pFadeNode;  // 0x48
    BSEffectShaderData * pEffectData;  // 0x50
    BSShaderMaterial * pMaterial;  // 0x58
    unsigned int uiLastAccumTime;  // 0x60
    float fLODFade;  // 0x64
    BSNonReentrantSpinLock ClearRenderPassesLock;  // 0x68
#ifdef BETAVERSION
public:
    static const char *GetFlagString(unsigned int auiFlagNum);
#endif
};
