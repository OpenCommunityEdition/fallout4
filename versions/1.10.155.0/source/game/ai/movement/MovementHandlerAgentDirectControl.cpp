#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/movement/movementhandleragentdirectcontrol.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace {

AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectControl> autoRegisterMovementHandlerAgentDirectControl(MovementHandlerAgentDirectControl::QClassAgentType(), MovementHandlerAgentDirectControl::QClassAgentSaveType());

}  // namespace

MovementHandlerAgentDirectControl::~MovementHandlerAgentDirectControl() {
    if (pRegisterInterface)
        pRegisterInterface = 0;
}

void MovementHandlerAgentDirectControl::RegisterWithController(IMovementControllerRegisterInterface &arRegisterInterface) {
    pRegisterInterface = &arRegisterInterface;
}

void MovementHandlerAgentDirectControl::UnregisterWithController() {
    if (pRegisterInterface)
        pRegisterInterface = 0;
}

const BSFixedString &MovementHandlerAgentDirectControl::GetAgentType() const {
    static BSFixedString typeString("Direct Control");
    return typeString;
}

const BSFixedString &MovementHandlerAgentDirectControl::QClassAgentType() {
    static BSFixedString typeString("Direct Control");
    return typeString;
}

unsigned char MovementHandlerAgentDirectControl::GetAgentSaveType() const {
    return 132;
}

unsigned char MovementHandlerAgentDirectControl::QClassAgentSaveType() {
    return 132;
}

void MovementHandlerAgentDirectControl::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}

void MovementHandlerAgentDirectControl::SetMovementDirection(const NiPoint3 &arDirectionEuler) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(Lock);
    State.MovementDirectionEuler = arDirectionEuler;
    TargetMovementDirectionEuler = arDirectionEuler;
    State.fMovementDirectionEulerTimeLeft = 0.0f;
}

void MovementHandlerAgentDirectControl::SetMovementSpeed(float afSpeedMult) {
    MovementHandlerAgentDirectControl *data = this;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(data->Lock);
    data->State.fMovementSpeedMultTimeLeft = 0.0f;
    data->State.fMovementSpeedMult = afSpeedMult;
    data->fTargetMovementSpeedMult = afSpeedMult;
}

void MovementHandlerAgentDirectControl::SetRotationSpeed(const NiPoint3 &arRotationSpeedMult) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(Lock);
    State.MovementRotationSpeedMult = arRotationSpeedMult;
    TargetMovementRotationSpeedMult = arRotationSpeedMult;
    State.fMovementRotationSpeedMultTimeLeft = 0.0f;
}

void MovementHandlerAgentDirectControl::RampToMovementSpeed(float afSpeedMult, float afTime) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(Lock);
    if (!(afTime >= 0.01f)) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> guard(Lock);
        State.fMovementSpeedMultTimeLeft = 0.0f;
        State.fMovementSpeedMult = afSpeedMult;
        fTargetMovementSpeedMult = afSpeedMult;
    } else {
        fTargetMovementSpeedMult = afSpeedMult;
        State.fMovementSpeedMultTimeLeft = afTime;
    }
}

void MovementHandlerAgentDirectControl::RampToRotationSpeed(const NiPoint3 &arRotationSpeedMult, float afTime) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(Lock);
    if (afTime < 0.01f) {
        SetRotationSpeed(arRotationSpeedMult);
    } else {
        TargetMovementRotationSpeedMult = arRotationSpeedMult;
        State.fMovementRotationSpeedMultTimeLeft = afTime;
    }
}

void MovementHandlerAgentDirectControl::ClearForcedMovement() {
    State.MovementDirectionEuler = NiPoint3::ZERO;
    State.fMovementSpeedMult = 0.0f;
    State.MovementRotationSpeedMult = NiPoint3::ZERO;
    TargetMovementDirectionEuler = NiPoint3::ZERO;
    fTargetMovementSpeedMult = 0.0f;
    TargetMovementRotationSpeedMult = NiPoint3::ZERO;
    State.fMovementDirectionEulerTimeLeft = 0.0f;
    State.fMovementSpeedMultTimeLeft = 0.0f;
    State.fMovementRotationSpeedMultTimeLeft = 0.0f;
}
