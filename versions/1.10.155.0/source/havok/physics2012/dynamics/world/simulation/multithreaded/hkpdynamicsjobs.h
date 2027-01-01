#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/physics/hkstepinfo.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics2012/collide/agent3/machine/nn/hkpagentnntrack.h"
#include "havok/physics2012/dynamics/world/commandqueue/hkpphysicscommandqueue.h"
#include "havok/physics2012/dynamics/world/simulation/continuous/hkpcontinuoussimulation.h"

class hkStepInfo;
class hkpConstraintQueryIn;
class hkpEntity;
class hkpShapeKeyTrack;
class hkpSimulationIsland;
class hkpSolveIntegrateVelocitiesJob;
class hkpVelocityAccumulator;
struct hkContainerHeapAllocator;
struct hkpAgentNnEntry;
struct hkpAgentNnSector;
struct hkpAgentSectorHeader;
struct hkpBuildJacobianTask;
struct hkpBuildJacobianTaskHeader;
struct hkpImpulseLimitBreachedHeader;
struct hkpMtThreadStructure;
struct hkpSolveConstraintBatchTask;
template <class T, class U> class hkArray;

class hkpDynamicsJob : public hkJob {
public:
    enum JobSubType {
        DYNAMICS_JOB_INTEGRATE,
        DYNAMICS_JOB_BUILD_ACCUMULATORS,
        DYNAMICS_JOB_CREATE_JACOBIAN_TASKS,
        DYNAMICS_JOB_FIRE_JACOBIAN_SETUP_CALLBACK,
        DYNAMICS_JOB_BUILD_JACOBIANS,
        DYNAMICS_JOB_SPLIT_ISLAND,
        DYNAMICS_JOB_SOLVE_CONSTRAINTS,
        DYNAMICS_JOB_SOLVE_APPLY_GRAVITY,
        DYNAMICS_JOB_SOLVE_CONSTRAINT_BATCH,
        DYNAMICS_JOB_SOLVE_INTEGRATE_VELOCITIES,
        DYNAMICS_JOB_SOLVE_EXPORT_RESULTS,
        DYNAMICS_JOB_INTEGRATE_MOTION,
        DYNAMICS_JOB_BROADPHASE,
        DYNAMICS_JOB_AGENT_SECTOR,
        DYNAMICS_JOB_POST_COLLIDE,
        DYNAMICS_JOB_AGENT_NN_ENTRY,
        DYNAMICS_JOB_DUMMY,
        DYNAMICS_JOB_END,
    };
    enum NoJob {
        NO_SRC_JOB,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpDynamicsJob);
    hkpDynamicsJob(JobSubType, unsigned short, NoJob, hkJobSpuType);
    hkpDynamicsJob(JobSubType, unsigned short, const hkpDynamicsJob &, hkJobSpuType);
    hkJobQueue::JobPopFuncResult popDynamicsJobTask(hkpDynamicsJob &);
    __declspec(align(16)) unsigned short m_islandIndex;
    hkpSimulationIsland *m_island;
    hkpBuildJacobianTaskHeader *m_taskHeader;
    hkpMtThreadStructure *m_mtThreadStructure;
};

class hkpIntegrateJob : public hkpDynamicsJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpIntegrateJob);
    hkpIntegrateJob(int);
    hkJobQueue::JobPopFuncResult popJobTask(hkpIntegrateJob &);
    int m_numIslands;
};

class hkpBuildAccumulatorsJob : public hkpDynamicsJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBuildAccumulatorsJob);
    hkJobQueue::JobPopFuncResult popJobTask(hkpBuildAccumulatorsJob &);
protected:
    hkpBuildAccumulatorsJob(const hkpDynamicsJob &, hkpDynamicsJob::JobSubType);
public:
    hkpEntity *const *m_islandEntitiesArray;
    unsigned short m_firstEntityIdx;
    unsigned short m_numEntities;
};

class hkpCreateJacobianTasksJob : public hkpBuildAccumulatorsJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCreateJacobianTasksJob);
    hkpCreateJacobianTasksJob(const hkpIntegrateJob &, hkpBuildJacobianTaskHeader *);
};

class hkpFireJacobianSetupCallback : public hkpDynamicsJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpFireJacobianSetupCallback);
    hkpFireJacobianSetupCallback(const hkpBuildAccumulatorsJob &);
};

