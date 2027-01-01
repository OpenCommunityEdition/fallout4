#pragma once
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolversetup.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulation.h"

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
template <class TYPE> class hknpGrid;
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
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpMultithreadedSimulation);
    hknpMultithreadedSimulation();
    virtual void collide(hknpSimulationContext &, hknpSolverData *&);
    virtual void solve(hknpSimulationContext &, hknpSolverData *);
    virtual void checkConsistency(hknpWorld *, int);
protected:
    hknpSolverData *collideStage1(const hknpSimulationThreadContext &, hknpSimulationContext &);
    hknpSolverData *collideStage2(const hknpSimulationThreadContext &, hknpSimulationContext &);
    hknpSolverData *collideStage3(const hknpSimulationThreadContext &, hknpSimulationContext &);
    void processNarrowPhaseResults(hknpSimulationContext &, hknpCollisionCacheManager &, hknpSolverData &);
    void process2ndRoundNarrowPhaseResults(hknpSimulationContext &, hknpCollisionCacheManager &, hknpSolverData &);
    void solveStage1(hknpSimulationThreadContext *, hknpSimulationContext &, hknpSolverData *);
    void solveStage2(hknpSimulationThreadContext *, hknpSimulationContext &, hknpSolverData *);
    static void printGridSizes(const hknpSimulationThreadContext &, hknpGrid<hkBlockStreamBase::Range> *);
    static void checkConsistencyOfCollisionCaches(hknpWorld *, int, bool);
    Stage m_nextStage;
    hkBlockStream<hknpBodyIdPair> m_newBroadPhasePairs;
    hknpConstraintAtomSolverSetup::ConstraintStates m_constraintStates;
    hknpConstraintAtomSolverSetup::ConstraintGroups m_activeConstraintGroups;
    hknpConstraintAtomSolverSetup::ConstraintGroups m_reactivatedConstraintGroups;
    __declspec(align(16)) hknpSolverData *m_solverData;
    hkRefPtr<hknpPrepareNarrowPhaseTask> m_prepareNarrowPhaseTask;
    hkRefPtr<hknpNarrowPhaseTask> m_narrowPhaseTask;
    hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask> m_prepare2ndRoundNarrowPhaseTask;
    hkRefPtr<hknpNarrowPhaseTask> m_2ndRoundNarrowPhaseTask;
    hkRefPtr<hknpPrepareConstraintsTask> m_prepareConstraintsTask;
    hkRefPtr<hknpBuildConstraintJacobiansTask> m_buildConstraintsTask;
    hkRefPtr<hknpBuildConstraintJacobiansTask> m_2ndRoundBuildConstraintsTask;
    hkRefPtr<hknpSolverTask> m_solverTask;
};
