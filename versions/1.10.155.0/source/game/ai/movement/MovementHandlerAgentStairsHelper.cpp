#include "bsmain/xinisetting.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/movement/movementhandleragentstairshelper.h"

SettingT<INISettingCollection> fMinStairSpeedSC("fMinStairSpeed:Pathfinding", 80.0f);

namespace {

AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper> autoRegisterMovementHandlerAgentStairsHelper(MovementHandlerAgentStairsHelper::QClassAgentType(), MovementHandlerAgentStairsHelper::QClassAgentSaveType());

}  // namespace

MovementHandlerAgentStairsHelper::MovementHandlerAgentStairsHelper() : pActor(0) {}

MovementHandlerAgentStairsHelper::~MovementHandlerAgentStairsHelper() {}

const BSFixedString &MovementHandlerAgentStairsHelper::GetAgentType() const {
    static BSFixedString typeString("Stairs Helper");
    return typeString;
}

const BSFixedString &MovementHandlerAgentStairsHelper::QClassAgentType() {
    static BSFixedString typeString("Stairs Helper");
    return typeString;
}

unsigned char MovementHandlerAgentStairsHelper::GetAgentSaveType() const {
    return 135;
}

unsigned char MovementHandlerAgentStairsHelper::QClassAgentSaveType() {
    return 135;
}

void MovementHandlerAgentStairsHelper::RegisterWithController(IMovementControllerRegisterInterface &arRegisterInterface) {
    pRegisterInterface = &arRegisterInterface;
}

void MovementHandlerAgentStairsHelper::UnregisterWithController() {
    pRegisterInterface = 0;
}

void MovementHandlerAgentStairsHelper::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}
