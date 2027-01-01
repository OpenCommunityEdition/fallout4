#include "bspathfinding/bspathingfacetarget.h"
#include "bspathfinding/bspathingrequest.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestrotate.h"

PathingRequestRotate::PathingRequestRotate(const PathingRequestRotate &arFaceTarget) : PathingRequest(arFaceTarget) {}

PathingRequestRotate::PathingRequestRotate(const BSPathingFaceTarget &arFaceTarget) {
    Goal.SetFaceTarget(arFaceTarget);
}
