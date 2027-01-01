#include "bspathfinding/imovementquerydeltas.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "bspathfinding/movementpostupdatearbiter.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

IMovementQueryDeltas::~IMovementQueryDeltas() {}

const BSFixedString IMovementQueryDeltas::TypeString("IMovementQueryDeltas");

IMovementDeltaStore::~IMovementDeltaStore() {}

const BSFixedString IMovementDeltaStore::TypeString("IMovementDeltaStore");

MovementPostUpdateArbiter::MovementPostUpdateArbiter() : LastDeltaRequested(NiPoint3::ZERO), bLastDeltaRequestedStored(false),
                                                     pRegisterInterface(0) {}

MovementPostUpdateArbiter::~MovementPostUpdateArbiter() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementQueryDeltas::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementDeltaStore::TypeString);
        pRegisterInterface = 0;
    }
}

const BSFixedString &MovementPostUpdateArbiter::GetPipelineStage() const {
    static BSFixedString typeString("Post Update Arbiter");
    return typeString;
}

const BSFixedString &MovementPostUpdateArbiter::GetArbiterType() const {
    static BSFixedString typeString("Post Update Arbiter");
    return typeString;
}

const BSFixedString &MovementPostUpdateArbiter::QClassArbiterType() {
    static BSFixedString typeString("Post Update Arbiter");
    return typeString;
}

unsigned char MovementPostUpdateArbiter::GetArbiterSaveType() const {
    return 3;
}

unsigned char MovementPostUpdateArbiter::QClassArbiterSaveType() {
    return 3;
}

void MovementPostUpdateArbiter::UnregisterWithController() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementQueryDeltas::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementDeltaStore::TypeString);
        pRegisterInterface = 0;
    }
}

float MovementPostUpdateArbiter::GetMovementSpeed() const {
    return State.LastOutputData.fMovementSpeed;
}

const NiPoint3 &MovementPostUpdateArbiter::GetMovementDirection() const {
    return State.LastOutputData.MovementRotation;
}

const NiPoint3 &MovementPostUpdateArbiter::GetRotationSpeed() const {
    return State.LastOutputData.RotationSpeed;
}

void MovementPostUpdateArbiter::StoreLastRequestedDelta(const NiPoint3 &arRequestedDeltaC) {
    LastDeltaRequested = arRequestedDeltaC;
    bLastDeltaRequestedStored = true;
}
