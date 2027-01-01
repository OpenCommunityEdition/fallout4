#include "bsanimation/bshkbutils.h"
#include "bsanimation/bshkbutils.local.h"
#include "bsmain/xinisetting.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"

namespace { bool GetInformationFromTransitionInfoHelper(hkbStateMachine &, const hkbBehaviorGraph &, hkbBehaviorGraph *, const hkbStateMachine::TransitionInfo &, BShkbUtils::StateMachineActivated &); }

namespace {

SettingT<INISettingCollection> bRandomizeGraphSeedS("bRandomizeGraphSeed:Animation", true);
SettingT<INISettingCollection> bShowPoseTransformWarningsS("bShowPoseTransformWarnings:Animation", false);
SettingT<INISettingCollection> bIgnoreNIFFlagsS("bIgnoreNIFFlags:Animation", false);

}  // namespace

namespace BShkbUtils {

CreateStateArrayFunctor::~CreateStateArrayFunctor() {}

BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Iterator CreateStateArrayFunctor::End() const {
    return Arena.End();
}

bool GetInformationFromTransitionInfo(hkbStateMachine &arStateMachine, const hkbBehaviorGraph &arRootGraph,
                                      hkbBehaviorGraph *apLocalBehavior, const hkbStateMachine::TransitionInfo &arTransitionInfo,
                                      StateMachineActivated &arActivatedData) {
    return GetInformationFromTransitionInfoHelper(arStateMachine, arRootGraph, apLocalBehavior, arTransitionInfo, arActivatedData);
}

}  // namespace BShkbUtils

namespace {

void CheckClips(hkbCharacter &arhkbCharacter) {}

}  // namespace
