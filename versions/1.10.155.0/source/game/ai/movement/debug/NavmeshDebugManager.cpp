#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathingdoor.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/movement/debug/navmeshdebugmanager.h"
#include "game/ai/movement/debug/navmeshdebugmanager.local.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/tesforms/world/tesworldspace.h"

#undef BS_FILE
#define BS_FILE "AI\\Movement\\Debug\\NavmeshDebugManager.cpp"

namespace {

Connection::Connection(const BSNavmeshInfo &arSourceInfo, const BSNavmeshInfo &arDestInfo, bool abTwoWayConnection) :
                       bTwoWayConnection(abTwoWayConnection), pSourceInfo(&arSourceInfo), pDestInfo(&arDestInfo) {}

const BSNavmeshInfo *Connection::QSourceInfo() const {
    return pSourceInfo;
}

const BSNavmeshInfo *Connection::QDestInfo() const {
    return pDestInfo;
}

const BSTSmartPointer<const BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &DoorConnection::QSourceDoor() const {
    return spSourceDoor;
}

const BSTSmartPointer<const BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &DoorConnection::QDestDoor() const {
    return spDestDoor;
}

IsNavmeshInfoDisplayable::IsNavmeshInfoDisplayable(const TESWorldSpace *apCurrentWorldSpace) : pWorldSpace(apCurrentWorldSpace) {}

}  // namespace

NavmeshDebugManagerImpl::NavmeshDebugManagerImpl() {}

NavmeshDebugManagerImpl::~NavmeshDebugManagerImpl() {}

void NavmeshDebugManagerImpl::UpdateOverlay() {}

void NavmeshDebugManager::Update() {
    AutoMemContext memContext(MC_DEBUG_DATA, true, BS_FILE, 711);
}

void NavmeshDebugManager::Activate() {
    AutoMemContext memContext(MC_DEBUG_DATA, true, BS_FILE, 720);
    if (pImpl)
        pImpl->CreateOverlay();
}

void NavmeshDebugManager::Deactivate() {
    AutoMemContext memContext(MC_DEBUG_DATA, true, BS_FILE, 729);
    if (pImpl)
        pImpl->RemoveOverlay();
}
