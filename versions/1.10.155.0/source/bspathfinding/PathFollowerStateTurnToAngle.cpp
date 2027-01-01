#include "bscore/bsassert.h"
#include "bspathfinding/bspathingfacetarget.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/ipathfollowerstate.h"
#include "bspathfinding/pathfollowerstateturntoangle.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

#undef BS_FILE
#define BS_FILE "PathFollowerStateTurnToAngle.cpp"

PathFollowerStateTurnToAngle::PathFollowerStateTurnToAngle() {
}

PathFollowerStateTurnToAngle::~PathFollowerStateTurnToAngle() {}

void PathFollowerStateTurnToAngle::Init(const BSPathingFaceTarget &arFaceTarget) {
    BSASSERT(46, arFaceTarget.eType != BSPathingFaceTarget::FACE_TARGET_NONE, "Invalid face target");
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
