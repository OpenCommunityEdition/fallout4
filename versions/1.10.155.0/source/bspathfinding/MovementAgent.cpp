#include "bscore/bstsingleton.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementdebugrenderinginterface.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementagent.h"
#include "bssystem/bstsmartpointer.h"

MovementAgent::MovementAgent() {
    pMovementState = &BSTSingletonImplicit<NullMovementState>::QInstance();
}

MovementAgent::~MovementAgent() {}

void MovementAgent::RegisterWithController(IMovementControllerRegisterInterface &arIMovementControllerRegisterInterface) {}

void MovementAgent::Activate() {}

void MovementAgent::Init(BSPathingStreamRead &arPathingStreamRead) {}

void MovementAgent::Kill() {}

void MovementAgent::Deactivate() {}

void MovementAgent::UnregisterWithController() {}

IMovementDebugRenderingInterface *MovementAgent::GetDebugRenderingInterface() {
    return 0;
}

void MovementAgent::SaveGame(BSPathingStreamWrite &arPathingStreamWrite) const {}

void MovementAgent::LoadGame(BSPathingStreamRead &arPathingStreamRead) {}

void MovementAgent::FinishLoadGame() {}
