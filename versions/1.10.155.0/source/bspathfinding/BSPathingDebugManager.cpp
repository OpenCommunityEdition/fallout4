#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoremath.inl"
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bsmain/bsgeometryconstructor.h"
#include "bsmain/bsshapeconstructor.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsnavmeshmath.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingdebugmanager.h"
#include "bspathfinding/bspathingdebugmanager.local.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/imovementformidmanager.h"
#include "bspathfinding/movementcontrollerai.h"
#include "bspathfinding/movementdefines.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bseffectshaderproperty.h"
#include "bsshader/shadowscenenode.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

#undef BS_FILE
#define BS_FILE "BSPathingDebugManager.cpp"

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

BSPathingDebugManager::BSPathingDebugManager() : fZBias(fDefaultZBiasINI.Float()), CurrentlyRenderingActor(0), bRenderingDebugGeometry(false) {
    CreateRootNodes();
}

BSPathingDebugManager::~BSPathingDebugManager() {
    RemoveAllGeometry();
    DestroyRootNodes();
}

void BSPathingDebugManager::SetDebugRendering(bool abOnOff) {
    if (bRenderingDebugGeometry != abOnOff) {
        UpdateCurrentRenderingActor();
        bRenderingDebugGeometry = abOnOff;
        SetDebugRenderingFunctor setRenderingFunctor(abOnOff);
        if (CurrentlyRenderingActor)
            IMovementFormIDManager::QInstance().ForOneMovementController(CurrentlyRenderingActor, setRenderingFunctor);
        else
            IMovementFormIDManager::QInstance().ForEachMovementController(setRenderingFunctor);
    }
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

void BSPathingDebugManager::AddGeometry(const NiPointer<NiNode> &aspNode, bool abZBiased) {
    BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(AttachDetachSpinLock);
    if (abZBiased)
        spZBiasedNodesToAttachA.Add(aspNode);
    else
        spNodesToAttachA.Add(aspNode);
}

void BSPathingDebugManager::AddLODGeometry(const NiPointer<NiNode> &aspNode) {
    BSAutoLock<BSSpinLock> autoLock(AttachDetachSpinLock);
    spLODNodesToAttachA.Add(aspNode);
}

void BSPathingDebugManager::RemoveGeometry(const NiPointer<NiNode> &aspNode) {
    BSAutoLock<BSSpinLock> autoLock(AttachDetachSpinLock);
    spNodesToDetachA.Add(aspNode);
}

bool BSPathingDebugManager::QShouldDrawDebugGeometry(unsigned int aNumericID) {
    bool bshouldRender = false;
    if (bRenderingDebugGeometry) {
        if (CurrentlyRenderingActor)
            bshouldRender = CurrentlyRenderingActor == aNumericID;
        else
            bshouldRender = true;
    }
    return bshouldRender;
}

void BSPathingDebugManager::RemoveAllGeometry() {
    SetDebugRenderingFunctor turnOffDebugRendering(false);
    if (CurrentlyRenderingActor) {
        if (IMovementFormIDManager::QInitialized())
            IMovementFormIDManager::QInstance().ForOneMovementController(CurrentlyRenderingActor, turnOffDebugRendering);
    } else {
        if (IMovementFormIDManager::QInitialized())
            IMovementFormIDManager::QInstance().ForEachMovementController(turnOffDebugRendering);
    }
}

void BSPathingDebugManager::AddAlphaAndShaderProperty(NiPointer<NiNode> &aspNode) {
    NiAlphaProperty *palpha = new NiAlphaProperty;
    palpha->SetAlphaBlending(true);
    aspNode->AttachProperty(palpha);
    NiPointer<NiAVObject> spnodeAsAVObject(aspNode.getPtr());
    AddNoLightingPropertyRecurse(spnodeAsAVObject);
}

void BSPathingDebugManager::AddNoLightingPropertyRecurse(NiPointer<NiAVObject> &aspObject) {
    BSGeometry *pgeom = aspObject->IsGeometry();
    if (pgeom && !pgeom->QShaderProperty()) {
        BSEffectShaderProperty *pshaderProperty = new BSEffectShaderProperty;
        pshaderProperty->SetFlag(BSShaderProperty::BSSP_FLAG_TWO_SIDED, true);
        pgeom->AttachProperty(pshaderProperty);
    }
    NiPointer<NiNode> spnode(aspObject->IsNode());
    if (spnode) {
        for (unsigned int i = 0; i < spnode->GetArrayCount(); ++i) {
            NiPointer<NiAVObject> spchild(spnode->GetAt(i));
            if (spchild)
                AddNoLightingPropertyRecurse(spchild);
        }
    }
}

void BSPathingDebugManager::CreateRootNodes() {
    spRootDrawNode = new NiNode;
    spZBiasedRootDrawNode = new NiNode;
}

void BSPathingDebugManager::DestroyRootNodes() {
    spRootDrawNode = 0;
    spZBiasedRootDrawNode = 0;
}

void BSPathingDebugManager::UpdateCurrentRenderingActor() {
    unsigned int newDebugActor = BSPathing::QInstance().GetSelectedDebugRef();
    if (CurrentlyRenderingActor != newDebugActor) {
        if (CurrentlyRenderingActor) {
            SetDebugRenderingFunctor turnOffRendering(false);
            IMovementFormIDManager::QInstance().ForOneMovementController(CurrentlyRenderingActor, turnOffRendering);
        }
        CurrentlyRenderingActor = newDebugActor;
        if (bRenderingDebugGeometry) {
            SetDebugRenderingFunctor turnOnRendering(true);
            IMovementFormIDManager::QInstance().ForOneMovementController(newDebugActor, turnOnRendering);
        }
    }
}

BSPathingDebugManager::PathDebugGeometryInfo::PathDebugGeometryInfo() {}

BSPathingDebugManager::PathDebugGeometryInfo::PathDebugGeometryInfo(const BSTSmartPointer<BSPathingSolution> &aspPath, const NiColorA &arColor, const float aActorRadius) :
    Color(arColor), fActorRadius(aActorRadius) {
    if (aspPath) {
        NodeLocations.SetAllocSize(aspPath->GetNodeCount());
        NodeTangents.SetAllocSize(aspPath->GetNodeCount());
        for (unsigned int i = 0; i < aspPath->GetNodeCount(); ++i) {
            BSPathingNode *pnode = aspPath->GetNode(i);
            if (pnode) {
                NodeLocations.Add(pnode->GetLocation());
                NodeTangents.Add(pnode->GetTangent());
            }
        }
    }
}
