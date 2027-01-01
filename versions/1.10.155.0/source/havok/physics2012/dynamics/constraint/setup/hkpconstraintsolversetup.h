#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkBool;
class hkStepInfo;
class hkTransformf;
class hkpConstraintInstance;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
class hkpEntity;
class hkpJacobianSchema;
class hkpSimulationIsland;
class hkpVelocityAccumulator;
struct hkConstraintInternal;
struct hkContainerHeapAllocator;
struct hkpBuildJacobianTaskHeader;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;
struct hkpImpulseLimitBreachedHeader;
struct hkpSolveConstraintBatchTask;
struct hkpSolverElemTemp;
struct hkpSolverInfo;
template <class T, class U> class hkArray;

struct hkpConstraintSchemaInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintSchemaInfo);
    hkpConstraintInstance *m_constraint;
    hkpJacobianSchema *m_schema;
    float m_allowedPenetrationDepth;
};

struct __declspec(align(128)) hkpBuildJacobianTask {
    struct AtomInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AtomInfo);
        hkpConstraintAtom *m_atoms;
        hkpConstraintInstance *m_instance;
        hkpConstraintRuntime *m_runtime;
        const hkTransformf *m_transformA;
        const hkTransformf *m_transformB;
        unsigned short m_atomsSize;
        unsigned short m_runtimeSize;
        unsigned short m_accumulatorIndexA;
        unsigned short m_accumulatorIndexB;
    };
    hkpBuildJacobianTask();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBuildJacobianTask);
    hkpBuildJacobianTask *m_next;
    hkpBuildJacobianTaskHeader *m_taskHeader;
    const hkpVelocityAccumulator *m_accumulators;
    hkpJacobianSchema *m_schemas;
    hkpJacobianSchema *m_schemasOfNextTask;
    int m_numAtomInfos;
    AtomInfo m_atomInfos[80];
};

struct hkpBuildJacobianTaskCollection {
    struct CallbackPair {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CallbackPair);
        const hkConstraintInternal *m_callbackConstraints;
        hkpBuildJacobianTask::AtomInfo *m_atomInfo;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBuildJacobianTaskCollection);
    hkpBuildJacobianTaskCollection() :
        m_buildJacobianTasks(0),
        m_numBuildJacobianTasks(0),
        m_callbackConstraints(0),
        m_numCallbackConstraints(0) {
    }
    hkpBuildJacobianTask *m_buildJacobianTasks;
    int m_numBuildJacobianTasks;
    CallbackPair *m_callbackConstraints;
    int m_numCallbackConstraints;
};

struct hkpSolveJacobiansTaskCollection {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSolveJacobiansTaskCollection);
    hkpSolveJacobiansTaskCollection() : m_firstSolveJacobiansTask(0), m_firstBatchSize(0) {}
    hkpSolveConstraintBatchTask *m_firstSolveJacobiansTask;
    unsigned short m_firstBatchSize;
};

struct hkpBuildJacobianTaskHeader {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBuildJacobianTaskHeader);
    hkpBuildJacobianTaskHeader() : m_referenceCount(1), m_numIslandsAfterSplit(1), m_buffer(0), m_bufferSize(0), m_bufferCapacity(0) {}
    ~hkpBuildJacobianTaskHeader() {}
    int m_openJobs;
    int m_numUnfinishedJobsForBroadphase;
    int m_islandShouldBeDeactivated;
    long m_referenceCount;
    int m_numIslandsAfterSplit;
    void *m_buffer;
    int m_bufferSize;
    int m_bufferCapacity;
    signed char m_exportFinished;
    signed char m_splitCheckRequested;
    hkpImpulseLimitBreachedHeader *m_impulseLimitsBreached;
    __declspec(align(16)) hkpVelocityAccumulator *m_accumulatorsBase;
    hkpVelocityAccumulator *m_accumulatorsEnd;
    unsigned short m_numApplyGravityJobs;
    unsigned short m_numIntegrateVelocitiesJobs;
    hkpJacobianSchema *m_schemasBase;
    hkpSolverElemTemp *m_solverTempBase;
    int m_numSolverResults;
    int m_numSolverElemTemps;
    const hkpConstraintQueryIn *m_constraintQueryIn;
    hkpEntity *const *m_allEntities;
    unsigned short m_numAllEntities;
    unsigned short m_entitiesCapacity;
    hkBool m_solveInSingleThread;
    hkBool m_solveInSingleThreadOnPpuOnly;
    hkArray<hkpSimulationIsland *, hkContainerHeapAllocator> m_newSplitIslands;
    hkpBuildJacobianTaskCollection m_tasks;
    hkpSolveJacobiansTaskCollection m_solveTasks;
};

