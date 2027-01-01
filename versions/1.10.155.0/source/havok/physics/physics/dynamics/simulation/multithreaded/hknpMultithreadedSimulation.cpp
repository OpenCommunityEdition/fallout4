#include "havok/physics/physics/dynamics/simulation/hknpsimulation.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationcontext.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpconstraintsetuptask.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpmultithreadedsimulation.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpnarrowphasetask.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpprepare2ndroundnarrowphasetask.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknppreparenarrowphasetask.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpsolvertask.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/physics/physics/dynamics/world/cachemanager/hknpcollisioncachemanager.h"
#include "havok/source/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

hknpMultithreadedSimulation::hknpMultithreadedSimulation() : m_nextStage(STAGE_COLLIDE_1) {
}

void hknpMultithreadedSimulation::checkConsistencyOfCollisionCaches(hknpWorld *world, int checkFlags, bool allowNewGridsToBeInvalid) {
    checkConsistencyOfCacheGrids(world, checkFlags, world->m_collisionCacheManager->m_cacheStream,
        world->m_collisionCacheManager->m_childCacheStream, &world->m_collisionCacheManager->m_cacheGrid, 0, false);
    checkConsistencyOfCacheStream(world, checkFlags, world->m_collisionCacheManager->m_newCacheStream,
        world->m_collisionCacheManager->m_newChildCacheStream, false);
    if (allowNewGridsToBeInvalid) {
        checkConsistencyOfCacheStream(world, checkFlags, world->m_collisionCacheManager->m_mergeCacheStream,
            world->m_collisionCacheManager->m_mergeChildCacheStream, true);
        return;
    }
    checkConsistencyOfCacheGrids(world, checkFlags, world->m_collisionCacheManager->m_mergeCacheStream,
        world->m_collisionCacheManager->m_mergeChildCacheStream, &world->m_collisionCacheManager->m_mergeCacheGrid, 0, true);
}

void hknpMultithreadedSimulation::checkConsistency(hknpWorld *apHknpWorld, int aiValue) {
    checkConsistencyOfCollisionCaches(apHknpWorld, aiValue, false);
}

void hknpMultithreadedSimulation::collide(hknpSimulationContext &simulationContext, hknpSolverData *&solverDataOut) {
    hknpSimulationThreadContext *pThreadContext = simulationContext.getThreadContext();
    hknpSolverData *pSolverData = 0;
    switch (m_nextStage) {
    case STAGE_COLLIDE_1:
        pSolverData = collideStage1(*pThreadContext, simulationContext);
        break;
    case STAGE_COLLIDE_2:
        pSolverData = collideStage2(*pThreadContext, simulationContext);
        break;
    case STAGE_COLLIDE_3:
        pSolverData = collideStage3(*pThreadContext, simulationContext);
        break;
    default:
        return;
    }
    if (pSolverData)
        solverDataOut = pSolverData;
}
