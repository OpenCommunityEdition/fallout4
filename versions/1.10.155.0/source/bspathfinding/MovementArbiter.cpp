#include "bscore/bstsingleton.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementdebugrenderinginterface.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementarbiter.h"
#include "bssystem/bstsmartpointer.h"

MovementArbiter::MovementArbiter() {
    pMovementState = &BSTSingletonImplicit<NullMovementState>::QInstance();
}

MovementArbiter::~MovementArbiter() {}

void MovementArbiter::RegisterWithController(IMovementControllerRegisterInterface &arIMovementControllerRegisterInterface) {}

void MovementArbiter::Activate() {}

void MovementArbiter::Init(BSPathingStreamRead &arPathingStreamRead) {}

void MovementArbiter::Kill() {}

void MovementArbiter::Deactivate() {}

void MovementArbiter::UnregisterWithController() {}

IMovementDebugRenderingInterface *MovementArbiter::GetDebugRenderingInterface() {
    return 0;
}

void MovementArbiter::SaveGame(BSPathingStreamWrite &arPathingStreamWrite) const {}

void MovementArbiter::LoadGame(BSPathingStreamRead &arPathingStreamRead) {}

bool MovementArbiter::AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {
    return false;
}

bool MovementArbiter::RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {
    return false;
}

void MovementArbiter::RemoveAllAgents() {}
