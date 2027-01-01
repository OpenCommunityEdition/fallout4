#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/imovementinterface.h"
#include "bspathfinding/imovementmotiondrivencontrol.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/movement/movementhandleragentanimationdriven.h"

MovementHandlerAgentAnimationDriven::MovementHandlerAgentAnimationDriven() : pRegisterInterface(0) {}

MovementHandlerAgentAnimationDriven::~MovementHandlerAgentAnimationDriven() {
    if (pRegisterInterface)
        pRegisterInterface = 0;
}

void MovementHandlerAgentAnimationDriven::Deactivate() {
    if (State.eTransitionState == StateData::TS_IN_FIRST_TRANSITION) {
        if (pRegisterInterface) {
            IMovementMotionDrivenControl *pmotionControl = static_cast<IMovementMotionDrivenControl *>(pRegisterInterface->GetInterface(IMovementMotionDrivenControl::TypeString));
            if (pmotionControl)
                pmotionControl->SetAnimationDrivenMotionFeedbackAllowed(true);
        }
    }
    State.eTransitionState = StateData::TS_IDLE;
}

void MovementHandlerAgentAnimationDriven::RegisterWithController(IMovementControllerRegisterInterface &arRegisterInterface) {
    pRegisterInterface = &arRegisterInterface;
}

void MovementHandlerAgentAnimationDriven::UnregisterWithController() {
    if (pRegisterInterface)
        pRegisterInterface = 0;
}

const BSFixedString &MovementHandlerAgentAnimationDriven::GetAgentType() const {
    static BSFixedString typeString("Animation Driven Handler Agent");
    return typeString;
}

const BSFixedString &MovementHandlerAgentAnimationDriven::QClassAgentType() {
    static BSFixedString typeString("Animation Driven Handler Agent");
    return typeString;
}

unsigned char MovementHandlerAgentAnimationDriven::GetAgentSaveType() const {
    return 130;
}

unsigned char MovementHandlerAgentAnimationDriven::QClassAgentSaveType() {
    return 130;
}

void MovementHandlerAgentAnimationDriven::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}

void MovementHandlerAgentAnimationDriven::LoadGame(BSPathingStreamRead &arStream) {
    unsigned int ivalue;
    arStream.Read(ivalue);
    State.eTransitionState = static_cast<StateData::TRANSITION_STATE>(ivalue);
    arStream.Read(State.vThisDelta);
    arStream.Read(State.vThisRotationDelta);
    bool bResult = State.eTransitionState != StateData::TS_IN_FIRST_TRANSITION && pRegisterInterface;
    if (bResult) {
        IMovementMotionDrivenControl *pmotionControl = static_cast<IMovementMotionDrivenControl *>(pRegisterInterface->GetInterface(IMovementMotionDrivenControl::TypeString));
        if (pmotionControl)
            pmotionControl->SetAnimationDrivenMotionFeedbackAllowed(true);
    }
}
