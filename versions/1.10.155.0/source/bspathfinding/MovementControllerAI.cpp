#include "bscore/bsscraparray.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementcontrollerai.h"
#include "bspathfinding/movementcontrollerai.local.h"

void MovementControllerAI::SetDataTracker(IMovementControllerDataTracker &arTracker) {
    pDataTracker = &arTracker;
}

namespace {

AddAgentToArbiters::AddAgentToArbiters(MovementControllerAI &arMovementController, const BSScrapArray<BSTTuple<unsigned int, unsigned int> > &arArbitersA) : rMovementController(arMovementController), rArbitersA(arArbitersA) {}

}  // namespace

MovementControllerAI::KillAgentFunctor::KillAgentFunctor(MovementControllerAI &arMovementController, const BSScrapArray<BSTTuple<unsigned int, unsigned int> > &arArbitersActiveInDescription) : rMovementController(arMovementController), rArbitersActiveInDescription(arArbitersActiveInDescription) {}
