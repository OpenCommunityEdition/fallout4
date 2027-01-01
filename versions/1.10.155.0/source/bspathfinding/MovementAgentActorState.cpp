#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingfacetarget.h"
#include "bspathfinding/imovementquerystate.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementsetstate.h"
#include "bspathfinding/movementagentactorstate.h"
#include "bspathfinding/movementparameters.h"
#include "bspathfinding/movementplannerupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

extern NiPoint3 DefaultRotationSpeedMultS;

SettingT<INISettingCollection> fBackPedalAngle("fBackPedalAngle:Pathfinding", 160.0f);

MovementAgentActorState::~MovementAgentActorState() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementSetState::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementQueryState::TypeString);
        pRegisterInterface = 0;
    }
}

void MovementAgentActorState::UnregisterWithController() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementSetState::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementQueryState::TypeString);
        pRegisterInterface = 0;
    }
}

const BSFixedString &MovementAgentActorState::GetAgentType() const {
    static BSFixedString typeString("Actor State");
    return typeString;
}

const BSFixedString &MovementAgentActorState::QClassAgentType() {
    static BSFixedString typeString("Actor State");
    return typeString;
}

unsigned char MovementAgentActorState::GetAgentSaveType() const {
    return 10;
}

unsigned char MovementAgentActorState::QClassAgentSaveType() {
    return 10;
}

void MovementAgentActorState::UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta &arMovementPlannerUpdateDataLargeDelta) {}

void MovementAgentActorState::SetFaceTarget(const BSPathingFaceTarget &arNewFaceTargetC) {
    SetFaceTarget(arNewFaceTargetC, DefaultRotationSpeedMultS.z, 1.0f);
}
