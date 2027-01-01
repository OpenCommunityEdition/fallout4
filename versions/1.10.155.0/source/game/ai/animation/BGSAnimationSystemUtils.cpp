#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/animation/bgsanimationsystemutils.local.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/tesforms/character/tesrace.h"

namespace AnimationSystemUtils { bool IsAnimationSubGraphLoaded(const BSTSmartPointer<BSAnimationGraphManager> &arspGraphManager, const BSTSmallArray<SubgraphHandle, 2> &arSubGraphHandleA, const IO_TASK_PRIORITY &arePriorityC); }
namespace BGSAnimationSystemUtils { void TransformCharacterWorldSpacePoseToWorldSpace(const hkbContext &, hkQsTransformf *, unsigned int); }
namespace BGSAnimationSystemUtils { void TransformWorldSpacePoseToCharacterWorldSpace(const hkbContext &, hkQsTransformf *, unsigned int); }
namespace { extern SettingT<INISettingCollection> bUseContoursToControlSpeedS; }

namespace {

BSRagdollDriverInterface::~BSRagdollDriverInterface() {}

void BSRagdollDriverInterface::TransformWorldSpacePoseToCharacterWorldSpaceImpl(const hkbContext &arContext, hkQsTransformf *apPose,
                                                                                unsigned int aNumBones) {
    BGSAnimationSystemUtils::TransformWorldSpacePoseToCharacterWorldSpace(arContext, apPose, aNumBones);
}

void BSRagdollDriverInterface::TransformCharacterWorldSpacePoseToWorldSpaceImpl(const hkbContext &arContext, hkQsTransformf *apPose,
                                                                                unsigned int aNumBones) {
    BGSAnimationSystemUtils::TransformCharacterWorldSpacePoseToWorldSpace(arContext, apPose, aNumBones);
}

SettingT<INISettingCollection> bUseContoursToControlSpeedS("bUseContoursToControlSpeeds:Animation", true);

}  // namespace

namespace BGSAnimationSystemUtils {

bool GlobalSaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {
    return false;
}

bool GlobalLoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    return false;
}

}  // namespace BGSAnimationSystemUtils

namespace {

SubBehaviorLoadingFunctor::SubBehaviorLoadingFunctor(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>,
                                                     BSTObjectArenaScrapAlloc, 32> &arIdleManagerRootsA, const TESRace &arRaceC,
                                                     const BGSAnimationSubGraphDataSingleton::Role &areRoleC, const Actor &arActorC,
                                                     const BSScrapArray<const IKeywordFormBase *> &arTargetAC,
                                                     const IO_TASK_PRIORITY &arePriorityC,
                                                     BSTSmallArray<SubgraphHandle, 2> &arHandleContainer,
                                                     BSTSmallArray<SubgraphIdentifier, 2> &arIDContainer) :
                                                     rIdleManagerRootsA(arIdleManagerRootsA), rRaceC(arRaceC), eRoleC(areRoleC),
                                                     rActorC(arActorC), rTargetAC(arTargetAC), ePriorityC(arePriorityC),
                                                     rHandleContainer(arHandleContainer), rIDContainer(arIDContainer), bThird(true),
                                                     bSuccess(false) {}

bool SubBehaviorLoadingFunctor::QSuccess() const {
    return bSuccess;
}

}  // namespace

namespace BGSAnimationSystemUtils {

bool IsAnimationSubGraphLoaded(const Actor &arActorC, const BSTSmallArray<SubgraphHandle, 2> &arSubGraphHandleAC,
    const IO_TASK_PRIORITY &arePriorityC) {
    BSTSmartPointer<BSAnimationGraphManager> spgraphManager;
    bool bloaded = arSubGraphHandleAC.QEmpty();
    if (!bloaded) {
        if (arActorC.GetAnimationGraphManager(spgraphManager))
            bloaded = AnimationSystemUtils::IsAnimationSubGraphLoaded(spgraphManager, arSubGraphHandleAC, arePriorityC);
    }
    return bloaded;
}

bool UseSpeedContoursForMovementCalculations(const Actor &arActorC) {
    return bUseContoursToControlSpeedS.Bool() && arActorC.IsGraphSetGraphDriven();
}

}  // namespace BGSAnimationSystemUtils
