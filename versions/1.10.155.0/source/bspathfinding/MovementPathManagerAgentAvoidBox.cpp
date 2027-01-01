#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/movementpathmanageragentavoidbox.local.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

SettingT<INISettingCollection> bUseActorAvoidBox("bUseActorAvoidBox:Pathfinding", true);
SettingT<INISettingCollection> fDefaultAvoidBoxAvoidNodeRadiusSC("fDefaultAvoidBoxAvoidNodeRadius:Pathfinding", 32.0f);
SettingT<INISettingCollection> bAvoidBoxTriggersFailure("bAvoidBoxTriggersFailure:Pathfinding", false);
SettingT<INISettingCollection> fMaxDistanceToOpenDoor("fMaxDistanceToOpenDoor:Pathfinding", 150.0f);

namespace {

SkipJumpNode::SkipJumpNode(float afDesiredDistance, BSPathingLocation &arInOutLocation, NiPoint3 &arInOutTangent) : fDesiredDistance(afDesiredDistance), rInOutLocation(arInOutLocation), rInOutTangent(arInOutTangent), bFoundJumpNode(false) {}

IsTeleportDoorOnPath::IsTeleportDoorOnPath(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &aspDoor) : rspDoor(aspDoor), bIsDoorOnPath(false) {}

bool IsTeleportDoorOnPath::QDoorOnPath() const {
    return bIsDoorOnPath;
}

bool IsClosedDoorOnPath::QDoorOnPath() const {
    return IsDoorOnPath;
}

}  // namespace