class hkpBuildJacobiansJob : public hkpDynamicsJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBuildJacobiansJob);
    hkpBuildJacobiansJob(const hkpDynamicsJob &, hkpBuildJacobianTask *, const hkpBuildJacobianTaskHeader &);
    hkJobQueue::JobPopFuncResult popJobTask(hkpBuildJacobiansJob &);
    union {
        hkpBuildJacobianTask *m_buildJacobianTask;
        hkpBuildJacobianTask *m_buildJacobianTaskInMainMemory;
    };
    const hkpConstraintQueryIn *m_constraintQueryIn;
    hkBool m_finishSchemasWithGoto;
};

class hkpSplitSimulationIslandJob : public hkpDynamicsJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSplitSimulationIslandJob);
    hkpSplitSimulationIslandJob(const hkpDynamicsJob &, unsigned short, hkpDynamicsJob::JobSubType);
    hkJobQueue::JobPopFuncResult popJobTask(hkpSplitSimulationIslandJob &);
};

class hkpSolveConstraintsJob : public hkpDynamicsJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSolveConstraintsJob);
    hkpSolveConstraintsJob(const hkpDynamicsJob &, const hkpBuildJacobianTaskHeader &);
    void *m_buffer;
    unsigned int m_bufferSize;
    unsigned int m_accumulatorsOffset;
    unsigned int m_schemasOffset;
    unsigned int m_solverTempOffset;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

class hkpSolveApplyGravityJob : public hkpDynamicsJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSolveApplyGravityJob);
    hkpSolveApplyGravityJob(const hkpDynamicsJob &, const hkpBuildJacobianTaskHeader &);
    hkJobQueue::JobPopFuncResult popJobTask(hkpSolveApplyGravityJob &);
    hkpVelocityAccumulator *m_accumulators;
    hkpVelocityAccumulator *m_accumulatorsEnd;
};

class hkpSolveConstraintBatchJob : public hkpDynamicsJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSolveConstraintBatchJob);
    hkpSolveConstraintBatchJob(const hkpSolveIntegrateVelocitiesJob &, const hkpBuildJacobianTaskHeader &);
    hkpSolveConstraintBatchJob(const hkpSolveConstraintBatchJob &);
    hkpSolveConstraintBatchJob(const hkpSolveApplyGravityJob &, const hkpBuildJacobianTaskHeader &);
    hkJobQueue::JobPopFuncResult popJobTask(hkpSolveConstraintBatchJob &);
    unsigned int m_currentSolverStep;
    unsigned int m_numSolverMicroSteps;
    unsigned int m_currentSolverMicroStep;
    union {
        hkpSolveConstraintBatchTask *m_solveConstraintBatchTask;
        hkpSolveConstraintBatchTask *m_solveConstraintBatchTaskInMainMemory;
    };
};

class hkpSolveExportResultsJob : public hkpSplitSimulationIslandJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSolveExportResultsJob);
    hkpSolveExportResultsJob(const hkpDynamicsJob &, unsigned short, const hkpBuildJacobianTaskHeader &, hkpDynamicsJob::JobSubType);
    hkJobQueue::JobPopFuncResult popJobTask(hkpSolveExportResultsJob &);
    union {
        hkpSolveConstraintBatchTask *m_solveConstraintBatchTask;
        hkpSolveConstraintBatchTask *m_solveConstraintBatchTaskInMainMemory;
    };
    hkpImpulseLimitBreachedHeader *m_impulseLimitsBreachedPadding;
    int m_numImpulseLimitsBreachedPadding;
};

class hkpSolveIntegrateVelocitiesJob : public hkpDynamicsJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSolveIntegrateVelocitiesJob);
    hkpSolveIntegrateVelocitiesJob(const hkpSolveConstraintBatchJob &, const hkpBuildJacobianTaskHeader &);
    hkJobQueue::JobPopFuncResult popJobTask(hkpSolveIntegrateVelocitiesJob &);
    hkpVelocityAccumulator *m_accumulators;
    hkpVelocityAccumulator *m_accumulatorsEnd;
    unsigned int m_currentSolverStep;
    hkBool m_solvingFinished;
};

class hkpIntegrateMotionJob : public hkpSolveExportResultsJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpIntegrateMotionJob);
    hkpIntegrateMotionJob(const hkpDynamicsJob &, const hkpBuildJacobianTaskHeader &);
    hkJobQueue::JobPopFuncResult popJobTask(hkpIntegrateMotionJob &);
    void *m_buffer;
    unsigned short m_numEntities;
    unsigned short m_firstEntityIdx;
    int m_numInactiveFrames;
    hkBool m_applyForcesAndStepMotionOnly;
};

