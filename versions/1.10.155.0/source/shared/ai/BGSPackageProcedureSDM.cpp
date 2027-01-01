#include "bsresource/bsresourcesdirectory.h"
#include "shared/ai/bgsaiworldlocationcell.h"
#include "shared/ai/bgsaiworldlocationpointradius.h"
#include "shared/ai/bgsaiworldlocationprimitive.h"
#include "shared/ai/bgsaiworldlocationrefradius.h"
#include "shared/ai/bgspackagedatatopic.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedureacquire.h"
#include "shared/ai/bgsprocedureactivate.h"
#include "shared/ai/bgsproceduredialogue.h"
#include "shared/ai/bgsproceduredialogueactivate.h"
#include "shared/ai/bgsprocedureeat.h"
#include "shared/ai/bgsprocedureescort.h"
#include "shared/ai/bgsprocedurefind.h"
#include "shared/ai/bgsprocedureflee.h"
#include "shared/ai/bgsprocedureflightgrab.h"
#include "shared/ai/bgsprocedurefollow.h"
#include "shared/ai/bgsprocedureforcegreet.h"
#include "shared/ai/bgsprocedureguard.h"
#include "shared/ai/bgsprocedureheadtrack.h"
#include "shared/ai/bgsprocedureholdposition.h"
#include "shared/ai/bgsprocedurehover.h"
#include "shared/ai/bgsprocedurekeepaneyeon.h"
#include "shared/ai/bgsprocedurelockunlock.h"
#include "shared/ai/bgsprocedureorbit.h"
#include "shared/ai/bgsprocedurepatrol.h"
#include "shared/ai/bgsprocedureplayidle.h"
#include "shared/ai/bgsprocedurepursue.h"
#include "shared/ai/bgsprocedurerange.h"
#include "shared/ai/bgsproceduresandbox.h"
#include "shared/ai/bgsproceduresay.h"
#include "shared/ai/bgsproceduresleep.h"
#include "shared/ai/bgsprocedurestayaway.h"
#include "shared/ai/bgsproceduretravel.h"
#include "shared/ai/bgsproceduretree.h"
#include "shared/ai/bgsprocedureuseidlemarker.h"
#include "shared/ai/bgsprocedureusemagic.h"
#include "shared/ai/bgsprocedureuseweapon.h"
#include "shared/ai/bgsprocedurewait.h"
#include "shared/ai/bgsprocedurewander.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/iproceduretreeitem.h"

extern bool bBGSPackagesAndProceduresInitialized;
typedef BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32> BGSProcedureTreeItemFactory;
#define REGISTER_TYPED_ITEM(Type, Factory, pName) Type::InitSDM(BSFixedString(pName)); static AutoRegisterCreator<Type, Factory> reg##Type(Type::QTypeS())

