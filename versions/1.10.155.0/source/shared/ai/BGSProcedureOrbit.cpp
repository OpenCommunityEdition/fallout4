#include "shared/ai/bgsprocedureorbit.h"
#include "shared/pathfinding/pathing/pathingrequest.h"

unsigned int BGSProcedureOrbit::GetNumParamsExpected() const {
    return 5;
}

bool BGSProcedureOrbit::GetContinueWhenDone() const {
    return true;
}

BGSProcedureOrbitExecState::BGSProcedureOrbitExecState() : pTargetLocation(0), bInitInFlight(false), bHasPathingRequest(false) {}

BGSProcedureOrbitExecState::~BGSProcedureOrbitExecState() {
    BGSProcedureOrbitExecState::RecycleChildren();
}
