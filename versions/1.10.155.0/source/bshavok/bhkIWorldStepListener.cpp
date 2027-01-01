#include "bshavok/bhkiworldsteplistener.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"

void bhkIWorldStepListener::BeforeWholePhysicsUpdate_GenerateGraphImpl(int aiValue, hkTaskGraph *apTaskGraph) {}

void bhkIWorldStepListener::BeforeWholePhysicsUpdate_FinishImpl() {}

void bhkIWorldStepListener::BeforeAnyPhysicsStep_GenerateGraphImpl(int aiValue, hkTaskGraph *apTaskGraph, float afValue, float afValue2) {}

void bhkIWorldStepListener::BeforeAnyPhysicsStep_FinishImpl(float afValue, float afValue2) {}

void bhkIWorldStepListener::BetweenPhysicsCollideAndSolve_GenerateGraphImpl(int aiValue, hkTaskGraph *apTaskGraph,
                                                                            hknpSolverData *apHknpSolverData, float afValue,
                                                                            float afValue2) {}

void bhkIWorldStepListener::BetweenPhysicsCollideAndSolve_FinishImpl(hknpSolverData *apHknpSolverData, float afValue, float afValue2) {}

void bhkIWorldStepListener::AfterAnyPhysicsStep_GenerateGraphImpl(int aiValue, hkTaskGraph *apTaskGraph, float afValue, float afValue2) {}

void bhkIWorldStepListener::AfterAnyPhysicsStep_FinishImpl(float afValue, float afValue2) {}

void bhkIWorldStepListener::AfterWholePhysicsUpdate_GenerateGraphImpl(int aiValue, hkTaskGraph *apTaskGraph) {}

void bhkIWorldStepListener::AfterWholePhysicsUpdate_FinishImpl() {}
