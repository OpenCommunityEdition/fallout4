#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsfogproperty.h"
#include "bsshader/bsmeshcombinercomputeshader.h"
#include "bsshader/bsshader.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshadermanager.local.h"
#include "bsshader/bsshadowlight.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/shadowscenenode.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

#undef BS_FILE
#define BS_FILE "BSShaderManager.cpp"
namespace BSSystemFileStreamer { void UncacheAll(bool); }
namespace BSDFDecals_Compute { void ReloadShaders(); }
namespace BSDismemberCompute { void ReloadShaders(); }
namespace BSSkinnedDecalCompute { void ReloadShaders(); }

SettingT<INISettingCollection> bDo30VFog("bDo30VFog:Display", true);
SettingT<INISettingCollection> bImageSpace("bImageSpaceEffects:Display", true);
SettingT<INISettingCollection> iTrilinearThreshold("iTrilinearThreshold:Display", 3);
SettingT<INISettingCollection> bDoTestHDR("bDoTestHDR:Display", false);
SettingT<INISettingCollection> fMipBias("fMipBias:Display", 0.0f);
SettingT<INIPrefSettingCollection> sAntiAliasing("sAntiAliasing:Display", "TAA");
SettingT<INIPrefSettingCollection> fTessFactorMinDistanceScale("fTessFactorMaxDistanceScale:Display", 100.0f);
SettingT<INIPrefSettingCollection> fTessFactorMaxDistanceScale("fTessFactorMaxDistanceScale:Display", 500.0f);

BSShaderManager::State::~State() {}

void BSShaderManager::SetInterior(bool abIsInterior) {
    St.bInterior = abIsInterior;
    BSShadowLight::fFadeDistance = 200000.0f;
    BSShadowLight::fFadeDistanceSquared = 4e+10f;
}

BSShaderAccumulator *BSShaderManager::GetCurrentAccumulator() {
    return pCurrentShaderAccumulator;
}

void BSShaderManager::SetCurrentAccumulator(BSShaderAccumulator *apAccum) {
    pCurrentShaderAccumulator = apAccum;
}

SetEmittanceFunctor::SetEmittanceFunctor(const NiColor &arEmitColor) : EmitColor(arEmitColor) {}

SetExternalEmittanceFunctor::SetExternalEmittanceFunctor(NiColor *apExternalEmitColor) : pEmitColor(apExternalEmitColor) {}

void BSShaderManager::SetShadowSceneNode(int aiIndex, ShadowSceneNode *apSSN) {
    St.pShadowSceneNode[aiIndex] = apSSN;
}

BSFogProperty *BSShaderManager::GetFogProperty(int aiShadowSceneNode) {
    return St.pShadowSceneNode[aiShadowSceneNode]->GetFogProperty();
}

void BSShaderManager::SetFogProperty(int aiShadowSceneNode, BSFogProperty *apFog) {
    St.pShadowSceneNode[aiShadowSceneNode]->SetFogProperty(apFog);
}

BSShader *BSShaderManager::GetShader(int aiShaderIndex) {
    BSASSERT(809, aiShaderIndex >= 0 && aiShaderIndex <= 12, "Index out of bounds");
    return pspShader[aiShaderIndex];
}

void BSShaderManager::ReloadShaders(bool abClear) {
    BSSystemFileStreamer::UncacheAll(true);
    for (unsigned int i = 0; i < 13; ++i) {
        if (pspShader[i])
            pspShader[i]->ReloadShaders(abClear);
    }
    ImageSpaceManager::pInstance->ReloadShaders();
    BSDFDecals_Compute::ReloadShaders();
    BSDismemberCompute::ReloadShaders();
    BSSkinnedDecalCompute::ReloadShaders();
    BSMeshCombinerComputeShader::ReloadShaders();
}

void BSShaderManager::ReloadShaders(const char *abClear) {}

void BSShaderManager::RegisterShaderLoader(const char *apFXPFilename, BSReloadShaderI *apShaderLoader) {}

void BSShaderManager::UnregisterShaderLoader(const char *apFXPFilename) {}

void BSShaderManager::SetRenderMode(unsigned int auiRenderMode) {
    usRenderMode = static_cast<BSShaderManager::etRenderMode>(auiRenderMode);
    BSShaderAccumulator::RegisterObjectCurrent = !BSShaderAccumulator::pRegisterObjectFunc[auiRenderMode] ?
        BSShaderAccumulator::pRegisterObjectFunc[0] : BSShaderAccumulator::pRegisterObjectFunc[auiRenderMode];
    BSShaderAccumulator::FinishAccumulatingCurrent = !BSShaderAccumulator::pFinishAccumulatingFunc[auiRenderMode] ?
        BSShaderAccumulator::pFinishAccumulatingFunc[0] : BSShaderAccumulator::pFinishAccumulatingFunc[auiRenderMode];
}

void BSShaderManager::ClearAllShaderPassStages() {}

DoAddToInstanceMap::DoAddToInstanceMap(BSTHashMap<unsigned __int64, BSTArray<BSGeometry *, BSTArrayHeapAllocator> *,
                                       BSTDefaultScatterTable> *aInstanceMap) : pInstanceMap(aInstanceMap) {}

void BSShaderManager::UpdateSLIMode() {}
