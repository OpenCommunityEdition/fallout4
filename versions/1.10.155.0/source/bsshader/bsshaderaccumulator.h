#pragma once
#include "bsshader/bsbatchrenderer.h"
#include "bsshader/bsshadermanager.h"
#include "gamebryo/corelibs/nimain/nialphaaccumulator.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSFadeNode;
class BSGeometry;
class BSLight;
class BSRenderPass;
class BSShaderAccumulator;
class BSShaderProperty;
class NiBound;
class NiCamera;
class NiPoint3;
class NiRTTI;
class ShadowSceneNode;
namespace BSGraphics { class OcclusionQuery; }

struct SunOcclusionTest {
    SunOcclusionTest();
    BSGraphics::OcclusionQuery * pOcclusionQuery;  // 0x0
    float fPercentOccluded;  // 0x8
    unsigned int uiPixelCount;  // 0xc
    unsigned int uiFrameCount;  // 0x10
    bool bWaiting;  // 0x14
};

class BSShaderAccumulator : public NiAlphaAccumulator {
public:
    enum WATER_SIDE {
        ABOVE_WATER,
        BELOW_WATER,
    };
    typedef bool (*REGISTEROBJECTFUNC)(BSShaderAccumulator *, BSGeometry *, BSShaderProperty *);
    typedef void (*FINISHACCUMULATINGFUNC)(BSShaderAccumulator *);
    virtual void FinishAccumulatingPreResolveDepth();
    virtual void FinishAccumulatingPostResolveDepth();
    virtual const NiRTTI * GetRTTI() const;
    BSShaderAccumulator(BATCHRENDERER_CREATION_MODE aeBatchRendererCreationType);
    virtual ~BSShaderAccumulator();
    virtual void StartAccumulating(const NiCamera * apCamera);
    virtual bool RegisterObject(BSGeometry * apGeometry);
    virtual void FinishAccumulating();
    static bool RegisterObject_Standard(BSShaderAccumulator * apAccumulator, BSGeometry * apGeometry, BSShaderProperty * apShaderProp);
    static bool RegisterObject_Interface(BSShaderAccumulator *, BSGeometry *, BSShaderProperty *);
    static bool RegisterObject_Frozen(BSShaderAccumulator *, BSGeometry *, BSShaderProperty *);
    static bool RegisterObject_ScreenSplatter(BSShaderAccumulator * apAccumulator, BSGeometry * apGeometry, BSShaderProperty * apShaderProp);
    static bool RegisterObject_LocalMap(BSShaderAccumulator * apAccumulator, BSGeometry * apGeometry, BSShaderProperty * apShaderProp);
    static bool RegisterObject_ShadowMapOrMask(BSShaderAccumulator * apAccumulator, BSGeometry * apGeometry, BSShaderProperty * apShaderProp);
    static bool RegisterObject_LODOnly(BSShaderAccumulator * apAccumulator, BSGeometry * apGeometry, BSShaderProperty * apShaderProp);
    static bool RegisterObject_VatsMask(BSShaderAccumulator * apAccumulator, BSGeometry * apGeometry, BSShaderProperty * apShaderProp);
    static bool RegisterObject_VatsQuery(BSShaderAccumulator * apAccumulator, BSGeometry * apGeometry, BSShaderProperty * apShaderProp);
    static bool RegisterObject_OcclusionMap(BSShaderAccumulator * apAccumulator, BSGeometry * apGeometry, BSShaderProperty * apShaderProp);
    static void IncrementPerGeomStats(BSShaderAccumulator * apAccumulator, BSRenderPass * apPass);
    static void FinishAccumulating_Standard(BSShaderAccumulator * apAccumulator);
    static void FinishAccumulating_Standard_PreResolveDepth(BSShaderAccumulator * apAccumulator);
    static void FinishAccumulating_Standard_PostResolveDepth(BSShaderAccumulator * apAccumulator);
    void RenderZPrepass();
    void RenderOpaqueDecals();
    void RenderBlendedDecals();
    static void FinishAccumulating_ScreenSplatter(BSShaderAccumulator * apAccumulator);
    static void FinishAccumulating_ShadowMapOrMask(BSShaderAccumulator * apAccumulator);
    static void FinishAccumulating_LODOnly(BSShaderAccumulator * apAccumulator);
    static void FinishAccumulating_VatsMask(BSShaderAccumulator * apAccumulator);
    static void FinishAccumulating_VatsMaskDebug(BSShaderAccumulator * apAccumulator);
    static void FinishAccumulating_VatsQuery(BSShaderAccumulator * apAccumulator);
    static void FinishAccumulating_OcclusionMap(BSShaderAccumulator * apAccumulator);
    void Set1stPerson(bool ab1stPerson);
    bool Q1stPerson() const;
    void SetRenderDecals(bool abRenderDecals);
    bool QRenderDecals() const;
    void SetZPrePass(bool abZPrePass);
    bool QZPrePass() const;
    void ClearDebugStats();
    void ClearRenderPasses();
    unsigned int GetRefractivePassCount();
    bool RenderNormals(NiCamera * ap1stPersonCamera, float af1stPersonNear, float af1stPersonFar, float afNear, float afFar);
    void ClearGroupPasses(int aeGroup, bool abFreePasses);
    static void ToggleRefractionDebugTexture();
    virtual void StartGroupingAlphas(const NiBound & aBound, bool abZPrePass);
    virtual void StopGroupingAlphas();
    bool IsGroupingAlphas();
    bool IsAlphaGroupZPrePass();
    void DoSunOcclusionQueury(BSGeometry * apSunGeometry, unsigned int aiTestNumber, NiCamera * apCamera);
    void ResetSunOcclusion();
    float GetStoredSunOcclustionPercent();
    unsigned int GetSunOcclusionPixelCount();
    void ClearSunQueries();
    void ClearBloodSplatter();
    void ClearEffectPasses();
    static void SetRunBoundingSphereTests(bool abEnable, bool abReset);
    static void SetDisplayBoundingSpheres(bool abShow);
    ShadowSceneNode * GetShadowSceneNode() const;
    void SetShadowSceneNode(ShadowSceneNode * apShadowSceneNode);
    const NiCamera * GetCamera() const;
    void RenderAllBatches();
    void RenderBatches(int aiShader, bool abAlphaPass, int aeGroup);
    void RenderBatchesInOrder(int aiShader, bool abAlphaPass);
    void ClearActivePasses(bool abForce);
    void RenderGeometryGroup(unsigned int auiGeometryGroup, bool abAlphaPass);
    void SortAlphaPasses();
    bool QPassesWithinRange(int aiShader, unsigned int auiStartRange, unsigned int auiEndRange);
    bool GetPassesInGroup(int aiGroup);
    BSShaderManager::etRenderMode GetRenderMode();
    void SetRenderMode(BSShaderManager::etRenderMode aeRenderMode);
    void SetShadowLight(BSLight * apLight);
    BSLight * GetShadowLight();
    NiColorA QSilhouetteColor();
    void SetSilhouetteColor(const NiColorA & aColor);
    static void SetSimpleWaterMode(bool abEnable);
    static bool QSimpleWaterMode();
    BSBatchRenderer * QBatchRenderer();
    unsigned int QDepthPassIndex() const;
    void SetDepthPassIndex(unsigned int auiIndex);
    void GetDebugStats(unsigned int & auiGeom, unsigned int & auiTri, unsigned int & auiPass, unsigned int & auiPassTri, unsigned int & auiMemory);
    void GetGroupDebugStats(unsigned int & auiSkinnedTri, unsigned int & auiTreeTri, unsigned int & auiBlendedTri, unsigned int & auiDistantLODTri);
    void GetFadeNodeDebugStats(const BSFadeNode *, unsigned int &, unsigned int &);
    void SetEyePosition(const NiPoint3 & aPosition);
    const NiPoint3A & QEyePosition() const;
protected:
    void EvaluateSunOcclusionResults(unsigned int aiTestNumber);
public:
    void RenderAlphaGeometry();
protected:
    void RenderStencilAboveWater();
public:
    static const NiRTTI ms_RTTI;
    static bool (*pRegisterObjectFunc[39])(BSShaderAccumulator *, BSGeometry *, BSShaderProperty *);
    static bool (*RegisterObjectCurrent)(BSShaderAccumulator *, BSGeometry *, BSShaderProperty *);
    static void (*pFinishAccumulatingFunc[39])(BSShaderAccumulator *);
    static void (*FinishAccumulatingCurrent)(BSShaderAccumulator *);
protected:
    static bool bSimpleWaterMode;
    static bool bShowRefractionDebugTexture;
    static bool bRunBoundingSphereOcclusion;
    static bool bResetBoundingSphereOcclusion;
    static bool bShowBoundingSpheres;
    unsigned int uiSunPixelCount;  // 0x58
    bool bWaitingForSunQueury;  // 0x5c
    float fPercentSunOccludedStored;  // 0x60
    SunOcclusionTest pSunTests[3];  // 0x68
    bool b1stPerson;  // 0xb0
    bool bZPrePass;  // 0xb1
    NiColorA kSilhouetteColor;  // 0xb4
    bool bRenderDecals;  // 0xc4
    BSBatchRenderer BatchRenderer;  // 0xc8
    unsigned int uicurrentPass;  // 0x548
    unsigned int icurrentBucket;  // 0x54c
    bool bcurrentActiveA;  // 0x550
    ShadowSceneNode * pActiveShadowSceneNode;  // 0x558
    BSShaderManager::etRenderMode eRenderMode;  // 0x560
    NiPointer<BSLight> spShadowLight;  // 0x568
    NiPoint3A kEyePosition;  // 0x570
    unsigned int uiDepthPassIndex;  // 0x580
};
