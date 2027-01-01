#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/imovementpathmanageragent.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementavoidboxquery.h"
#include "bspathfinding/movementpathmanageragentavoidbox.h"
#include "bspathfinding/movementpathmanageragentavoidbox.local.h"
#include "bspathfinding/movementpathmanagerupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
#include "bspathfinding/imovementdebugrenderinginterface.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#endif

extern SettingT<INISettingCollection> bUseActorAvoidBox;
extern SettingT<INISettingCollection> fDefaultAvoidBoxAvoidNodeRadiusSC;

SettingT<INISettingCollection> bUseActorAvoidBox("bUseActorAvoidBox:Pathfinding", true);
SettingT<INISettingCollection> fDefaultAvoidBoxAvoidNodeRadiusSC("fDefaultAvoidBoxAvoidNodeRadius:Pathfinding", 32.0f);
SettingT<INISettingCollection> bAvoidBoxTriggersFailure("bAvoidBoxTriggersFailure:Pathfinding", false);
SettingT<INISettingCollection> fMaxDistanceToOpenDoor("fMaxDistanceToOpenDoor:Pathfinding", 150.0f);

MovementPathManagerAgentAvoidBox::MovementPathManagerAgentAvoidBox() : MyID(0), pRegisterInterface(0), eState(IDLE),
    fNormalizedDeceleration(0.0f) {
}

const BSFixedString &MovementPathManagerAgentAvoidBox::GetAgentType() const {
    static BSFixedString typeString("Avoid Box");
    return typeString;
}

const BSFixedString &MovementPathManagerAgentAvoidBox::QClassAgentType() {
    static BSFixedString typeString("Avoid Box");
    return typeString;
}

unsigned char MovementPathManagerAgentAvoidBox::GetAgentSaveType() const {
    return 16;
}

unsigned char MovementPathManagerAgentAvoidBox::QClassAgentSaveType() {
    return 16;
}

void MovementPathManagerAgentAvoidBox::RegisterWithController(IMovementControllerRegisterInterface &arRegisterInterface) {
    pRegisterInterface = &arRegisterInterface;
}

void MovementPathManagerAgentAvoidBox::UnregisterWithController() {
    if (pRegisterInterface)
        pRegisterInterface = 0;
}

#ifdef BETAVERSION
IMovementDebugRenderingInterface *MovementPathManagerAgentAvoidBox::GetDebugRenderingInterface() {
    if (this)
        return this;
    return 0;
}
#endif

void MovementPathManagerAgentAvoidBox::Deactivate() {
    ClearPath();
}

void MovementPathManagerAgentAvoidBox::PathManagerUpdate(const MovementPathManagerUpdateData &arUpdateData,
                                                         MovementPathManagerAgentReturnData &arReturnData) {
    arReturnData.eResult = MovementPathManagerAgentReturnData::CONTINUE_PATHING;
    if (bUseActorAvoidBox.Bool()) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(Lock);
        MovementPathManagerAgentReturnData::AGENT_RESULT eUpdate = Update(arUpdateData);
        arReturnData.eResult = eUpdate;
        if (eUpdate == MovementPathManagerAgentReturnData::SHOULD_FAIL) {
            arReturnData.FailureLocation = AvoidBoxQuery.Location;
            arReturnData.fFailureRadius = fDefaultAvoidBoxAvoidNodeRadiusSC.Float();
        }
    }
}

namespace {

SkipJumpNode::SkipJumpNode(float afDesiredDistance, BSPathingLocation &arInOutLocation, NiPoint3 &arInOutTangent) :
                           fDesiredDistance(afDesiredDistance), rInOutLocation(arInOutLocation), rInOutTangent(arInOutTangent),
                           bFoundJumpNode(false) {}

IsTeleportDoorOnPath::IsTeleportDoorOnPath(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &aspDoor) :
                                           rspDoor(aspDoor), bIsDoorOnPath(false) {}

bool IsTeleportDoorOnPath::QDoorOnPath() const {
    return bIsDoorOnPath;
}

bool IsClosedDoorOnPath::QDoorOnPath() const {
    return IsDoorOnPath;
}

}  // namespace

void MovementPathManagerAgentAvoidBox::AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest,
                                                                BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {}

#ifdef BETAVERSION
void MovementPathManagerAgentAvoidBox::EnableDebugRendering() {
    CreateDebugGeometry(NiColorA::BLUE);
}
#endif
