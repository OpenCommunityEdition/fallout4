#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementplannerupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/movement/movementplanneragentwarp.h"

const BSFixedString IMovementSetWarp::TypeString("IMovementSetWarp");

namespace {

AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp> autoRegisterMovementPathManagerAgentFailSafeWarp(MovementPlannerAgentWarp::QClassAgentType(), MovementPlannerAgentWarp::QClassAgentSaveType());
SettingT<INISettingCollection> bWarpOnConsecutiveFailuresSC("bWarpOnConsecutiveFailures:Pathfinding", true);
SettingT<INISettingCollection> iWarpMaxPathFailureCountSC("iWarpMaxPathFailureCount:Pathfinding", 3);
SettingT<INISettingCollection> fWarpRequestActorRadiusSC("fWarpRequestActorRadius:Pathfinding", 5.0f);
SettingT<INISettingCollection> fWarpPathOffsetSC("fWarpPathOffset:Pathfinding", 100.0f);
SettingT<INISettingCollection> fWarpMaxTimeSC("fWarpMaxTime:Pathfinding", 4.0f);
SettingT<INISettingCollection> fMinFailureDistanceSC("fMinFailureDistance:Pathfinding", 50.0f);

}  // namespace

IMovementSetWarp::~IMovementSetWarp() {}

const BSFixedString &MovementPlannerAgentWarp::GetAgentType() const {
    static BSFixedString typeString("FailSafe Warp");
    return typeString;
}

const BSFixedString &MovementPlannerAgentWarp::QClassAgentType() {
    static BSFixedString typeString("FailSafe Warp");
    return typeString;
}

unsigned char MovementPlannerAgentWarp::GetAgentSaveType() const {
    return 139;
}

unsigned char MovementPlannerAgentWarp::QClassAgentSaveType() {
    return 139;
}

void MovementPlannerAgentWarp::RegisterWithController(IMovementControllerRegisterInterface &arRegisterInterface) {
    pRegisterInterface = &arRegisterInterface;
    arRegisterInterface.RegisterInterface(IMovementSetWarp::TypeString, *this);
}

void MovementPlannerAgentWarp::UnregisterWithController() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementSetWarp::TypeString);
        pRegisterInterface = 0;
    }
}

void MovementPlannerAgentWarp::Kill() {
    pActor = 0;
}

void MovementPlannerAgentWarp::UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta &arMovementPlannerUpdateDataLargeDelta) {}

void MovementPlannerAgentWarp::OnCommandModeTravel() {
    uiPathFailureCount = 0;
}
