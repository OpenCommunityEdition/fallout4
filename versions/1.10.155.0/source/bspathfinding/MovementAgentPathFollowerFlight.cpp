#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingfacetarget.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/imovementpathmanageragent.h"
#include "bspathfinding/imovementqueryflight.h"
#include "bspathfinding/imovementquerypathfollowing.h"
#include "bspathfinding/imovementquerystate.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementsetstate.h"
#include "bspathfinding/movementagentpathfollowerflight.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bspathfinding/movementpathmanagerupdatedata.h"
#include "bspathfinding/movementplanneragentreturndata.h"
#include "bspathfinding/movementplannerupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
#include "bspathfinding/imovementdebugrenderinginterface.h"
#endif

#undef BS_FILE
#define BS_FILE "MovementAgentPathFollowerFlight.cpp"

SettingT<INISettingCollection> fFlightPathFaceTargetDistScaleC("fFlightPathFaceTargetDistScale:Pathfinding", 1.5f);
SettingT<INISettingCollection> fFlightSpeedGainC("fFlightSpeedGain:Pathfinding", 0.03f);
SettingT<INISettingCollection> fFlightTweenGainC("fFlightTweenGain:Pathfinding", 0.1f);
SettingT<INISettingCollection> fFlightDistToStopGoalForEaseInC("fFlightDistToStopGoalForEaseIn:Pathfinding", 400.0f);
SettingT<INISettingCollection> fFlightStopGoalEaseInScaleC("fFlightStopGoalEaseInScale:Pathfinding", 0.1f);
SettingT<INISettingCollection> fFlightStopGoalEaseInGainC("fFlightStopGoalEaseInGain:Pathfinding", 0.1f);
SettingT<INISettingCollection> fFlightBankScaleC("fFlightBankScale:Pathfinding", 1.0f);

MovementAgentPathFollowerFlight::MovementAgentPathFollowerFlight() : fApproximateSolutionDistance(0.0f),
    fSolutionDistanceTraveled(0.0f), uiCurPathNodeIndex(0), uiLastPathNodeIndex(0), MyID(0), pRegisterInterface(0),
    Lock(BSReadWriteLock()) {
}

void MovementAgentPathFollowerFlight::UnregisterWithController() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementQueryPathFollowing::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementQueryFlight::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementSetState::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementQueryState::TypeString);
        pRegisterInterface = 0;
    }
}

#ifdef BETAVERSION
IMovementDebugRenderingInterface *MovementAgentPathFollowerFlight::GetDebugRenderingInterface() {
    if (this)
        return this;
    return 0;
}
#endif

const BSFixedString &MovementAgentPathFollowerFlight::GetAgentType() const {
    static BSFixedString typeString("Path Follower Flight");
    return typeString;
}

const BSFixedString &MovementAgentPathFollowerFlight::QClassAgentType() {
    static BSFixedString typeString("Path Follower Flight");
    return typeString;
}

unsigned char MovementAgentPathFollowerFlight::GetAgentSaveType() const {
    return 12;
}

unsigned char MovementAgentPathFollowerFlight::QClassAgentSaveType() {
    return 12;
}

const BSFixedString &MovementAgentPathFollowerFlight::GetPlannerAgentType() const {
    return GetAgentType();
}

const BSFixedString &MovementAgentPathFollowerFlight::GetPathManagerAgentType() const {
    return GetAgentType();
}

void MovementAgentPathFollowerFlight::UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &arUpdateData,
                                                       MovementPlannerAgentReturnDataSmallDelta &arRetData) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(Lock);
    ProcessUpdate(arUpdateData, arRetData);
}

void MovementAgentPathFollowerFlight::PathManagerUpdate(const MovementPathManagerUpdateData &arMovementPathManagerUpdateData,
                                                        MovementPathManagerAgentReturnData &arMovementPathManagerAgentReturnData) {
    arMovementPathManagerAgentReturnData.eResult = MovementPathManagerAgentReturnData::CONTINUE_PATHING;
}

bool MovementAgentPathFollowerFlight::QLastPathInterrupted() const {
    return false;
}

float MovementAgentPathFollowerFlight::QCurrentPathParameter() const {
    BSASSERT(398, false, "MovementAgentPathFollowerFlight::QCurrentPathParaneter is unimplemented.");
    return 0.0f;
}

bool MovementAgentPathFollowerFlight::GetCurrentGoalAndRadius(NiPoint3 &arPoint3, float &arValue) const {
    return false;
}

void MovementAgentPathFollowerFlight::SetFaceTarget(const BSPathingFaceTarget &arNewFaceTargetC) {
    SetFaceTarget(arNewFaceTargetC, 1.0f, 1.0f);
}

bool MovementAgentPathFollowerFlight::CanIgnoreFaceTarget() const {
    return false;
}

const BSFixedString &MovementAgentPathFollowerFlight::GetHandlerAgentType() const {
    return GetAgentType();
}

void MovementAgentPathFollowerFlight::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arUpdateData) {}

bool MovementAgentPathFollowerFlight::GetStopAtGoal() const {
    return spRequest != 0 && 0.0f == spRequest->QGoal().QNormalizedSpeedAtGoal();
}
