#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/task/hktask.h"
#include "havok/common/base/thread/task/hktaskqueue.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/physics/physics/dynamics/world/grid/hknpgrid.h"

class hkSimpleSchedulerTaskBuilder;
class hknpDeactivationStepInfo;
class hknpSimulationContext;
class hknpSolverData;
class hknpSolverStepInfo;
struct hkContainerHeapAllocator;
struct hknpIdxRange;
struct hknpSolverSchedulerTask;
struct hknpSpaceSplitterData;

class hknpSolverTask : public hkTask {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpSolverTask);
    hknpSolverTask(hknpSimulationContext &, hknpSolverData *);
    virtual ~hknpSolverTask();
    virtual void process();
    virtual void *getSpuElf();
    unsigned int m_numThreadsToRun;
    unsigned int m_orgNumThreadsToRun;
    unsigned int *m_syncBuffer;
    int m_syncBufferSize;
    hknpGrid<hknpIdxRange> m_cellIdxToGlobalSolverId;
    hknpDeactivationStepInfo *m_deactivationStepInfo;
    hknpSpaceSplitterData *m_spaceSplitterData;
    hknpCsAbstractJacGrid m_jacobianGrids[3];
    hknpCsJacGridSchedulerInfo m_jacobianGridInfos[3];
    hkSimpleSchedulerTaskBuilder *m_taskBuilder;
    hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant> m_graphId;
    hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator> m_subTasks;
    hknpSolverStepInfo *m_solverStepInfo;
};
