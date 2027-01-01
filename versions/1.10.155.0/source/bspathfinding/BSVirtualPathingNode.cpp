#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/bsvirtualpathingnode.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessageactivatedoor.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

BSVirtualPathingNode::BSVirtualPathingNode(const BSVirtualPathingNode &arNode) : Location(arNode.Location),
                                           spActionAtNode(arNode.spActionAtNode) {}

BSVirtualPathingNode::BSVirtualPathingNode(const BSPathingLocation &arLocation, unsigned char aspDoor) : Location(arLocation) {
    spActionAtNode = 0;
    Location.SetClientByte(aspDoor);
}

BSVirtualPathingNode::~BSVirtualPathingNode() {}

void BSVirtualPathingNode::CreateDrawNode(NiPointer<NiNode> &arPointer) {}

void BSVirtualPathingNode::Read(BSPathingStreamRead &arStream) {
    Location.Read(arStream);
    BSTPathingFactoryManager<MovementMessage, BSTSmartPointerIntrusiveRefCount, 64>::Read(arStream, spActionAtNode);
}

bool BSVirtualPathingNode::IsVirtualTeleportDoorNode() const {
    return spActionAtNode && spActionAtNode->GetType() == MovementMessageActivateDoor::GetClassType();
}
