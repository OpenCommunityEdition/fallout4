#include "bsanimation/bshkbutils.h"
#include "bsanimation/bshkbutils.local.h"
#include "bscore/bstobjectarena.h"
#include "bsmain/xinisetting.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

namespace { bool GetInformationFromTransitionInfoHelper(hkbStateMachine &, const hkbBehaviorGraph &, hkbBehaviorGraph *, const hkbStateMachine::TransitionInfo &, BShkbUtils::StateMachineActivated &); }
namespace { void IDAllStateMachines(hkbBehaviorGraph &); }
namespace { void SetupIDToStateMachineTemplateMap(hkbBehaviorGraph &); }

namespace {

SettingT<INISettingCollection> bRandomizeGraphSeedS("bRandomizeGraphSeed:Animation", true);
SettingT<INISettingCollection> bShowPoseTransformWarningsS("bShowPoseTransformWarnings:Animation", false);
SettingT<INISettingCollection> bIgnoreNIFFlagsS("bIgnoreNIFFlags:Animation", false);

}  // namespace

namespace BShkbUtils {

void SetupGlobalTransitionData(hkbBehaviorGraph &arRootBehavior) {
    IDAllStateMachines(arRootBehavior);
    arRootBehavior.initializeGlobalTransitionData();
    SetupIDToStateMachineTemplateMap(arRootBehavior);
}

CreateStateArrayFunctor::~CreateStateArrayFunctor() {}

unsigned int CreateStateArrayFunctor::QSize() const {
    return Arena.QSize();
}

BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Iterator CreateStateArrayFunctor::Begin() const {
    return Arena.Begin();
}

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

void BSResourceAssetLoader::unloadAsset(const char *apString, const char *apString2) {}

void *BSResourceAssetLoader::loadAssetFromStream(const char *apString, const char *apString2, hkStreamReader *apStreamReader,
                                                 const hkClass &arClass) {
    return 0;
}

void CheckClips(hkbCharacter &arhkbCharacter) {}

}  // namespace
