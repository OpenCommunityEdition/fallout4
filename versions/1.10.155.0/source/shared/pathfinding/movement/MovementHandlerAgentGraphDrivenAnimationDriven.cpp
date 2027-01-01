#include "bsmain/bspointerhandle.h"
#include "bspathfinding/imovementinterface.h"
#include "bspathfinding/imovementmotiondrivencontrol.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "shared/pathfinding/movement/movementhandleragentgraphdrivenanimationdriven.h"

MovementHandlerAgentGraphDrivenAnimationDriven::MovementHandlerAgentGraphDrivenAnimationDriven() : pRegisterInterface(0) {}

MovementHandlerAgentGraphDrivenAnimationDriven::~MovementHandlerAgentGraphDrivenAnimationDriven() {
    pRegisterInterface = 0;
}

void MovementHandlerAgentGraphDrivenAnimationDriven::Deactivate() {
    if (State.eTransitionState == StateData::TS_IN_FIRST_TRANSITION) {
        if (pRegisterInterface) {
            IMovementMotionDrivenControl *pmotionControl = static_cast<IMovementMotionDrivenControl *>(pRegisterInterface->GetInterface(IMovementMotionDrivenControl::TypeString));
            if (pmotionControl)
                pmotionControl->SetAnimationDrivenMotionFeedbackAllowed(true);
        }
    }
    State.eTransitionState = StateData::TS_IDLE;
}

void MovementHandlerAgentGraphDrivenAnimationDriven::RegisterWithController(IMovementControllerRegisterInterface &arRegisterInterface) {
    pRegisterInterface = &arRegisterInterface;
}

void MovementHandlerAgentGraphDrivenAnimationDriven::UnregisterWithController() {
    pRegisterInterface = 0;
}

const BSFixedString &MovementHandlerAgentGraphDrivenAnimationDriven::GetAgentType() const {
    static BSFixedString typeString("Graph Driven Animation Driven Handler Agent");
    return typeString;
}

const BSFixedString &MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType() {
    static BSFixedString typeString("Graph Driven Animation Driven Handler Agent");
    return typeString;
}

unsigned char MovementHandlerAgentGraphDrivenAnimationDriven::GetAgentSaveType() const {
    return 131;
}

unsigned char MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentSaveType() {
    return 131;
}

void MovementHandlerAgentGraphDrivenAnimationDriven::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}
