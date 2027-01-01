#include "bscore/bstarray.h"
#include "bspathfinding/bspathinglocation.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/movement/debug/checkquesttargetpath.h"
#include "shared/pathfinding/pathing/pathingdoor.h"

namespace { extern BSTArray<BSTSmartPointer<PathingDoor, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> PlayerPathDoors; }
namespace { extern BSPathingLocation PlayerStartLocation; }
namespace { extern BSPathingLocation PlayerEndLocation; }

CheckQuestTargetPath::~CheckQuestTargetPath() {
    PlayerPathDoors.Clear(true);
}

void CheckQuestTargetPath::SetStart(const BSPathingLocation &arStartLocation) {
    PlayerPathDoors.Clear(true);
    PlayerStartLocation = arStartLocation;
}

void CheckQuestTargetPath::SetEnd(const BSPathingLocation &arEndLocation) {
    PlayerEndLocation = arEndLocation;
}
