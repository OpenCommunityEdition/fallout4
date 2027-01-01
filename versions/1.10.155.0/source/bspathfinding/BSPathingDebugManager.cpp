#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingdebugmanager.h"
#include "bspathfinding/bspathingdebugmanager.local.h"
#include "bspathfinding/movementcontrollerai.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

namespace {

SettingT<INISettingCollection> fDefaultZBiasINI("fDefaultZBias:PathingDebug", 5e+01f);

SettingT<INISettingCollection> fPathGeometryBaseConeWidthSC("fPathGeometryBaseConeWidth:PathingDebug", 2e+01f);

SettingT<INISettingCollection> bShowRadiusSC("bShowRadius:PathingDebug", false);

SettingT<INISettingCollection> bShowCurvatureSC("bSHowCurvature:PathingDebug", false);

SettingT<INISettingCollection> fShowCurvatureMaxRadiusSC("fShowCurvatureMaxRadius:PathingDebug", 1024.0f);

SettingT<INISettingCollection> iParamStepCountSC("iParamStepCountSC:PathingDebug", 30);

SettingT<INISettingCollection> bShowTangentsSC("bShowTangents:PathingDebug", false);

SettingT<INISettingCollection> fPathTangentSizeSC("fPathTangentSizeSC:PathingDebug", 2.0f);

}  // namespace

SetDebugRenderingFunctor::SetDebugRenderingFunctor(bool abDebugRendering) : bDebugRendering(abDebugRendering) {}

BSContainer::ForEachResult SetDebugRenderingFunctor::operator()(MovementControllerAI &arController) {
    arController.SetDebugRendering(bDebugRendering);
    return BSContainer::Continue;
}

bool BSPathingDebugManager::QDebugRendering() const {
    return bRenderingDebugGeometry;
}

const NiPointer<NiNode> &BSPathingDebugManager::QRootDrawNode() const {
    return spRootDrawNode;
}

NiPointer<NiNode> &BSPathingDebugManager::QRootDrawNode() {
    return spRootDrawNode;
}

const NiPointer<NiNode> &BSPathingDebugManager::QZBiasedRootDrawNode() const {
    return spZBiasedRootDrawNode;
}

NiPointer<NiNode> &BSPathingDebugManager::QZBiasedRootDrawNode() {
    return spZBiasedRootDrawNode;
}

float BSPathingDebugManager::QZBias() const {
    return fZBias;
}

void BSPathingDebugManager::AddLODGeometry(const NiPointer<NiNode> &aspNode) {
    BSAutoLock<BSSpinLock> autoLock(AttachDetachSpinLock);
    spLODNodesToAttachA.Add(aspNode);
}

void BSPathingDebugManager::RemoveGeometry(const NiPointer<NiNode> &aspNode) {
    BSAutoLock<BSSpinLock> autoLock(AttachDetachSpinLock);
    spNodesToDetachA.Add(aspNode);
}

void BSPathingDebugManager::DestroyRootNodes() {
    spRootDrawNode = 0;
    spZBiasedRootDrawNode = 0;
}
