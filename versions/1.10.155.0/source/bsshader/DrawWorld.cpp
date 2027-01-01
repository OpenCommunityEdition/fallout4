#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsgeometrylistcullingprocess.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsbatchrenderer.h"
#include "bsshader/bsdistantobjectinstancerenderer.h"
#include "bsshader/bslight.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderutil.h"
#include "bsshader/shaders/bsdflightshader.h"
#include "bsshader/shadowscenenode.h"
#include "bssystem/bsthreadstages.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "sdk/nvidia/include/gfsdk_ssao.h"

namespace DrawWorld { extern void (*OcclusionMapRenderFn)(); }
namespace DrawWorld { extern NiPointer<BSShaderAccumulator> spDrawWorldAccum; }
namespace DrawWorld { void DeferredLightsImpl(); }
namespace NVHBAO { extern GFSDK_SSAO_Context_D3D11 *pAOContext; }
namespace NVHBAO { extern SettingT<INIPrefSettingCollection> bEnable; }
namespace CullingJob { bool QBatchEnabled(); }
namespace DrawWorld { extern bool bShadows; }
namespace DrawWorld { extern bool bClearMotionBlurTexture; }
namespace DrawWorld { extern unsigned int CompositeThreadStage; }
namespace DrawWorld { extern unsigned int uiScenegraphThreadStage; }
namespace DrawWorld { extern bool b1stPersonEnable; }
namespace DrawWorld { extern unsigned int ui1stPersonThreadStage; }
namespace DrawWorld { void Imagespace(); }
namespace DrawWorld { void End(); }
namespace DrawWorld { extern NiPointer<BSShaderAccumulator> spDraw1stPersonAccum; }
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
namespace DrawWorld { extern bool bRainOcclusion; }
namespace DrawWorld { extern NiPoint3 kRainDirection; }
namespace DrawWorld { extern float fRainDistance; }
namespace DrawWorld { extern bool bTiledLighting; }
namespace DrawWorld { extern bool AnyActorsVisible; }
namespace DrawWorld { extern NiPointer<BSShaderAccumulator> spScreenSplatterAccum; }
namespace DrawWorld { extern NiCamera *pCamera; }
namespace BSGraphics { extern RenderTargetManager gRenderTargetManager; }
namespace BSGraphics { extern Renderer gRenderer; }
namespace DrawWorld { extern BSGeometryListCullingProcess *pDrawWorldGeomListCullProc0; }
namespace DrawWorld { extern NiPointer<NiCamera> sp1stPersonCamera; }
namespace DrawWorld { extern BSMultiBoundNode *pSkyRoot; }
namespace DrawWorld { extern NiNode *pWeatherRoot; }
namespace DrawWorld { extern BSTriShape *pSunQueryGeom; }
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

bool DoSunShadowLightAccumulate() {
    return CullingJob::QBatchEnabled() && bShadows;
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
