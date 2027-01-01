#include "bspathfinding/imovementquerydesireddeltas.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementhandleragentstoreplanneroutput.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bspathfinding/movementtypes.h"
#include "bssystem/bsfixedstring.h"

const BSFixedString &MovementHandlerAgentStorePlannerOutput::GetAgentType() const {
    static BSFixedString typeString("Store Planner Output");
    return typeString;
}

const BSFixedString &MovementHandlerAgentStorePlannerOutput::QClassAgentType() {
    static BSFixedString typeString("Store Planner Output");
    return typeString;
}

unsigned char MovementHandlerAgentStorePlannerOutput::GetAgentSaveType() const {
    return 21;
}

unsigned char MovementHandlerAgentStorePlannerOutput::QClassAgentSaveType() {
    return 21;
}

void MovementHandlerAgentStorePlannerOutput::RegisterWithController(IMovementControllerRegisterInterface &arRegisterInterface) {
    pRegisterInterface = &arRegisterInterface;
    arRegisterInterface.RegisterInterface(IMovementQueryDesiredDeltas::TypeString, *this);
}

void MovementHandlerAgentStorePlannerOutput::UnregisterWithController() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementQueryDesiredDeltas::TypeString);
        pRegisterInterface = 0;
    }
}

void MovementHandlerAgentStorePlannerOutput::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}

float MovementHandlerAgentStorePlannerOutput::GetDesiredMovementSpeed() const {
    return State.Translation.QSpeed();
}
