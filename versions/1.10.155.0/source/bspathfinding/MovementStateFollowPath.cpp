#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/ipipelinestageinterface.h"
#include "bspathfinding/movementstatefollowpath.h"
#include "bssystem/bsfixedstring.h"

MovementStateFollowPath::MovementStateFollowPath() : pRegisterInterface(0) {}

MovementStateFollowPath::~MovementStateFollowPath() {
    if (pRegisterInterface) {
        static BSFixedString typeString("Path Following Movement State");
        pRegisterInterface->UnregisterInterface(typeString);
        pRegisterInterface = 0;
    }
}

const BSFixedString &MovementStateFollowPath::GetAgentType() const {
    static BSFixedString typeString("Path Following Movement State");
    return typeString;
}

const BSFixedString &MovementStateFollowPath::QClassAgentType() {
    static BSFixedString typeString("Path Following Movement State");
    return typeString;
}

unsigned char MovementStateFollowPath::GetAgentSaveType() const {
    return 0;
}

unsigned char MovementStateFollowPath::QClassAgentSaveType() {
    return 0;
}

IPipelineStageInterface *MovementStateFollowPath::GetPipelineStageInterface(const BSFixedString &arFixedString) {
    return 0;
}

void MovementStateFollowPath::UnregisterWithController() {
    if (pRegisterInterface) {
        static BSFixedString typeString("Path Following Movement State");
        pRegisterInterface->UnregisterInterface(typeString);
        pRegisterInterface = 0;
    }
}
