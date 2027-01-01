#include <xmmintrin.h>
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bshkbanimationgraph.local.h"
#include "bsanimation/bshknontransformcontroller.h"
#include "bsanimation/bsiragdolldriver.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsttuple.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/driver/ragdoll/hkbragdolldriver.h"
#include "havok/source/behavior/behavior/event/hkbeventpayload.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

namespace { extern SettingT<INISettingCollection> fAnimInterpNearDistS; }

SettingT<INISettingCollection> bAlwaysSaveAllInfoS("bAlwaysSaveAllInfo:Animation", true);

namespace BSAnimationGraphEventUtils {

const BSFixedString &QStateEnterPayload() {
    static BSFixedString StateEnterPayloadNameSC("Enter");
    return StateEnterPayloadNameSC;
}

const BSFixedString &QStateExitPayload() {
    static BSFixedString StateExitPayloadNameSC("Exit");
    return StateExitPayloadNameSC;
}

}  // namespace BSAnimationGraphEventUtils

namespace {

SettingT<INISettingCollection> fBoneLODDistanceScaleS("fBoneLODDistanceScale:Animation", 1.0f);
SettingT<INISettingCollection> fAnimInterpMinTimeS("fAnimInterpMinTime:Animation", 0.08f);
SettingT<INISettingCollection> fAnimInterpMaxTimeS("fAnimInterpMaxTime:Animation", 0.2f);
SettingT<INISettingCollection> fAnimInterpNearDistS("fAnimInterpNearDist:Animation", 1400.0f);
SettingT<INISettingCollection> fAnimInterpFarDistS("fAnimInterpFarDist:Animation", 1800.0f);
SettingT<INISettingCollection> fAnimInterpSlopS("fAnimInterpSlop:Animation", 0.25f);
SettingT<INISettingCollection> bFootIKS("bFootIK:Animation", true);
SettingT<INISettingCollection> bHandIKS("bHandIK:Animation", true);
SettingT<INISettingCollection> bDriveRagdollWithGraphS("bDriveRagdollWithGraph:Animation", true);
SettingT<INISettingCollection> bDrawAnimPoseInVDB("bDrawAnimPoseInVDB:Animation", false);
SettingT<INISettingCollection> bDrawRagdollPoseInVDB("bDrawRagdollPoseInVDB:Animation", false);

BShkbAutoScrapTracks::~BShkbAutoScrapTracks() {
    if (!bBorrowedMemory)
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pScrapTracks);
    pScrapTracks = 0;
}

void hkBSFinishGraphPhysicsUpdateTask::getName(hkStringBuf &arStringBuf, hkStringBuf *apStringBuf) const {
    arStringBuf = "Graph Finish Physics Step";
}

}  // namespace

BSIRagdollDriver::~BSIRagdollDriver() {}

const BSFixedString &BShkbAnimationGraph::GetProjectNameImpl() const {
    return ProjectName;
}

namespace BShkbAnimationGraphInternal {

PublishChannelsFunctor::~PublishChannelsFunctor() {}

}  // namespace BShkbAnimationGraphInternal

namespace {

bool iStateComparison::operator()(const BSTTuple<int, BShkbAnimationGraph::PushediStateInfo> &arFirst,
                                const BSTTuple<int, BShkbAnimationGraph::PushediStateInfo> &arSecond) const {
    return arFirst.First == arSecond.First && arFirst.Second.iStateNum == arSecond.Second.iStateNum &&
        arFirst.Second.pStateMachine == arSecond.Second.pStateMachine;
}

SaveVariablesFunctor::~SaveVariablesFunctor() {}

}  // namespace

const BSFixedString &BShkbAnimationGraph::GetGraphTypeImpl() const {
    return GraphTypeName;
}

void BShkbAnimationGraph::SceneGraphChangedImpl() {
    bDirtyNonTransTargets = true;
}

unsigned __int64 BShkbAnimationGraph::GetHolderIDImpl() const {
    return uiHolderID;
}

bool BShkbAnimationGraph::SetVariableImpl(const BSFixedString &arVarName, bool arVal) {
    return SetWordVariableImplHelper(arVarName, arVal);
}

bool BShkbAnimationGraph::SetVariableImpl(const BSFixedString &arVarName, float arVal) {
    return SetWordVariableImplHelper(arVarName, arVal);
}

bool BShkbAnimationGraph::SetVariableImpl(const BSFixedString &arVarName, int arVal) {
    return SetWordVariableImplHelper(arVarName, arVal);
}

