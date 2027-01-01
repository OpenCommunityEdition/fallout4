#include <string.h>
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsgeometrylistcullingprocess.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsbatchrenderer.h"
#include "bsshader/bsdecalstructuredbuffermanager.h"
#include "bsshader/bsdistantobjectinstancerenderer.h"
#include "bsshader/bslight.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderutil.h"
#include "bsshader/bsshadowdirectionallight.h"
#include "bsshader/bsshadowlight.h"
#include "bsshader/nvgodrays.h"
#include "bsshader/shaders/bsdflightshader.h"
#include "bsshader/shadowscenenode.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "bssystem/bsthreadstages.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nidirectionallight.h"
#include "gamebryo/corelibs/nimain/nifrustum.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "sdk/nvidia/include/gfsdk_ssao.h"

namespace BSGraphics { extern BSGraphics::RenderTargetManager gRenderTargetManager; }
namespace DrawWorld { extern NiCamera *pCamera; }
namespace DrawWorld { extern NiPointer<BSShaderAccumulator> spDraw1stPersonAccum; }
namespace DrawWorld { extern NiPointer<BSShaderAccumulator> spDrawWorldAccum; }
namespace DrawWorld { extern NiPointer<NiCamera> sp1stPersonCamera; }
namespace DrawWorld { extern float f1stPersonFar; }
namespace DrawWorld { extern float f1stPersonNear; }
namespace DrawWorld { extern float fFullFar; }
namespace DrawWorld { extern float fFullNear; }
namespace BSPreCulledObjects { BSTArray<unsigned int> &QPreCulledIDs(); }
namespace BSPreCulledObjects { BSTArray<unsigned int> &QPreCulledRainIDs(); }
namespace BSPreCulledObjects { BSTArray<unsigned int> &QPreCulledShadowIDs(); }
namespace BSPreCulledObjects { BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> *QPreCulledObjects(); }
namespace BSPreCulledObjects { BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> *QPreCulledRainObjects(); }
namespace BSPreCulledObjects { BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> *QPreCulledShadowObjects(); }
namespace BSPreCulledObjects { bool QEnabled(); }
namespace DrawWorld { extern NiCamera *pVisCamera; }
namespace DrawWorld { extern NiPoint3 kRainDirection; }
namespace DrawWorld { extern ShadowSceneNode *pShadowSceneNode; }
namespace DrawWorld { extern bool bRainOcclusion; }
namespace DrawWorld { extern bool bShadows; }
namespace DrawWorld { extern float fRainDistance; }
namespace CullingJob { bool QBatchEnabled(); }
namespace DrawWorld { extern BSCullingGroup kCullingGroup; }
namespace DrawWorld { extern BSTriShape *pSunQueryGeom; }
namespace DrawWorld { extern NVGodrays::MediumSettings kGodrayMediumSettings; }
namespace DrawWorld { extern NVGodrays::PostprocessSettings kGodrayPostSettings; }
namespace DrawWorld { extern void (*OcclusionMapRenderFn)(); }
namespace DrawWorld { void DeferredLightsImpl(); }
namespace NVHBAO { extern GFSDK_SSAO_Context_D3D11 *pAOContext; }
namespace NVHBAO { extern SettingT<INIPrefSettingCollection> bEnable; }
namespace DrawWorld { extern bool bClearMotionBlurTexture; }
namespace DrawWorld { extern unsigned int CompositeThreadStage; }
namespace DrawWorld { extern unsigned int uiScenegraphThreadStage; }
namespace DrawWorld { extern bool b1stPersonEnable; }
namespace DrawWorld { extern unsigned int ui1stPersonThreadStage; }
namespace DrawWorld { void Imagespace(); }
namespace DrawWorld { void End(); }
namespace DrawWorld { extern NiPoint3 k1stPersonCameraLocation; }
namespace DrawWorld { extern float fAdjustedWorldFOV; }
namespace DrawWorld { extern float fAdjusted1stPersonFOV; }
namespace DrawWorld { extern float fCellAppTime; }
namespace DrawWorld { extern float fFarDistance; }
namespace DrawWorld { extern float fPathingDebugZBias; }
namespace DrawWorld { extern float fNearDistance; }
namespace DrawWorld { extern int iDestination; }
namespace DrawWorld { extern bool b1stPersonInWorld; }
namespace DrawWorld { extern bool bUpdateFOV; }
namespace DrawWorld { extern bool bRenderingMenuBG; }
namespace DrawWorld { extern bool bWaterEnable; }
namespace DrawWorld { extern bool bFixedWorld; }
namespace DrawWorld { extern bool bScreenSplatter; }
namespace DrawWorld { extern void (*LandscapeCullFunc)(); }
namespace DrawWorld { extern void (*Interface3DRenderFn)(unsigned int); }
namespace DrawWorld { extern void (*Interface3DPostAARenderFn)(unsigned int); }
namespace DrawWorld { extern void (*CompanionLocalMapRenderFn)(); }
namespace DrawWorld { extern bool bTiledLighting; }
namespace DrawWorld { extern bool AnyActorsVisible; }
namespace DrawWorld { extern NiPointer<BSShaderAccumulator> spScreenSplatterAccum; }
namespace BSGraphics { extern RenderTargetManager gRenderTargetManager; }
namespace BSGraphics { extern Renderer gRenderer; }
namespace DrawWorld { extern BSGeometryListCullingProcess *pDrawWorldGeomListCullProc0; }
namespace DrawWorld { extern BSMultiBoundNode *pSkyRoot; }
namespace DrawWorld { extern NiNode *pWeatherRoot; }
namespace DrawWorld { extern NiNode *pPathingDebugRoot; }
namespace DrawWorld { extern NiNode *pPathingDebugZBiasRoot; }
namespace DrawWorld { extern NiAVObject *p1stPerson; }
namespace DrawWorld { extern NiAVObject *pInterior; }
namespace DrawWorld { extern NiAVObject *pWaterRoot; }
namespace DrawWorld { extern NiAVObject *pCombatDebugRoot; }
namespace DrawWorld { extern NiAVObject *pLookAtDebugRoot; }
namespace DrawWorld { extern NiAVObject *pTempNodeManager; }
namespace DrawWorld { extern NiAVObject *pScreenSplatterRoot; }
namespace DrawWorld { extern NiCamera *pScreenSplatterCamera; }
namespace DrawWorld { extern BSCullingProcess *pCullingProcess; }
namespace DrawWorld { extern void (*UpdateWaterFunc)(BSGeometryListCullingProcess *); }
namespace DrawWorld { extern void (*VATSEffectRenderFunc)(NiCamera *); }
namespace DrawWorld { extern void (*Additional1stPersonFunc)(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> &); }
namespace DrawWorld { extern void (*LensFlareRenderFn)(const NiCamera &); }

