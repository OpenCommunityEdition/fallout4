#include <float.h>
#include "bshavok/bhkcollisionquery.h"
#include "bspathfinding/pathfollowerstateshortcut.h"
#include "havok/source/physics/physics/collide/shape/convex/sphere/hknpsphereshape.h"

PathFollowerStateShortcut::PathFollowerStateShortcut() {
    spCastShape = 0;
    fNextTraceTime = -FLT_MAX;
    uiCurrentPathNodeIndex = 0xFFFFFFFF;
    uiCurrentTraceNodeIndex = 0xFFFFFFFF;
    bCanShortcut = false;
}