struct hkpSolveConstraintBatchTask {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSolveConstraintBatchTask);
    hkpSolveConstraintBatchTask();
    hkpSolveConstraintBatchTask *m_next;
    hkpBuildJacobianTaskHeader *m_taskHeader;
    hkpVelocityAccumulator *m_accumulators;
    const hkpJacobianSchema *m_schemas;
    hkpSolverElemTemp *m_solverElemTemp;
    int m_sizeOfSchemaBuffer;
    int m_sizeOfSolverElemTempBuffer;
    hkBool m_isLastTaskInBatch;
    unsigned short m_sizeOfNextBatch;
    hkpSolveConstraintBatchTask *m_firstTaskInNextBatch;
};

struct hkpConstraintSolverResources {
    template <class T>
    struct BufferState {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BufferState);
        T *m_begin;
        T *m_end;
        T *m_current;
        T *m_lastProcessed;
    };
    struct VelocityAccumTransformBackup {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(VelocityAccumTransformBackup);
        hkRotationf m_coreTworldRotation;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintSolverResources);
    static const int NUM_PRIORITY_CLASSES;
    hkStepInfo *m_stepInfo;
    hkpSolverInfo *m_solverInfo;
    hkpConstraintQueryIn *m_constraintQueryInput;
    hkpVelocityAccumulator *m_accumulators;
    hkpVelocityAccumulator *m_accumulatorsEnd;
    hkpVelocityAccumulator *m_accumulatorsCurrent;
    VelocityAccumTransformBackup *m_accumulatorsBackup;
    VelocityAccumTransformBackup *m_accumulatorsBackupEnd;
    BufferState<hkpJacobianSchema> m_schemas[3];
    unsigned char m_priorityClassMap[6];
    hkpSolverElemTemp *m_elemTemp;
    hkpSolverElemTemp *m_elemTempEnd;
    hkpSolverElemTemp *m_elemTempCurrent;
    hkpSolverElemTemp *m_elemTempLastProcessed;
};

class hkpConstraintSolverSetup {
public:
    enum SolverMode {
        SOLVER_MODE_PROCESS_ALL,
        SOLVER_MODE_INCREMENTAL_CONTINUE,
    };
    static int solve(const hkStepInfo &, const hkpSolverInfo &, hkpConstraintQueryIn &, hkpSimulationIsland &, void *, int, hkpEntity *const *, int);
    static int calcBufferSize(hkpSimulationIsland &);
    static int calcBufferOffsetsForSolve(const hkpSimulationIsland &, char *, int, hkpBuildJacobianTaskHeader &);
private:
    static void _buildAccumulators(const hkStepInfo &, hkpEntity *const *, int, hkpVelocityAccumulator *);
    static void _buildJacobianElement(const hkConstraintInternal *, hkpConstraintQueryIn &, hkpVelocityAccumulator *, hkpConstraintQueryOut &);
    static void _buildJacobianElements(hkpConstraintQueryIn &, hkpEntity *const *, int, hkpVelocityAccumulator *, hkpJacobianSchema *, hkpJacobianSchema *, hkpJacobianSchema *);
public:
    static void initializeSolverState(hkStepInfo &, hkpSolverInfo &, hkpConstraintQueryIn &, char *, int, const unsigned char *, const float *, hkpConstraintSolverResources &);
    static void shutdownSolver(hkpConstraintSolverResources &);
    static void internalAddAccumulators(hkpConstraintSolverResources &, hkpEntity *const *, int);
    static void internalAddJacobianSchemas(hkpConstraintSolverResources &, hkpConstraintInstance **, int, hkArray<hkpConstraintSchemaInfo, hkContainerHeapAllocator> &);
    static void subSolve(hkpConstraintSolverResources &, SolverMode);
    static void oneStepIntegrate(const hkpSolverInfo &, const hkStepInfo &, const hkpVelocityAccumulator *, hkpEntity *const *, int);
    static hkBool internalIsMemoryOkForNewAccumulators(hkpConstraintSolverResources &, hkpEntity **, int);
    static hkBool internalIsMemoryOkForNewJacobianSchemas(hkpConstraintSolverResources &, hkpConstraintInstance **, int);
};