namespace BGSPackageProcedureSDM {

void InitSDM() {
    if (!bBGSPackagesAndProceduresInitialized) {
        // The static creators register themselves in the factories under the names of the types.
        REGISTER_TYPED_ITEM(BGSAIWorldLocationRefRadius, BGSAIWorldLocationFactory, "LocRef");
        REGISTER_TYPED_ITEM(BGSAIWorldLocationPointRadius, BGSAIWorldLocationFactory, "LocPt");
        REGISTER_TYPED_ITEM(BGSAIWorldLocationInteriorCell, BGSAIWorldLocationFactory, "LocCell");
        REGISTER_TYPED_ITEM(BGSAIWorldLocationPrimitive, BGSAIWorldLocationFactory, "Prim");

        BGSAIWorldLocationRefRadius::RegisterFactory(&regBGSAIWorldLocationRefRadius);
        BGSAIWorldLocationPointRadius::RegisterFactory(&regBGSAIWorldLocationPointRadius);
        BGSAIWorldLocationInteriorCell::RegisterFactory(&regBGSAIWorldLocationInteriorCell);
        BGSAIWorldLocationPrimitive::RegisterFactory(&regBGSAIWorldLocationPrimitive);

        BGSPackageDataTopic::InitSDM();

        REGISTER_TYPED_ITEM(BGSProcedureTreeProcedure, BGSProcedureTreeItemFactory, "Procedure");
        REGISTER_TYPED_ITEM(BGSProcedureTreeSequence, BGSProcedureTreeItemFactory, "Sequence");
        REGISTER_TYPED_ITEM(BGSProcedureTreeStacked, BGSProcedureTreeItemFactory, "Stacked");
        REGISTER_TYPED_ITEM(BGSProcedureTreeSimultaneous, BGSProcedureTreeItemFactory, "Simultaneous");
        REGISTER_TYPED_ITEM(BGSProcedureTreeRandom, BGSProcedureTreeItemFactory, "Random");

        BGSProcedureAcquire::InitSDM();
        BGSProcedureActivate::InitSDM();
        BGSProcedureDialogue::InitSDM();
        BGSProcedureDialogueActivate::InitSDM();
        BGSProcedureDone::InitSDM();
        BGSProcedureEat::InitSDM();
        BGSProcedureEscort::InitSDM();
        BGSProcedureFind::InitSDM();
        BGSProcedureFlee::InitSDM();
        BGSProcedureFlightGrab::InitSDM();
        BGSProcedureFollow::InitSDM();
        BGSProcedureFollowTo::InitSDM();
        BGSProcedureForceGreet::InitSDM();
        BGSProcedureGuard::InitSDM();
        BGSProcedureGuardArea::InitSDM();
        BGSProcedureHeadtrack::InitSDM();
        BGSProcedureHoldPosition::InitSDM();
        BGSProcedureHover::InitSDM();
        BGSProcedureKeepAnEyeOn::InitSDM();
        BGSProcedureLock::InitSDM();
        BGSProcedureOrbit::InitSDM();
        BGSProcedurePatrol::InitSDM();
        BGSProcedurePlayIdle::InitSDM();
        BGSProcedurePursue::InitSDM();
        BGSProcedureSandbox::InitSDM();
        BGSProcedureSay::InitSDM();
        BGSProcedureSit::InitSDM();
        BGSProcedureSleep::InitSDM();
        BGSProcedureStayAway::InitSDM();
        BGSProcedureTravel::InitSDM();
        BGSProcedureUnlock::InitSDM();
        BGSProcedureUseIdleMarker::InitSDM();
        BGSProcedureUseMagic::InitSDM();
        BGSProcedureUseWeapon::InitSDM();
        BGSProcedureWander::InitSDM();
        BGSProcedureWait::InitSDM();
        BGSProcedureRange::InitSDM();

        REGISTER_TYPED_ITEM(BGSProcedureTreeSequenceExecState, BGSProcedureTreeExecStateFactory, "Sequence");
        REGISTER_TYPED_ITEM(BGSProcedureTreeStackedExecState, BGSProcedureTreeExecStateFactory, "Stacked");
        REGISTER_TYPED_ITEM(BGSProcedureTreeSimultaneousExecState, BGSProcedureTreeExecStateFactory, "Simultaneous");
        REGISTER_TYPED_ITEM(BGSProcedureTreeRandomExecState, BGSProcedureTreeExecStateFactory, "Random");
        REGISTER_TYPED_ITEM(BGSProcedureAcquireExecState, BGSProcedureTreeExecStateFactory, "Acquire");
        REGISTER_TYPED_ITEM(BGSProcedureActivateExecState, BGSProcedureTreeExecStateFactory, "Activate");
        REGISTER_TYPED_ITEM(BGSProcedureDialogueActivateExecState, BGSProcedureTreeExecStateFactory, "DialogueActivate");
        REGISTER_TYPED_ITEM(BGSProcedureDialogueExecState, BGSProcedureTreeExecStateFactory, "Dialogue");
        REGISTER_TYPED_ITEM(BGSProcedureDoneExecState, BGSProcedureTreeExecStateFactory, "Done");
        REGISTER_TYPED_ITEM(BGSProcedureEatExecState, BGSProcedureTreeExecStateFactory, "Eat");
        REGISTER_TYPED_ITEM(BGSProcedureEscortExecState, BGSProcedureTreeExecStateFactory, "Escort");
        REGISTER_TYPED_ITEM(BGSProcedureFindExecState, BGSProcedureTreeExecStateFactory, "Find");
        REGISTER_TYPED_ITEM(BGSProcedureFleeExecState, BGSProcedureTreeExecStateFactory, "Flee");
        REGISTER_TYPED_ITEM(BGSProcedureFlightGrabExecState, BGSProcedureTreeExecStateFactory, "FlightGrab");
        REGISTER_TYPED_ITEM(BGSProcedureFollowExecState, BGSProcedureTreeExecStateFactory, "Follow");
        REGISTER_TYPED_ITEM(BGSProcedureGuardExecState, BGSProcedureTreeExecStateFactory, "Guard");
        REGISTER_TYPED_ITEM(BGSProcedureHeadtrackExecState, BGSProcedureTreeExecStateFactory, "Headtrack");
        REGISTER_TYPED_ITEM(BGSProcedureHoldPositionExecState, BGSProcedureTreeExecStateFactory, "HoldPosition");
        REGISTER_TYPED_ITEM(BGSProcedureHoverExecState, BGSProcedureTreeExecStateFactory, "Hover");
        REGISTER_TYPED_ITEM(BGSProcedureKeepAnEyeOnExecState, BGSProcedureTreeExecStateFactory, "KeepAnEyeOn");
        REGISTER_TYPED_ITEM(BGSProcedureLockUnlockExecState, BGSProcedureTreeExecStateFactory, "LockUnlock");
        REGISTER_TYPED_ITEM(BGSProcedureOrbitExecState, BGSProcedureTreeExecStateFactory, "Orbit");
        REGISTER_TYPED_ITEM(BGSProcedurePatrolExecState, BGSProcedureTreeExecStateFactory, "Patrol");
        REGISTER_TYPED_ITEM(BGSProcedurePlayIdleExecState, BGSProcedureTreeExecStateFactory, "PlayIdle");
        REGISTER_TYPED_ITEM(BGSProcedureSandboxExecState, BGSProcedureTreeExecStateFactory, "Sandbox");
        REGISTER_TYPED_ITEM(BGSProcedureSayExecState, BGSProcedureTreeExecStateFactory, "Say");
        REGISTER_TYPED_ITEM(BGSProcedureSitSleepExecState, BGSProcedureTreeExecStateFactory, "SitSleep");
        REGISTER_TYPED_ITEM(BGSProcedureStayAwayExecState, BGSProcedureTreeExecStateFactory, "StayAway");
        REGISTER_TYPED_ITEM(BGSProcedureTravelExecState, BGSProcedureTreeExecStateFactory, "Travel");
        REGISTER_TYPED_ITEM(BGSProcedureUseIdleMarkerExecState, BGSProcedureTreeExecStateFactory, "UseIdleMarker");
        REGISTER_TYPED_ITEM(BGSProcedureUseMagicExecState, BGSProcedureTreeExecStateFactory, "UseMagic");
        REGISTER_TYPED_ITEM(BGSProcedureUseWeaponExecState, BGSProcedureTreeExecStateFactory, "UseWeapon");
        REGISTER_TYPED_ITEM(BGSProcedureWaitExecState, BGSProcedureTreeExecStateFactory, "Wait");
        REGISTER_TYPED_ITEM(BGSProcedureWanderExecState, BGSProcedureTreeExecStateFactory, "Wander");
        REGISTER_TYPED_ITEM(BGSProcedureRangeExecState, BGSProcedureTreeExecStateFactory, "Range");

        bBGSPackagesAndProceduresInitialized = true;
    }
}

void KillSDM() {
    bBGSPackagesAndProceduresInitialized = false;
}

}  // namespace BGSPackageProcedureSDM