namespace NVHBAO {

bool QEnabled() {
    return pAOContext && bEnable.Bool();
}

}  // namespace NVHBAO

SettingT<INIPrefSettingCollection> bSinglePassDirShadow("bSinglePassDirShadow:Display", true);
SettingT<INIPrefSettingCollection> fBlendSplitDirShadow("fBlendSplitDirShadow:Display", 100.0f);
SettingT<INIPrefSettingCollection> bForceIgnoreSmoothness("bForceIgnoreSmoothness:Display", false);
SettingT<INIPrefSettingCollection> iMaxFocusShadows("iMaxFocusShadows:Display", 1);
SettingT<INIPrefSettingCollection> iMaxFocusShadowsDialogue("iMaxFocusShadowsDialogue:Display", 4);
SettingT<INIPrefSettingCollection> bComputeShaderDeferredTiledLighting("bComputeShaderDeferredTiledLighting:Display", true);
SettingT<INIPrefSettingCollection> iTiledLightingMinLights("iTiledLightingMinLights:Display", 40);
SettingT<INISettingCollection> bZPrePass("bZPrePass:Display", true);
SettingT<INIPrefSettingCollection> bNVGodrays_ForceCasters("bVolumetricLightingForceCasters:Display", false);
SettingT<INISettingCollection> bUseAutoDynamicResolution("bUseAutoDynamicResolution:Display", false);

