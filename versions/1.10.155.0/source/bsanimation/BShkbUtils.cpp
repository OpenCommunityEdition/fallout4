#include "bsanimation/bshkbutils.h"
#include "bsanimation/bshkbutils.local.h"
#include "bsanimation/bsloadedbehavior.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nitransformcontroller.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/gamebryoenums.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/animation/animation/rig/hkabone.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

namespace { template <class T> void LinkBehaviorReferencesInternal(hkbBehaviorGraph &, const BSTArray<LoadedBehavior, T > &, bool, unsigned char, bool); }
namespace { bool GetInformationFromTransitionInfoHelper(hkbStateMachine &, const hkbBehaviorGraph &, hkbBehaviorGraph *, const hkbStateMachine::TransitionInfo &, BShkbUtils::StateMachineActivated &); }
namespace { void IDAllStateMachines(hkbBehaviorGraph &); }
namespace { void SetupIDToStateMachineTemplateMap(hkbBehaviorGraph &); }

namespace BSAnimationConstants {

const BSFixedString IgnorePrefixSC("x_");

}  // namespace BSAnimationConstants

namespace {

BSFixedString StateNamePrefixSC("iState_");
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

void LinkBehaviorReferences(hkbBehaviorGraph &arRoot, const BSTSmallArray<LoadedBehavior, 1> &arLoadedSubBehaviorA) {
    LinkBehaviorReferencesInternal(arRoot, arLoadedSubBehaviorA, false, 0, false);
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

void CreateBoneMapping(const BSFixedString &arProjectName, const hkaSkeleton &arHavokSkeleton, NiAVObject &arGamebryoSkeleton,
    BSTArray<BSFlattenedBoneRef> &arBoneMappingA) {
    int count = arHavokSkeleton.m_bones.getSize();
    arBoneMappingA.SetSize(count);
    for (int i = 0; static_cast<unsigned int>(i) < count; ++i) {
        BSFlattenedBoneRef boneRef;
        BSFlattenedBoneTree::GetBoneByName(&arGamebryoSkeleton, BSFixedString(arHavokSkeleton.m_bones[i].m_name.cString()), boneRef);
        arBoneMappingA[i] = boneRef;
    }
}

}  // namespace BShkbUtils

BSVisit::BSVisitControl BShkbUtils::RemoveControllersFunctor::operator()(NiAVObject *pkNode) {
    NiTimeController *ptransformController = pkNode->GetController(&NiTransformController::ms_RTTI);
    while (ptransformController) {
        pkNode->RemoveController(ptransformController);
        ptransformController = pkNode->GetController(&NiTransformController::ms_RTTI);
    }
    return BSVisit::Continue;
}

namespace BShkbUtils {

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
