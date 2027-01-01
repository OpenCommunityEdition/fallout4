#include "bscore/bstbtree.h"
#include "bscore/bstobjectarena.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/bscloningprocess.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/tempeffects/bsdismember.h"
#include "shared/tempeffects/bsdismember.local.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"

namespace BSGraphics { extern Renderer gRenderer; }

SettingT<INISettingCollection> BGSDismembermentManager::iNumSteps("iNumSteps:Dismemberment", 8);
SettingT<INISettingCollection> BGSDismembermentManager::bDisplayCutPlanes("bDisplayCutPlanes:Dismemberment", false);

namespace BSDismember {

VertexData::~VertexData() {}

SettingT<INISettingCollection> bDebugDismemberments("bDebugDismemberments:General", false);

BoneMapEntry::BoneMapEntry() : pKey(0) {}

BoneMapEntry::BoneMapEntry(const BoneMapEntry &arRhs) : pKey(arRhs.pKey) {}

BoneMapEntry::~BoneMapEntry() {}

const BoneMapEntry &BoneMapEntry::operator=(const BoneMapEntry &arRhs) {
    pKey = arRhs.pKey;
    return *this;
}

const BSFixedString &BoneMapEntry::QKey() const {
    return pKey;
}

unsigned int BoneMapEntry::QValue() const {
    return 0;
}

void BoneMapEntry::Set(const BSFixedString &arFixedString, unsigned int auiValue) {
    pKey = arFixedString;
}

void BoneMapEntry::SetValue(unsigned int auiValue) {}

FindRootFunctor::FindRootFunctor(BSTBTree<BSFixedString, unsigned int, BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0> &arMap) :
                                 rMap(arMap), pRoot(0), RootCount(0) {}

NiNode *FindRootFunctor::Find(NiNode *apNode) {
    if (apNode)
        DoFind(apNode);
    return pRoot;
}

CloneBoneFunctor::CloneBoneFunctor(BSTBTree<BSFixedString, unsigned int, BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0> &arMap,
                                   const DISMEMBERMENT_CREATION_DATA &arInput, BSCloningProcess &arProc, NiNode *apRoot) : rMap(arMap),
                                   rInput(arInput), rProc(arProc), pRoot(apRoot), pHitBone(0), bStopCloning(false), bFoundHavok(false) {}

NiNode *CloneBoneFunctor::Clone() {
    return DoClone(rInput.spModelRoot, false, false);
}

NiNode *CloneBoneFunctor::QHitBone() const {
    return pHitBone;
}

void DismemberCSData::ClearBuffers() {
    BSGraphics::gRenderer.DecRef(pOutputStructuredBuffer);
    BSGraphics::gRenderer.ClearBufferUAVSRV(pNewVertexBuffer);
    BSGraphics::gRenderer.ClearBufferUAVSRV(pNewBodyIndexBuffer);
    BSGraphics::gRenderer.ClearBufferUAVSRV(pNewLimbIndexBuffer);
    BSGraphics::gRenderer.ClearBufferUAVSRV(pNewStumpIndexBuffer);
    BSGraphics::gRenderer.ClearBufferUAVSRV(pNewLimbStumpIndexBuffer);
    BSGraphics::gRenderer.ClearBufferUAVSRV(pNewBodyMeatCuffIndexBuffer);
    BSGraphics::gRenderer.ClearBufferUAVSRV(pNewLimbMeatCuffIndexBuffer);
}

void DismemberCSData::DeleteBuffers() {
    BSGraphics::gRenderer.DecRef(pNewVertexBuffer);
    BSGraphics::gRenderer.DecRef(pNewBodyIndexBuffer);
    BSGraphics::gRenderer.DecRef(pNewLimbIndexBuffer);
    BSGraphics::gRenderer.DecRef(pNewStumpIndexBuffer);
    BSGraphics::gRenderer.DecRef(pNewLimbStumpIndexBuffer);
    BSGraphics::gRenderer.DecRef(pNewBodyMeatCuffIndexBuffer);
    BSGraphics::gRenderer.DecRef(pNewLimbMeatCuffIndexBuffer);
}

}  // namespace BSDismember

BSDismembermentLimbExtraData::BSDismembermentLimbExtraData(int aiValue, BSDismembermentLimbExtraData::GEOMETRY_TYPE aeGeometryType) :
                                                           iValue(aiValue), eGeometryType(aeGeometryType) {
    SetName(sTag);
}

BSDismembermentLimbExtraData::~BSDismembermentLimbExtraData() {}

BGSDismembermentManager::DismemberStateRing::~DismemberStateRing() {}

unsigned __int64 BGSDismembermentManager::DismemberStateRing::RingPos(unsigned __int64 aAbsolutePos) {
    return static_cast<unsigned char>(aAbsolutePos);
}

const BGSDismembermentManager::DismemberState *BGSDismembermentManager::DismemberStateRing::GetStateAt(unsigned __int64 aAbsolutePosition) const {
    return PendingA[static_cast<unsigned char>(aAbsolutePosition)];
}

BGSDismembermentManager::DismemberState *BGSDismembermentManager::DismemberStateRing::GetStateAt(unsigned __int64 aAbsolutePosition) {
    return PendingA[static_cast<unsigned char>(aAbsolutePosition)];
}

void BGSDismembermentManager::DismemberStateRing::AdvanceProcessCursor() {
    ++ProcessCursor;
}

void BGSDismembermentManager::DismemberStateRing::DeallocateState(BGSDismembermentManager::DismemberState *apState) {
    apState->~DismemberState();
    Free.Add(apState);
}

void BGSDismembermentManager::QueueDismemberment(const DISMEMBERMENT_CREATION_DATA &arInput) {
    if (arInput.eLimb <= BGSBodyPartDefs::LIMB_RIGHT_LEG_3 || arInput.bModelSwapDismemberment)
        StateRing.TryPush(arInput);
}

void BGSDismembermentManager::AddDismemberment(const DISMEMBERMENT_CREATION_DATA &arInput) {
    if (arInput.eLimb <= BGSBodyPartDefs::LIMB_RIGHT_LEG_3 || arInput.bModelSwapDismemberment)
        StateRing.TryPush(arInput);
}
