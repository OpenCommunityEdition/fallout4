#pragma once
#include "havok/physics/physics/dynamics/simulation/hknpsimulation.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolversetup.h"

class hknpBuildConstraintJacobiansTask;
class hknpCollisionCacheManager;
class hknpNarrowPhaseTask;
class hknpPrepare2ndRoundNarrowPhaseTask;
class hknpPrepareConstraintsTask;
class hknpPrepareNarrowPhaseTask;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
class hknpSolverTask;
class hknpWorld;
struct hknpBodyIdPair;
template <class T> class hknpGrid;
namespace hkBlockStreamBase { class Range; }

class hknpMultithreadedSimulation : public hknpSimulation {
public:
    enum Stage {
        STAGE_COLLIDE_1,
        STAGE_COLLIDE_2,
        STAGE_COLLIDE_3,
        STAGE_SOLVE_1,
        STAGE_SOLVE_2,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpMultithreadedSimulation();
    virtual void collide(hknpSimulationContext &, hknpSolverData *&);
    virtual void solve(hknpSimulationContext &, hknpSolverData *);
    virtual void checkConsistency(hknpWorld *, int);
protected:
    hknpSolverData * collideStage1(const hknpSimulationThreadContext &, hknpSimulationContext &);
    hknpSolverData * collideStage2(const hknpSimulationThreadContext &, hknpSimulationContext &);
    hknpSolverData * collideStage3(const hknpSimulationThreadContext &, hknpSimulationContext &);
    void processNarrowPhaseResults(hknpSimulationContext &, hknpCollisionCacheManager &, hknpSolverData &);
    void process2ndRoundNarrowPhaseResults(hknpSimulationContext &, hknpCollisionCacheManager &, hknpSolverData &);
    void solveStage1(hknpSimulationThreadContext *, hknpSimulationContext &, hknpSolverData *);
    void solveStage2(hknpSimulationThreadContext *, hknpSimulationContext &, hknpSolverData *);
    static void printGridSizes(const hknpSimulationThreadContext &, hknpGrid<hkBlockStreamBase::Range> *);
    static void checkConsistencyOfCollisionCaches(hknpWorld *, int, bool);
    hknpMultithreadedSimulation::Stage m_nextStage;  // 0x8
    hkBlockStream<hknpBodyIdPair> m_newBroadPhasePairs;  // 0x10
    hknpConstraintAtomSolverSetup::ConstraintStates m_constraintStates;  // 0x110
    hknpConstraintAtomSolverSetup::ConstraintGroups m_activeConstraintGroups;  // 0x128
    hknpConstraintAtomSolverSetup::ConstraintGroups m_reactivatedConstraintGroups;  // 0x138
    hknpSolverData * m_solverData;  // 0x150
    hkRefPtr<hknpPrepareNarrowPhaseTask> m_prepareNarrowPhaseTask;  // 0x158
    hkRefPtr<hknpNarrowPhaseTask> m_narrowPhaseTask;  // 0x160
    hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask> m_prepare2ndRoundNarrowPhaseTask;  // 0x168
    hkRefPtr<hknpNarrowPhaseTask> m_2ndRoundNarrowPhaseTask;  // 0x170
    hkRefPtr<hknpPrepareConstraintsTask> m_prepareConstraintsTask;  // 0x178
    hkRefPtr<hknpBuildConstraintJacobiansTask> m_buildConstraintsTask;  // 0x180
    hkRefPtr<hknpBuildConstraintJacobiansTask> m_2ndRoundBuildConstraintsTask;  // 0x188
    hkRefPtr<hknpSolverTask> m_solverTask;  // 0x190
};
