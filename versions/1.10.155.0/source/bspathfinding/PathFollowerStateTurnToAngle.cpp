#include "bspathfinding/bspathingfacetarget.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/ipathfollowerstate.h"
#include "bspathfinding/pathfollowerstateturntoangle.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

PathFollowerStateTurnToAngle::~PathFollowerStateTurnToAngle() {}

void PathFollowerStateTurnToAngle::Init(const BSPathingFaceTarget &arFaceTarget) {
    FaceTarget = arFaceTarget;
}

void PathFollowerStateTurnToAngle::SaveGame(BSPathingStreamWrite &arPathingStreamWrite,
                                            const ICheckEndReachedFunctorMapper &arICheckEndReachedFunctorMapper) const {
    FaceTarget.Write(arPathingStreamWrite);
}

void PathFollowerStateTurnToAngle::LoadGame(BSPathingStreamRead &arPathingStreamRead,
                                            const ICheckEndReachedFunctorMapper &arICheckEndReachedFunctorMapper) {
    FaceTarget.Read(arPathingStreamRead);
}
