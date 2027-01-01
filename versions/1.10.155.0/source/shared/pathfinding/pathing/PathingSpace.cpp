#include <float.h>
#include "bspathfinding/bspathingspace.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/pathing/pathingspace.h"
#include "shared/tesforms/world/tesworldspace.h"

PathingSpace::PathingSpace() : pWorldSpace(0), eType(PATHING_SPACE_TYPE_INVALID) {}

PathingSpace::~PathingSpace() {}

bool PathingSpace::GetFlightMaximumHeightAtPosition(const NiPoint3 &arPos, float afRadius, float &arfHeight) const {
    arfHeight = -FLT_MAX;
    return eType == PATHING_SPACE_TYPE_WORLDSPACE && pWorldSpace->GetFlightMaxHeightAtPoint(arPos, afRadius, arfHeight);
}
