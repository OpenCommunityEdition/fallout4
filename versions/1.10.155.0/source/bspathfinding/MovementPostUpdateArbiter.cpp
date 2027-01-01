#include "bspathfinding/imovementquerydeltas.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementpostupdatearbiter.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

IMovementQueryDeltas::~IMovementQueryDeltas() {}

IMovementDeltaStore::~IMovementDeltaStore() {}

MovementPostUpdateArbiter::MovementPostUpdateArbiter() : LastDeltaRequested(NiPoint3::ZERO), bLastDeltaRequestedStored(false),
                                                     pRegisterInterface(0) {}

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
