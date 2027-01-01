#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/imovementhandleragent.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/movement/movementhandleragentsprintactiontrigger.h"

SettingT<INISettingCollection> fSprintAccelerationMultSC("fSprintAccelerationMult:Pathfinding", 10.0f);
SettingT<INISettingCollection> fSprintDistToPathThresholdRadiusMultSC("fSprintDistToPathThresholdRadiusMult:Pathfinding", 0.5f);
SettingT<INISettingCollection> fSprintAngleToPathThresholdSC("fSprintAngleToPathThreshold:Pathfinding", 5.0f);

namespace {

AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger> autoRegisterMovementHandlerAgentSprintActionTrigger(MovementHandlerAgentSprintActionTrigger::QClassAgentType(), MovementHandlerAgentSprintActionTrigger::QClassAgentSaveType());

}  // namespace

MovementHandlerAgentSprintActionTrigger::MovementHandlerAgentSprintActionTrigger() {
    MyID = 0;
    pRegisterInterface = 0;
    eState = SEND_EVENTS;
    bWantSprinting = false;
    bCrippled = false;
}

MovementHandlerAgentSprintActionTrigger::~MovementHandlerAgentSprintActionTrigger() {}

const BSFixedString &MovementHandlerAgentSprintActionTrigger::GetAgentType() const {
    static BSFixedString typeString("Sprint Action Trigger");
    return typeString;
}

const BSFixedString &MovementHandlerAgentSprintActionTrigger::QClassAgentType() {
    static BSFixedString typeString("Sprint Action Trigger");
    return typeString;
}

unsigned char MovementHandlerAgentSprintActionTrigger::GetAgentSaveType() const {
    return 134;
}

unsigned char MovementHandlerAgentSprintActionTrigger::QClassAgentSaveType() {
    return 134;
}

void MovementHandlerAgentSprintActionTrigger::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}

void MovementHandlerAgentSprintActionTrigger::SetSprinting(bool abSprinting) {
    bWantSprinting = abSprinting;
}

bool MovementHandlerAgentSprintActionTrigger::GetWantSprinting() const {
    return bWantSprinting && !bCrippled;
}

bool MovementHandlerAgentSprintActionTrigger::GetWantSprintingInternal() const {
    return bWantSprinting && !bCrippled;
}

void MovementHandlerAgentSprintActionTrigger::SetCrippled(bool abCrippled) {
    bCrippled = abCrippled;
}

bool MovementHandlerAgentSprintActionTrigger::CanSprint() const {
    return !bCrippled;
}
