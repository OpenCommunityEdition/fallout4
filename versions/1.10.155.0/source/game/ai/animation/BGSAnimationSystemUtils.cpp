#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/animation/bgsanimationsystemutils.local.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/tesforms/character/tesrace.h"

namespace {

BSRagdollDriverInterface::~BSRagdollDriverInterface() {}

SettingT<INISettingCollection> bUseContoursToControlSpeedS("bUseContoursToControlSpeeds:Animation", true);

SubBehaviorLoadingFunctor::SubBehaviorLoadingFunctor(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32> &arIdleManagerRootsA, const TESRace &arRaceC, const BGSAnimationSubGraphDataSingleton::Role &areRoleC, const Actor &arActorC, const BSScrapArray<const IKeywordFormBase *> &arTargetAC, const IO_TASK_PRIORITY &arePriorityC, BSTSmallArray<SubgraphHandle, 2> &arHandleContainer, BSTSmallArray<SubgraphIdentifier, 2> &arIDContainer) : rIdleManagerRootsA(arIdleManagerRootsA), rRaceC(arRaceC), eRoleC(areRoleC), rActorC(arActorC), rTargetAC(arTargetAC), ePriorityC(arePriorityC), rHandleContainer(arHandleContainer), rIDContainer(arIDContainer), bThird(true), bSuccess(false) {}

bool SubBehaviorLoadingFunctor::QSuccess() const {
    return bSuccess;
}

}  // namespace
