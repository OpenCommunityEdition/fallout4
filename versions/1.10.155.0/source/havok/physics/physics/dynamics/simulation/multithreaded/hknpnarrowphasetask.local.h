#pragma once
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpcollisionpair.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpnarrowphasetask.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"

class hknpSimulationThreadContext;

struct hknpNarrowPhaseWriters {
    hknpNarrowPhaseWriters(const hknpSimulationThreadContext &, hknpSolverData::ThreadData *, hknpNarrowPhaseTask::ThreadOutput &, hknpNarrowPhaseTask::InputType);
    ~hknpNarrowPhaseWriters();
protected:
    void init(const hknpSimulationThreadContext &, hknpSolverData::ThreadData *, hknpNarrowPhaseTask::ThreadOutput &, hknpNarrowPhaseTask::InputType);
public:
    hknpCollisionCacheWriter m_cacheWriter;  // 0x0
    hknpCollisionCacheWriter m_childCacheWriter;  // 0x28
    hknpCollisionCacheWriter m_inactiveCacheWriter;  // 0x50
    hknpCollisionCacheWriter m_inactiveChildCacheWriter;  // 0x78
    hknpCsContactJacWriter m_movingJacobianWriter;  // 0xa0
    hknpCsContactJacWriter m_fixedJacobianWriter;  // 0xd0
    hknpCdPairWriter m_activePairWriter;  // 0x100
    hknpCollisionCacheWriter m_crossGridCacheWriter;  // 0x128
    hknpCollisionCacheWriter m_crossGridChildCacheWriter;  // 0x150
    hknpCsContactJacWriter m_crossGridJacobianWriter;  // 0x178
};
