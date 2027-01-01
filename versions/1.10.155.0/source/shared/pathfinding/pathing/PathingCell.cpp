#include "bspathfinding/bspathingcell.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/pathing/pathingcell.h"
#include "shared/pathfinding/pathing/pathingcellinfo.h"

PathingCell::PathingCell() {}

PathingCell::PathingCell(const PathingCellInfo &arInfo) : Info(arInfo) {}

PathingCell::~PathingCell() {}

bool PathingCell::QValid() const {
    return Info.QWorldSpaceID() != 0 || Info.QCellID() != 0;
}
