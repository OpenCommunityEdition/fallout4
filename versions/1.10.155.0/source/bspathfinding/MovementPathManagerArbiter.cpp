#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/imovementpathmanageragent.h"
#include "bspathfinding/imovementquerypathingstate.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementsetgoal.h"
#include "bspathfinding/ipipelinestageinterface.h"
#include "bspathfinding/istaticavoidnodemanager.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementpathmanagerarbiter.h"
#include "bspathfinding/movementupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#ifdef BETAVERSION
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/imovementdebugrenderinginterface.h"
#endif

void IMovementPathManagerAgent::AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest,
                                                         BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {}

void IMovementPathManagerAgent::OnPathComplete(const BSTSmartPointer<BSPathingRequest,
                                               BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {}

MovementPathManagerAgent::MovementPathManagerAgent() {}

MovementPathManagerAgent::~MovementPathManagerAgent() {}

const BSFixedString &MovementPathManagerAgent::GetPathManagerAgentType() const {
    return GetAgentType();
}

IPipelineStageInterface *MovementPathManagerAgent::GetPipelineStageInterface(const BSFixedString &arStage) {
    if (arStage == IMovementPathManagerAgent::StageString && this)
        return this;
    return 0;
}

IMovementPathManagerDataTracker::~IMovementPathManagerDataTracker() {
}

MovementPathManagerNullTracker::~MovementPathManagerNullTracker() {
}

IStaticAvoidNodeManager::~IStaticAvoidNodeManager() {}

const BSFixedString IMovementSetGoal::TypeString("IMovementSetGoal");
const BSFixedString IMovementQueryPathingState::TypeString("IMovementQueryPathingState");
const BSFixedString IMovementPathManagerAgent::StageString("Path Manager Stage");

const BSFixedString &MovementPathManagerArbiter::GetPipelineStage() const {
    return IMovementPathManagerAgent::StageString;
}

const BSFixedString &MovementPathManagerArbiter::GetArbiterType() const {
    static BSFixedString typeString("Path Manager Arbiter");
    return typeString;
}

const BSFixedString &MovementPathManagerArbiter::QClassArbiterType() {
    static BSFixedString typeString("Path Manager Arbiter");
    return typeString;
}

unsigned char MovementPathManagerArbiter::GetArbiterSaveType() const {
    return 1;
}

unsigned char MovementPathManagerArbiter::QClassArbiterSaveType() {
    return 1;
}

void MovementPathManagerArbiter::UnregisterWithController() {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(Lock);
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementSetGoal::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementQueryPathingState::TypeString);
        pRegisterInterface = 0;
    }
}

#ifdef BETAVERSION
IMovementDebugRenderingInterface *MovementPathManagerArbiter::GetDebugRenderingInterface() {
    if (this)
        return this;
    return 0;
}
#endif

void MovementPathManagerArbiter::UpdateSmallDelta(MovementUpdateDataSmallDelta &arUpdateData) {
    Update(arUpdateData.QPathManagerUpdateData());
}

void MovementPathManagerArbiter::UpdateLargeDelta(MovementUpdateDataLargeDelta &arUpdateData) {
    Update(arUpdateData.QPathManagerUpdateData());
}

void MovementPathManagerArbiter::ForcePathFailure() {
    ClearPath(true);
}

void MovementPathManagerArbiter::RemoveAllAgents() {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(Lock);
    pAgentsA.Clear();
    if (&Lock)
        ;
}

IMovementQueryPathingState::PATHING_STATE MovementPathManagerArbiter::GetCurrentPathingState() const {
    return static_cast<IMovementQueryPathingState::PATHING_STATE>(eState);
}

IMovementQueryPathingState::REQUEST_STATE MovementPathManagerArbiter::GetRequestState(const BSTSmartPointer<BSPathingRequest,
                                                                                      BSTSmartPointerIntrusiveRefCount> &aspRequest) const {
    if (spRequest == aspRequest)
        return static_cast<IMovementQueryPathingState::REQUEST_STATE>(eState);
    return IMovementQueryPathingState::REQUEST_STATE_INTERRUPTED;
}

#ifdef BETAVERSION
void MovementPathManagerArbiter::EnableDebugRendering() {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoLock(Lock);
    if (spPath && spRequest)
        CreateRequestDebugGeometry();
}
#endif

void MovementPathManagerArbiter::SetDataTracker(IMovementPathManagerDataTracker &arTracker) {
    pDataTracker = &arTracker;
}