class hkpBroadPhaseJob : public hkpDynamicsJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBroadPhaseJob);
    hkpBroadPhaseJob(const hkpDynamicsJob &, hkpBuildJacobianTaskHeader *);
    hkJobQueue::JobPopFuncResult popJobTask(hkArray<hkpSimulationIsland *, hkContainerHeapAllocator> &, hkpBroadPhaseJob &);
    unsigned short m_numIslands;
};

class hkpAgentBaseJob : public hkpDynamicsJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgentBaseJob);
    hkpAgentBaseJob(hkpDynamicsJob::NoJob, unsigned short, const hkStepInfo &, void *const *, int, int, hkpDynamicsJob::JobSubType, hkpAgentNnTrackType, bool);
    hkpAgentBaseJob(const hkpDynamicsJob &, unsigned short, const hkStepInfo &, void *const *, int, int, hkpDynamicsJob::JobSubType, hkpAgentNnTrackType, bool);
    hkpAgentSectorHeader *m_header;
    unsigned short m_taskIndex;
    unsigned short m_numElements;
    unsigned short m_numElementsPerTask;
    hkEnum<hkpAgentNnTrackType, unsigned char> m_agentNnTrackType;
    void *const *m_elements;
    __declspec(align(16)) hkStepInfo m_stepInfo;
};

class hkpAgentSectorBaseJob : public hkpAgentBaseJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgentSectorBaseJob);
    hkpAgentSectorBaseJob(const hkpDynamicsJob &, unsigned short, const hkStepInfo &, void *const *, int, int, hkpDynamicsJob::JobSubType, hkpAgentNnTrackType, bool);
    hkpShapeKeyTrack *m_shapeKeyTrack;
    unsigned short m_bytesUsedInLastSector;
};

class hkpAgentSectorJob : public hkpAgentSectorBaseJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgentSectorJob);
    hkpAgentSectorJob(const hkpBroadPhaseJob &, const hkStepInfo &, hkpAgentNnSector *const *, int, int, int, hkpAgentNnTrackType, bool);
    hkJobQueue::JobPopFuncResult popJobTask(hkpAgentSectorJob &);
};

class hkpAgentNnEntryBaseJob : public hkpAgentBaseJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgentNnEntryBaseJob);
    hkpAgentNnEntryBaseJob(hkpDynamicsJob::NoJob, unsigned short, const hkStepInfo &, void *const *, int, int, hkpDynamicsJob::JobSubType, hkpAgentNnTrackType, bool);
    hkpAgentNnEntryBaseJob(const hkpDynamicsJob &, unsigned short, const hkStepInfo &, void *const *, int, int, hkpDynamicsJob::JobSubType, hkpAgentNnTrackType, bool);
    hkpShapeKeyTrack *m_shapeKeyTrack;
    hkEnum<hkpContinuousSimulation::CollisionQualityOverride, unsigned char> m_collisionQualityOverride;
};

class hkpAgentNnEntryJob : public hkpAgentNnEntryBaseJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgentNnEntryJob);
    hkpAgentNnEntryJob(const hkStepInfo &, hkpAgentNnEntry *const *, int, int, hkpContinuousSimulation::CollisionQualityOverride, bool, hkpAgentNnTrackType);
    hkJobQueue::JobPopFuncResult popJobTask(hkpAgentNnEntryJob &);
};

struct hkpAgentSectorHeader {
    struct JobInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(JobInfo);
        JobInfo(int);
        hkpConstraintInfo m_constraintInfo;
        hkpPhysicsCommandQueue m_commandQueue;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgentSectorHeader);
    static hkpAgentSectorHeader *allocate(int, int);
    void deallocate();
    static int getAllocatedSize(int);
    JobInfo *getJobInfo(int);
    JobInfo **getJobInfos();
    int m_numTotalTasks;
    int m_openJobs;
    int m_sizeOfJobInfo;
    hkpShapeKeyTrack *m_shapeKeyTracks;
    int m_numShapeKeyTracks;
};

class hkpPostCollideJob : public hkpDynamicsJob {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpPostCollideJob);
    hkpPostCollideJob(const hkpAgentBaseJob &);
    hkpAgentSectorHeader *m_header;
};
