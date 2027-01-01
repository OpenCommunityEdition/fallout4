#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementagentactoravoider.h"
#include "bspathfinding/movementagentactoravoider.local.h"
#include "bspathfinding/movementplannerupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#ifdef BETAVERSION
#include "bspathfinding/imovementdebugrenderinginterface.h"
#endif

namespace {

SettingT<INISettingCollection> bUseActorAvoidanceSC("bUseActorAvoidance:Pathfinding", true);
SettingT<INISettingCollection> fMinDistanceMovedSC("fMaxDistanceMoved:Pathfinding", 5.0f);
SettingT<INISettingCollection> fMaxDistanceMovedSC("fMaxDistanceMoved:Pathfinding", 50.0f);
SettingT<INISettingCollection> fMaxTimeSizeAvoidNodeSC("fMaxTimeSizeAvoidNode:Pathfinding", 1.0f);
SettingT<INISettingCollection> fMinAvoidanceRadiusSC("fMinAvoidanceRadius:Pathfinding", 256.0f);
SettingT<INISettingCollection> fMaxAvoidanceRadiusSC("fMaxAvoidanceRadius:Pathfinding", 512.0f);
SettingT<INISettingCollection> fAvoidanceTimeDeltaSC("fAvoidanceTimeDelta:Pathfinding", 3.0f);
SettingT<INISettingCollection> iMaxActorsToAvoidSC("iMaxActorsToAvoid:Pathfinding", 10);
SettingT<INISettingCollection> fMaxTimeBlockedByActorsSC("fMaxTimeBlockedByActors:Pathfinding", 1.0f);

}  // namespace

SettingT<INISettingCollection> fAvoidNodeRadiusAddSC("fAvoidNodeRadiusAdd:Pathfinding", 11.0f);
SettingT<INISettingCollection> fAvoidNodeCostSC("fAvoidNodeCost:Pathfinding", 24.0f);

IMovementQueryActorAvoidance::~IMovementQueryActorAvoidance() {}

MovementAgentActorAvoider::~MovementAgentActorAvoider() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(TypeString);
        pRegisterInterface = 0;
    }
}

const BSFixedString &MovementAgentActorAvoider::GetAgentType() const {
    static BSFixedString TypeString("Actor Avoider");
    return TypeString;
}

const BSFixedString &MovementAgentActorAvoider::QClassAgentType() {
    static BSFixedString TypeString("Actor Avoider");
    return TypeString;
}

unsigned char MovementAgentActorAvoider::GetAgentSaveType() const {
    return 11;
}

unsigned char MovementAgentActorAvoider::QClassAgentSaveType() {
    return 11;
}

const BSFixedString &MovementAgentActorAvoider::GetPlannerAgentType() const {
    static BSFixedString TypeString("Actor Avoider");
    return TypeString;
}

const BSFixedString &MovementAgentActorAvoider::GetPathManagerAgentType() const {
    static BSFixedString TypeString("Actor Avoider");
    return TypeString;
}

void MovementAgentActorAvoider::RegisterWithController(IMovementControllerRegisterInterface &arRegisterInterface) {
    pRegisterInterface = &arRegisterInterface;
    arRegisterInterface.RegisterInterface(IMovementQueryActorAvoidance::TypeString, *this);
}

void MovementAgentActorAvoider::UnregisterWithController() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementQueryActorAvoidance::TypeString);
        pRegisterInterface = 0;
    }
}

#ifdef BETAVERSION
IMovementDebugRenderingInterface *MovementAgentActorAvoider::GetDebugRenderingInterface() {
    if (this)
        return this;
    return 0;
}
#endif

void MovementAgentActorAvoider::UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta &arMovementPlannerUpdateDataLargeDelta) {}

void MovementAgentActorAvoider::SetNewPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer,
                                           const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer2) {
    spRequest = arTSmartPointer;
    spRequest->RemoveAvoidNodes(BSPathingAvoidNode::AVOID_NODE_SPHERE_ACTOR);
}

namespace {

bool FindAvoidInfoByNumericID(const AvoidActorInfo &arInfo, unsigned int auiActorID) {
    return arInfo.iActorID == auiActorID;
}

}  // namespace

void MovementAgentActorAvoider::OnPathComplete(const BSTSmartPointer<BSPathingRequest> &aspRequest) {
    AvoidActorsA.Clear();
}