namespace DrawWorld {

BSDecalStructuredBufferManager decalBufferManager;
BSCullingGroup kCullingGroup;
BSCullingGroup kNonShadowCullingGroup;
BSCullingGroup k1stPersonCullingGroup;
BSCullingGroup kUmbraCullingGroup;
BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator> kRoomAndPortalGroups;
BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kAccumOneA;
BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kAccumTwoA;
BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kAccumNonShadowA;
BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> Additional1stPersonGeom;

void InitShadowSceneNode(ShadowSceneNode *apNode) {
    spDrawWorldAccum->SetShadowSceneNode(apNode);
    spDraw1stPersonAccum->SetShadowSceneNode(apNode);
    spScreenSplatterAccum->SetShadowSceneNode(apNode);
}

void SetCameraFOV(float afFOV) {
    if (bUpdateFOV) {
        BSShaderUtil::SetCameraFOV(pCamera, afFOV, fFarDistance, fNearDistance);
        BSShaderManager::SetFOV(afFOV);
    }
}

void UpdateOcclusionMap() {
    OcclusionMapRenderFn();
}

void SetDebugDisplayNode(const NiPointer<NiNode> &aspDebugDisplayNode) {}

void DoUmbraQuery() {
    if (BSPreCulledObjects::QEnabled()) {
        float fshadowmax = pVisCamera->GetViewFrustum().m_fFar;
        float visibilityDistance = BSShadowLight::fDirShadowDistance;
        if (fshadowmax >= visibilityDistance)
            fshadowmax = visibilityDistance;
        float farPlane = 10000.0f;
        if (fshadowmax <= farPlane)
            farPlane = fshadowmax;
        NiDirectionalLight *pdirlight = static_cast<NiDirectionalLight *>(pShadowSceneNode->GetShadowSunLight()->GetLight());
        BSPrecomputedVisibility::MultiCellVisibilityData::QInstance().DoQuery(pVisCamera,
            BSPreCulledObjects::QPreCulledIDs(), BSPreCulledObjects::QPreCulledObjects(), bShadows,
            pdirlight->GetWorldDirection(), farPlane, BSPreCulledObjects::QPreCulledShadowIDs(),
            BSPreCulledObjects::QPreCulledShadowObjects(), bRainOcclusion, kRainDirection,
            fRainDistance, BSPreCulledObjects::QPreCulledRainIDs(), BSPreCulledObjects::QPreCulledRainObjects());
    } else {
        return;
    }
}

bool DoSunShadowLightAccumulate() {
    return CullingJob::QBatchEnabled() && bShadows;
}

void AccumulateSunShadowLightImpl() {
    bool doAccumulate = CullingJob::QBatchEnabled() && bShadows;
    if (doAccumulate)
        BSShaderManager::QState().pShadowSceneNode[0]->GetShadowSunLight()->AccumulateFromLists(kCullingGroup);
}

void AccumulateSunShadowLight() {
    if (CullingJob::QBatchEnabled()) {
        if (bShadows) {
            unsigned __int64 uiValue = BSShaderManager::QState().pShadowSceneNode[0]->GetShadowSunLight()->UpdateCameras(pVisCamera);
            if (CullingJob::QBatchEnabled()) {
                if (!bShadows)
                    return;
                BSShaderManager::QState().pShadowSceneNode[0]->GetShadowSunLight()->AccumulateFromLists(kCullingGroup);
            } else {
                return;
            }
        } else {
            if (!CullingJob::QBatchEnabled())
                return;
            if (!bShadows)
                return;
            BSShaderManager::QState().pShadowSceneNode[0]->GetShadowSunLight()->AccumulateFromLists(kCullingGroup);
            return;
        }
    } else {
        if (!CullingJob::QBatchEnabled())
            return;
        if (!bShadows)
            return;
        BSShaderManager::QState().pShadowSceneNode[0]->GetShadowSunLight()->AccumulateFromLists(kCullingGroup);
        return;
    }
}

void DeferredPrePassMain() {
    spDrawWorldAccum->RenderBatches(4, false, -1);
}

void DeferredPrePassLODAndBlendedDecals() {
    BSShaderManager::spCamera = pCamera;
    spDrawWorldAccum->RenderOpaqueDecals();
    spDrawWorldAccum->RenderGeometryGroup(0, false);
    BSDistantObjectInstanceRenderer::QInstance().Render();
    spDrawWorldAccum->RenderGeometryGroup(1, false);
    spDrawWorldAccum->RenderBlendedDecals();
}

void ClearMotionBlur() {
    bClearMotionBlurTexture = true;
}

void UpdateMotionBlur() {
    if (bClearMotionBlurTexture) {
        BSGraphics::gRenderTargetManager.SetCurrentRenderTarget(0, 32, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics::gRenderTargetManager.SetCurrentRenderTarget(5, -1, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics::gRenderer.Flush();
        BSGraphics::gRenderTargetManager.SetCurrentViewportDefault();
        BSGraphics::gRenderer.SetClearColor(0.0f, 0.0f, 0.0f, 0.0f);
        BSGraphics::gRenderer.ClearColor();
        bClearMotionBlurTexture = false;
    }
}

void DrawPointLight(BSLight *apLight, BSDFLightShader *apShader, BSRenderPass &arPass) {
    apShader->SetupPointLightGeometryStencil(apLight);
    BSBatchRenderer::Draw(&arPass);
    apShader->SetupPointLightGeometry(apLight, arPass.uiPassEnum, true);
    BSBatchRenderer::Draw(&arPass);
}

void DrawPointLightNoStencil(BSLight *apLight, BSDFLightShader *apShader, BSRenderPass &arPass, bool abSetupState) {
    apShader->SetupPointLightGeometry(apLight, arPass.uiPassEnum, abSetupState);
    BSBatchRenderer::Draw(&arPass);
}

void DeferredLights() {
    DeferredLightsImpl();
}

void ForwardAlphaImpl() {
    BSShaderManager::spCamera = pCamera;
    BSGraphics::gRenderTargetManager.SetCurrentRenderTarget(0, 1, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics::gRenderTargetManager.SetCurrentRenderTarget(1, -1, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics::gRenderTargetManager.SetCurrentRenderTarget(2, -1, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics::gRenderTargetManager.SetCurrentRenderTarget(3, -1, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics::gRenderTargetManager.SetCurrentRenderTarget(4, -1, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics::gRenderTargetManager.SetCurrentRenderTarget(5, -1, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics::gRenderTargetManager.SetCurrentDepthStencilTarget(1, BSGraphics::SRTM_NO_CLEAR, 0, false);
    spDrawWorldAccum->SortAlphaPasses();
    spDraw1stPersonAccum->SetCamera(sp1stPersonCamera);
    if (BSShaderManager::QState().uiCameraInWaterState == 3) {
        spDrawWorldAccum->RenderAlphaGeometry();
        BSGraphics::gState.SetCameraData(sp1stPersonCamera, true, f1stPersonNear, f1stPersonFar);
        BSShaderManager::QState().ForwardLightOffset = pCamera->GetParent()->GetTranslate();
        spDraw1stPersonAccum->RenderAlphaGeometry();
        BSShaderManager::QState().ForwardLightOffset = NiPoint3::ZERO;
        BSGraphics::gState.SetCameraData(pCamera, true, fFullNear, fFullFar);
    }
    spDrawWorldAccum->RenderGeometryGroup(8, false);
    BSShaderAccumulator::FinishAccumulating_Standard_PostResolveDepth(spDrawWorldAccum);
    if (BSShaderManager::QState().uiCameraInWaterState != 3) {
        BSGraphics::gState.SetCameraData(sp1stPersonCamera, true, f1stPersonNear, f1stPersonFar);
        BSShaderManager::QState().ForwardLightOffset = pCamera->GetParent()->GetTranslate();
        spDraw1stPersonAccum->RenderAlphaGeometry();
        BSShaderManager::QState().ForwardLightOffset = NiPoint3::ZERO;
        BSGraphics::gState.SetCameraData(pCamera, true, fFullNear, fFullFar);
    }
}

void Refraction() {
    if (spDrawWorldAccum->GetRefractivePassCount()) {
        spDrawWorldAccum->RenderNormals(sp1stPersonCamera, f1stPersonNear, f1stPersonFar,
            fFullNear, fFullFar);
    } else {
        spDrawWorldAccum->ClearGroupPasses(6, false);
        spDrawWorldAccum->ClearGroupPasses(5, false);
    }
    if (spDraw1stPersonAccum->GetRefractivePassCount()) {
        spDraw1stPersonAccum->RenderNormals(sp1stPersonCamera, f1stPersonNear,
            f1stPersonFar, f1stPersonNear, f1stPersonFar);
    } else {
        spDraw1stPersonAccum->ClearGroupPasses(6, false);
        spDraw1stPersonAccum->ClearGroupPasses(5, false);
    }
    if (pSunQueryGeom) {
        pSunQueryGeom->SetAppCulled(false);
        spDrawWorldAccum->DoSunOcclusionQueury(pSunQueryGeom, 1, pCamera);
        pSunQueryGeom->SetAppCulled(true);
        return;
    }
}

void NotifyDoneRendering() {
    BSThreadStagesManager::SetThreadStage(CompositeThreadStage);
    BSThreadStagesManager::SetThreadStage(uiScenegraphThreadStage);
    if (!b1stPersonEnable)
        BSThreadStagesManager::SetThreadStage(ui1stPersonThreadStage);
}

void GBufferDebug() {}

void Render_UI() {
    Imagespace();
}

void Render_PostUI() {
    End();
}

BSShaderAccumulator *QWorldAccum() {
    return spDrawWorldAccum;
}

BSShaderAccumulator *Q1stPersonAccum() {
    return spDraw1stPersonAccum;
}

BSGeometryListCullingProcess *QGeometryListCullingProcess() {
    return pDrawWorldGeomListCullProc0;
}

NiCamera *Q1stPersonCamera() {
    return sp1stPersonCamera;
}

void Set1stPersonCameraLocation(const NiPoint3 &aLoc) {
    k1stPersonCameraLocation = aLoc;
}

void SetSkyRoot(BSMultiBoundNode *apSkyRoot) {
    pSkyRoot = apSkyRoot;
}

void SetWeatherRoot(NiNode *apWeatherRoot) {
    pWeatherRoot = apWeatherRoot;
}

void SetSunQueryGeom(BSTriShape *apGeom) {
    pSunQueryGeom = apGeom;
}

void SetPathingDebugRoot(NiNode *apNode) {
    pPathingDebugRoot = apNode;
}

void SetPathingDebugZBiasRoot(NiNode *apNode) {
    pPathingDebugZBiasRoot = apNode;
}

void Set1stPerson(NiAVObject *ap1stPerson) {
    p1stPerson = ap1stPerson;
}

void SetInterior(NiAVObject *apInterior) {
    pInterior = apInterior;
}

void SetWaterRoot(NiAVObject *apWaterRoot) {
    pWaterRoot = apWaterRoot;
}

void SetCombatDebugRoot(NiAVObject *apCombatDebugRoot) {
    pCombatDebugRoot = apCombatDebugRoot;
}

void SetLookAtDebugRoot(NiAVObject *apLookAtDebugRoot) {
    pLookAtDebugRoot = apLookAtDebugRoot;
}

void SetTempNodeManager(NiAVObject *apTempNodeManager) {
    pTempNodeManager = apTempNodeManager;
}

void SetScreenSplatterRoot(NiAVObject *apScreenSplatterRoot) {
    pScreenSplatterRoot = apScreenSplatterRoot;
}

void SetCamera(NiCamera *apCamera) {
    pCamera = apCamera;
}

void SetScreenSplatterCamera(NiCamera *apCamera) {
    pScreenSplatterCamera = apCamera;
}

void SetCullingProcess(BSCullingProcess *apCullingProcess) {
    pCullingProcess = apCullingProcess;
}

void SetAdjustedWorldFOV(float afAdjustedWorldFOV) {
    fAdjustedWorldFOV = afAdjustedWorldFOV;
}

void SetAdjusted1stPersonFOV(float afAdjusted1stPersonFOV) {
    fAdjusted1stPersonFOV = afAdjusted1stPersonFOV;
}

void SetCellAppTime(float afCellAppTime) {
    fCellAppTime = afCellAppTime;
}

void SetFarDistance(float afDist) {
    fFarDistance = afDist;
}

void SetPathingDebugZBias(float afBias) {
    fPathingDebugZBias = afBias;
}

void SetNearDistance(float afDist) {
    fNearDistance = afDist;
}

void SetDestination(int aiDestination) {
    iDestination = aiDestination;
}

void Set1stPersonThreadStage(unsigned int aui1stPersonThreadStage) {
    ui1stPersonThreadStage = aui1stPersonThreadStage;
}

void SetScenegraphThreadStage(unsigned int auiScenegraphThreadStage) {
    uiScenegraphThreadStage = auiScenegraphThreadStage;
}

void SetCompositeThreadStage(unsigned int aStage) {
    CompositeThreadStage = aStage;
}

void Set1stPersonEnable(bool ab1stPersonEnable) {
    b1stPersonEnable = ab1stPersonEnable;
}

void Set1stPersonInWorld(bool ab1stPersonInWorld) {
    b1stPersonInWorld = ab1stPersonInWorld;
}

void SetUpdateCameraFOV(bool abUpdateFOV) {
    bUpdateFOV = abUpdateFOV;
}

void SetRenderingMenuBG(bool abRenderingMenuBG) {
    bRenderingMenuBG = abRenderingMenuBG;
}

void SetWaterEnable(bool abWaterEnable) {
    bWaterEnable = abWaterEnable;
}

void SetFixedWorld(bool abFixedWorld) {
    bFixedWorld = abFixedWorld;
}

void SetShadows(bool abShadows) {
    bShadows = abShadows;
}

void SetScreenSplatter(bool abScreenSplatter) {
    bScreenSplatter = abScreenSplatter;
}

void SetUpdateWaterFunc(void (*aUpdateWaterFunc)(BSGeometryListCullingProcess *)) {
    UpdateWaterFunc = aUpdateWaterFunc;
}

void SetLandscapeCullFunc(void (*aLandscapeCullFunc)()) {
    LandscapeCullFunc = aLandscapeCullFunc;
}

void SetVATSEffectRenderFunc(void (*aVATSEffectRenderFunc)(NiCamera *)) {
    VATSEffectRenderFunc = aVATSEffectRenderFunc;
}

void SetInterface3DRenderFunc(void (*apInterface3DRenderFn)(unsigned int)) {
    Interface3DRenderFn = apInterface3DRenderFn;
}

void SetInterface3DPostAARenderFunc(void (*apInterface3DRenderFn)(unsigned int)) {
    Interface3DPostAARenderFn = apInterface3DRenderFn;
}

void SetCompanionLocalMapRenderFunc(void (*apCompanionLocalMapRenderFn)()) {
    CompanionLocalMapRenderFn = apCompanionLocalMapRenderFn;
}

void SetAdditional1stPersonFunc(void (*apAdditional1stPersonFunc)(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> &)) {
    Additional1stPersonFunc = apAdditional1stPersonFunc;
}

void SetLensFlareRenderFunc(void (*apLensFlareRenderFunc)(const NiCamera &)) {
    LensFlareRenderFn = apLensFlareRenderFunc;
}

void SetOcclusionMapRenderFunc(void (*apOcclusionMapRenderFunc)()) {
    OcclusionMapRenderFn = apOcclusionMapRenderFunc;
}

void SetRainOcclusion(bool abRainOcclusion) {
    bRainOcclusion = abRainOcclusion;
}

void SetRainDirection(const NiPoint3 &aRainDirection) {
    kRainDirection = aRainDirection;
}

void SetRainDistance(const float &afRainDistance) {
    fRainDistance = afRainDistance;
}

void SetGodraySettings(NVGodrays::MediumSettings *apMedium, NVGodrays::PostprocessSettings *apPost) {
    BSmemcpy(&kGodrayMediumSettings, 44, apMedium, 44);
    BSmemcpy(&kGodrayPostSettings, 4, apPost, 4);
}

void SetDoTiledLighting(bool abTiledLighting) {
    bTiledLighting = abTiledLighting;
}

bool QTiledLighting() {
    return bTiledLighting;
}

void SetAnyActorsVisible(bool aAnyActorsVisible) {
    AnyActorsVisible = aAnyActorsVisible;
}

}  // namespace DrawWorld
