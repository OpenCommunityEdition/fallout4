#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bspathfinding/imovementquerystate.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementplannerupdatedata.h"
#include "bspathfinding/movementtypes.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/movement/movementplanneragentdirectcontrol.h"

namespace {

AutoRegisterMovementAgentCreator<MovementPlannerAgentDirectControl> autoRegisterMovementPlannerAgentDirectControl(MovementPlannerAgentDirectControl::QClassAgentType(), MovementPlannerAgentDirectControl::QClassAgentSaveType());

}  // namespace

MovementPlannerAgentDirectControl::~MovementPlannerAgentDirectControl() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementQueryState::TypeString);
        pRegisterInterface = 0;
    }
}

void MovementPlannerAgentDirectControl::RegisterWithController(IMovementControllerRegisterInterface &arRegisterInterface) {
    pRegisterInterface = &arRegisterInterface;
    arRegisterInterface.RegisterInterface(IMovementQueryState::TypeString, *this);
}

void MovementPlannerAgentDirectControl::UnregisterWithController() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementQueryState::TypeString);
        pRegisterInterface = 0;
    }
}

const BSFixedString &MovementPlannerAgentDirectControl::GetAgentType() const {
    static BSFixedString typeString("Planner Direct Control");
    return typeString;
}

const BSFixedString &MovementPlannerAgentDirectControl::QClassAgentType() {
    static BSFixedString typeString("Planner Direct Control");
    return typeString;
}

unsigned char MovementPlannerAgentDirectControl::GetAgentSaveType() const {
    return 136;
}

unsigned char MovementPlannerAgentDirectControl::QClassAgentSaveType() {
    return 136;
}

void MovementPlannerAgentDirectControl::UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta &arMovementPlannerUpdateDataLargeDelta) {}

void MovementPlannerAgentDirectControl::SetTargetSpeed(float afTargetSpeedMult) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(Lock);
    TargetVector.SetSpeed(afTargetSpeedMult);
}