bool BShkbAnimationGraph::SetVariableImpl(const BSFixedString &arVarName, const NiPoint3 &arVal) {
    hkVector4f kVector4f;
    kVector4f.m_quad.m128_f32[0] = arVal.x;
    kVector4f.m_quad.m128_f32[1] = arVal.y;
    kVector4f.m_quad.m128_f32[2] = arVal.z;
    kVector4f.m_quad.m128_f32[3] = 0.0f;
    return SetQuadVariableImplHelper(arVarName, kVector4f);
}

bool BShkbAnimationGraph::SetVariableImpl(const BSFixedString &arVarName, const NiQuaternion &arVal) {
    hkQuaternionf kQuaternionf;
    kQuaternionf.m_vec.m_quad.m128_f32[0] = arVal.m_fX;
    kQuaternionf.m_vec.m_quad.m128_f32[1] = arVal.m_fY;
    kQuaternionf.m_vec.m_quad.m128_f32[2] = arVal.m_fZ;
    kQuaternionf.m_vec.m_quad.m128_f32[3] = arVal.m_fW;
    return SetQuadVariableImplHelper(arVarName, kQuaternionf);
}

bool BShkbAnimationGraph::SetVariableImpl(const BSFixedString &arVarName, const hkVector4f &arVal) {
    return SetQuadVariableImplHelper(arVarName, arVal);
}

bool BShkbAnimationGraph::SetVariableImpl(const BSFixedString &arVarName, const hkQuaternionf &arVal) {
    return SetQuadVariableImplHelper(arVarName, arVal);
}

bool BShkbAnimationGraph::GetVariableImpl(const BSFixedString &arVarName, bool &arVal) const {
    return GetWordVariableImplHelper(arVarName, arVal);
}

bool BShkbAnimationGraph::GetVariableImpl(const BSFixedString &arVarName, float &arVal) const {
    return GetWordVariableImplHelper(arVarName, arVal);
}

bool BShkbAnimationGraph::GetVariableImpl(const BSFixedString &arVarName, int &arVal) const {
    return GetWordVariableImplHelper(arVarName, arVal);
}

bool BShkbAnimationGraph::GetVariableImpl(const BSFixedString &arVarName, hkVector4f &arVal) const {
    return GetQuadVariableImplHelper(arVarName, arVal);
}

bool BShkbAnimationGraph::GetVariableImpl(const BSFixedString &arVarName, hkQuaternionf &arVal) const {
    return GetQuadVariableImplHelper(arVarName, arVal);
}

bool BShkbAnimationGraph::IsGraphUpdatable() const {
    return CharacterInstance.getSetup() && CharacterInstance.getSetup()->m_animationSkeleton && sphkbBehaviorGraph &&
        sphkbBehaviorGraph->isActive();
}

bool BShkbAnimationGraph::IsGraphValid() const {
    return sphkbBehaviorGraph && sphkbBehaviorGraph->isActive();
}

bool BShkbAnimationGraph::IsCharacterValid() const {
    return CharacterInstance.getSetup() && CharacterInstance.getSetup()->m_animationSkeleton;
}

BSContainer::ForEachResult NonTransControllerSyncFunctor::operator()(BShkNonTransformController *apController) {
    if (apController)
        apController->Sync(rOutput);
    return BSContainer::Continue;
}

void BShkbAnimationGraph::ResetRagdollImpl() {
    if (CharacterInstance.getRagdollDriver())
        CharacterInstance.getRagdollDriver()->reset();
}

void BShkbAnimationGraph::UpdateRagdollConstraintsImpl() {}

void BShkbAnimationGraph::SetConstraintsEnabledForUnlockedBonesImpl(bool abValue) {}

void BShkbAnimationGraph::UpdateRagdollConstraintStateImpl() {}

void BShkbAnimationGraph::RemoveAttachmentsFromWorldImpl() {}

namespace BShkbAnimationGraphHelpers {

BShkbAnimationGraph *GetGraphFromRootBehavior(const hkbBehaviorGraph &arRootBehavior) {
    return reinterpret_cast<BShkbAnimationGraph *>(arRootBehavior.m_userData);
}

float GetMinimumInterpolationDistance() {
    return fAnimInterpNearDistS.Float();
}

hkbStringEventPayload *GetStringEventPayloadFromPayload(hkbEventPayload *apPayload) {
    return static_cast<hkbStringEventPayload *>(apPayload);
}

}  // namespace BShkbAnimationGraphHelpers
