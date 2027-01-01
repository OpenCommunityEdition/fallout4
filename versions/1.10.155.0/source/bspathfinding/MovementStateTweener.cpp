#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/ipipelinestageinterface.h"
#include "bspathfinding/movementstatetweener.h"
#include "bssystem/bsfixedstring.h"

MovementStateTweener::MovementStateTweener() : pRegisterInterface(0) {}

MovementStateTweener::~MovementStateTweener() {
    if (pRegisterInterface) {
        static BSFixedString typeString("Untweened Movement State");
        pRegisterInterface->UnregisterInterface(typeString);
        pRegisterInterface = 0;
    }
}

const BSFixedString &MovementStateTweener::GetAgentType() const {
    static BSFixedString typeString("Untweened Movement State");
    return typeString;
}

const BSFixedString &MovementStateTweener::QClassAgentType() {
    static BSFixedString typeString("Untweened Movement State");
    return typeString;
}

unsigned char MovementStateTweener::GetAgentSaveType() const {
    return 1;
}

unsigned char MovementStateTweener::QClassAgentSaveType() {
    return 1;
}

IPipelineStageInterface *MovementStateTweener::GetPipelineStageInterface(const BSFixedString &arFixedString) {
    return 0;
}

void MovementStateTweener::UnregisterWithController() {
    if (pRegisterInterface) {
        static BSFixedString typeString("Untweened Movement State");
        pRegisterInterface->UnregisterInterface(typeString);
        pRegisterInterface = 0;
    }
}
