#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bshkbanimationgraph.local.h"
#include "bsanimation/bsiragdolldriver.h"
#include "bscore/bsttuple.h"
#include "bsmain/xinisetting.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"

SettingT<INISettingCollection> bAlwaysSaveAllInfoS("bAlwaysSaveAllInfo:Animation", true);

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

}  // namespace

BSIRagdollDriver::~BSIRagdollDriver() {}

namespace BShkbAnimationGraphInternal {

PublishChannelsFunctor::~PublishChannelsFunctor() {}

}  // namespace BShkbAnimationGraphInternal

namespace {

bool iStateComparison::operator()(const BSTTuple<int, BShkbAnimationGraph::PushediStateInfo> &arFirst, const BSTTuple<int, BShkbAnimationGraph::PushediStateInfo> &arSecond) const {
    return arFirst.First == arSecond.First && arFirst.Second.iStateNum == arSecond.Second.iStateNum && arFirst.Second.pStateMachine == arSecond.Second.pStateMachine;
}

SaveVariablesFunctor::~SaveVariablesFunctor() {}

}  // namespace

void BShkbAnimationGraph::SceneGraphChangedImpl() {
    bDirtyNonTransTargets = true;
}

unsigned __int64 BShkbAnimationGraph::GetHolderIDImpl() const {
    return uiHolderID;
}

bool BShkbAnimationGraph::IsGraphUpdatable() const {
    return CharacterInstance.getSetup() && CharacterInstance.getSetup()->m_animationSkeleton && sphkbBehaviorGraph && sphkbBehaviorGraph->isActive();
}

bool BShkbAnimationGraph::IsGraphValid() const {
    return sphkbBehaviorGraph && sphkbBehaviorGraph->isActive();
}

bool BShkbAnimationGraph::IsCharacterValid() const {
    return CharacterInstance.getSetup() && CharacterInstance.getSetup()->m_animationSkeleton;
}
