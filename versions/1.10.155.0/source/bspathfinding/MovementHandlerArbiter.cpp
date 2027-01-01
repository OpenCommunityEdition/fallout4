#include "bscore/bstsingleton.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementhandleragent.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/ipipelinestageinterface.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementhandlerarbiter.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "bspathfinding/movementhandlerupdatedata.h"
#include "bspathfinding/movementupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/ninode.h"

MovementHandlerAgent::MovementHandlerAgent() {}

MovementHandlerAgent::~MovementHandlerAgent() {}

const BSFixedString &MovementHandlerAgent::GetHandlerAgentType() const {
    return GetAgentType();
}

IPipelineStageInterface *MovementHandlerAgent::GetPipelineStageInterface(const BSFixedString &arStage) {
    if (arStage == IMovementHandlerAgent::StageString && this)
        return this;
    return 0;
}

MovementHandlerArbiter::MovementHandlerArbiter() : MyID(0), pRegisterInterface(0) {
    spDebugGeometry = 0;
    pInDataTracker = &BSTSingletonImplicit<MovementAgentNullTracker<IMovementHandlerAgent,
        MovementHandlerUpdateDataSmallDelta> >::QInstance();
    pOutDataTracker = &BSTSingletonImplicit<MovementAgentNullTracker<IMovementHandlerAgent,
        MovementHandlerOutputDataSmallDelta> >::QInstance();
}

const BSFixedString &MovementHandlerArbiter::GetPipelineStage() const {
    return IMovementHandlerAgent::StageString;
}

const BSFixedString &MovementHandlerArbiter::GetArbiterType() const {
    static BSFixedString typeString("Handler Arbiter");
    return typeString;
}

const BSFixedString &MovementHandlerArbiter::QClassArbiterType() {
    static BSFixedString typeString("Handler Arbiter");
    return typeString;
}

unsigned char MovementHandlerArbiter::GetArbiterSaveType() const {
    return 0;
}

unsigned char MovementHandlerArbiter::QClassArbiterSaveType() {
    return 0;
}

void MovementHandlerArbiter::RegisterWithController(IMovementControllerRegisterInterface &arRegisterInterface) {
    pRegisterInterface = &arRegisterInterface;
}

void MovementHandlerArbiter::UnregisterWithController() {
    if (pRegisterInterface)
        pRegisterInterface = 0;
}

void MovementHandlerArbiter::UpdateLargeDelta(MovementUpdateDataLargeDelta &arUpdateData) {
    UpdateLargeDelta(arUpdateData.QHandlerUpdateData(), arUpdateData.QHandlerOutputData());
}

void MovementHandlerArbiter::SaveGame(BSPathingStreamWrite &arPathingStreamWrite) const {}

void MovementHandlerArbiter::LoadGame(BSPathingStreamRead &arPathingStreamRead) {}

void MovementHandlerArbiter::SetInDataTracker(IMovementAgentDataTracker<IMovementHandlerAgent,
                                              MovementHandlerUpdateDataSmallDelta> &arTracker) {
    pInDataTracker = &arTracker;
}

void MovementHandlerArbiter::SetOutDataTracker(IMovementAgentDataTracker<IMovementHandlerAgent,
                                               MovementHandlerOutputDataSmallDelta> &arTracker) {
    pOutDataTracker = &arTracker;
}
