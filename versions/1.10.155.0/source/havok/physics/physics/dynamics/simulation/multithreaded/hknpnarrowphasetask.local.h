#pragma once
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpcollisionpair.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpnarrowphasetask.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"

class hknpSimulationThreadContext;

struct hknpNarrowPhaseWriters {
    hknpNarrowPhaseWriters(const hknpSimulationThreadContext &, hknpSolverData::ThreadData *, hknpNarrowPhaseTask::ThreadOutput &, hknpNarrowPhaseTask::InputType);
    ~hknpNarrowPhaseWriters();
protected:
    void init(const hknpSimulationThreadContext &, hknpSolverData::ThreadData *, hknpNarrowPhaseTask::ThreadOutput &, hknpNarrowPhaseTask::InputType);
public:
    hknpCollisionCacheWriter m_cacheWriter;
    hknpCollisionCacheWriter m_childCacheWriter;
    hknpCollisionCacheWriter m_inactiveCacheWriter;
    hknpCollisionCacheWriter m_inactiveChildCacheWriter;
    hknpCsContactJacWriter m_movingJacobianWriter;
    hknpCsContactJacWriter m_fixedJacobianWriter;
    hknpCdPairWriter m_activePairWriter;
    hknpCollisionCacheWriter m_crossGridCacheWriter;
    hknpCollisionCacheWriter m_crossGridChildCacheWriter;
    hknpCsContactJacWriter m_crossGridJacobianWriter;
};
