#include "bshavok/bhkworld.h"
#include "bspathfinding/bspathingcell.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/pathing/pathingcell.h"
#include "shared/pathfinding/pathing/pathingcellinfo.h"
#include "shared/tesforms/world/tesobjectcell.h"

PathingCell::PathingCell() {}

PathingCell::PathingCell(const PathingCellInfo &arInfo) : Info(arInfo) {}

PathingCell::~PathingCell() {}

bhkWorld *PathingCell::GetBhkWorld() const {
    TESObjectCELL *pCell = GetCell();
    if (pCell)
        return pCell->GetbhkWorld();
    return 0;
}

bool PathingCell::QValid() const {
    return Info.QWorldSpaceID() != 0 || Info.QCellID() != 0;
}
