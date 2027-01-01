#include <float.h>
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementplanneragentnavmeshbounds.h"
#include "bspathfinding/movementplanneragentnavmeshbounds.local.h"
#include "bspathfinding/movementplannerupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#ifdef BETAVERSION
#include "bspathfinding/imovementdebugrenderinginterface.h"
#endif

SettingT<INISettingCollection> fNavmeshBoundsMinTimeOfImpactSC("fNavmeshBoundsMinTimeOfImpact:Pathfinding", 0.0333f);

namespace {

SettingT<INISettingCollection> fNavmeshBoundsActorRadiusMultiplierSC("fNavmeshBoundsActorRadiusMultiplier:Pathfinding", 1.0f);

}  // namespace

void MovementPlannerAgentNavmeshBounds::RegisterWithController(IMovementControllerRegisterInterface &arRegisterInterface) {
    pRegisterInterface = &arRegisterInterface;
}

void MovementPlannerAgentNavmeshBounds::UnregisterWithController() {
    if (pRegisterInterface)
        pRegisterInterface = 0;
}

#ifdef BETAVERSION
IMovementDebugRenderingInterface *MovementPlannerAgentNavmeshBounds::GetDebugRenderingInterface() {
    if (this)
        return this;
    return 0;
}
#endif

const BSFixedString &MovementPlannerAgentNavmeshBounds::GetAgentType() const {
    static BSFixedString typeString("NavMesh Bounds");
    return typeString;
}

const BSFixedString &MovementPlannerAgentNavmeshBounds::QClassAgentType() {
    static BSFixedString typeString("NavMesh Bounds");
    return typeString;
}

unsigned char MovementPlannerAgentNavmeshBounds::GetAgentSaveType() const {
    return 15;
}

unsigned char MovementPlannerAgentNavmeshBounds::QClassAgentSaveType() {
    return 15;
}

const BSFixedString &MovementPlannerAgentNavmeshBounds::GetPlannerAgentType() const {
    return GetAgentType();
}

const BSFixedString &MovementPlannerAgentNavmeshBounds::GetPathManagerAgentType() const {
    return GetAgentType();
}

void MovementPlannerAgentNavmeshBounds::UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta &arMovementPlannerUpdateDataLargeDelta) {}

void MovementPlannerAgentNavmeshBounds::SetNewPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspRequest,
                                                   const BSTSmartPointer<BSPathingSolution,
                                                   BSTSmartPointerIntrusiveRefCount> &aspSolution) {
    float fDeceleration = aspRequest->QDefaultParameters()->GetDeceleration();
    fTimeSinceLastRequest = FLT_MAX;
    fNormalizedDeceleration = fDeceleration;
    spPath = aspSolution;
    fNormalizedPathSpeed = aspRequest->QDefaultParameters()->GetMaxSpeed();
}

namespace {

bool CheckPathAgainstPolygonFunctor::QIntersects() const {
    return bResult;
}

}  // namespace

void MovementPlannerAgentNavmeshBounds::AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest,
                                                                 BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {}
