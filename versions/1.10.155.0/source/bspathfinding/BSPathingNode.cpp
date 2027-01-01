#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "bscore/memorymanager.h"
#include "bsmenu/idebugtext.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessageactivatedoor.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

BSPathingNode::BSPathingNode(const BSPathingNode &arNode) : Location(arNode.Location), spActionAtNode(arNode.spActionAtNode),
                             Tangent(arNode.Tangent) {}

BSPathingNode::BSPathingNode(const BSPathingLocation &arLocation, const NiPoint3 &arTangent) : Location(arLocation), Tangent(arTangent) {
    Location.SetClientByte(0);
}

BSPathingNode::~BSPathingNode() {}

void BSPathingNode::SetTeleportDoor(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &aspDoor) {
    BSPathingLocation kPathingLocation;
    if (aspDoor) {
        if (aspDoor->GetThisSideDoorLoc(kPathingLocation))
            Location.SetLocation(kPathingLocation.GetLocation());
        else
            BSWARNING(WARN_PATHFINDING, "BSPathingNode::SetTeleportDoor() - Invalid door location");
        spActionAtNode = new MovementMessageActivateDoor(aspDoor);
    } else {
        BSWARNING(WARN_PATHFINDING, "nullptr Teleport door passed in to BSPathingNode::SetTeleportDoor");
    }
}

void BSPathingNode::CreateDrawNode(NiPointer<NiNode> &arPointer) {}

void BSPathingNode::PrintDebugText(IDebugText *apDebugText) {}

bool BSPathingNode::IsTeleportDoorNode() const {
    return spActionAtNode && spActionAtNode->GetType() == MovementMessageActivateDoor::GetClassType();
}

void BSPathingNode::SetActionAtNode(const BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> &aspActionAtNode) {
    spActionAtNode = aspActionAtNode;
}
