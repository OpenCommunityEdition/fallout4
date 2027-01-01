#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/task/hktask.h"
#include "havok/source/common/base/thread/task/hktaskqueue.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpSolverTask(hknpSimulationContext &, hknpSolverData *);
    virtual ~hknpSolverTask();
    virtual void process();
    virtual void * getSpuElf();
    unsigned int m_numThreadsToRun;  // 0x10
    unsigned int m_orgNumThreadsToRun;  // 0x14
    unsigned int * m_syncBuffer;  // 0x18
    int m_syncBufferSize;  // 0x20
    hknpGrid<hknpIdxRange> m_cellIdxToGlobalSolverId;  // 0x30
    hknpDeactivationStepInfo * m_deactivationStepInfo;  // 0x40
    hknpSpaceSplitterData * m_spaceSplitterData;  // 0x48
    hknpCsAbstractJacGrid m_jacobianGrids[3];  // 0x50
    hknpCsJacGridSchedulerInfo m_jacobianGridInfos[3];  // 0x80
    hkSimpleSchedulerTaskBuilder * m_taskBuilder;  // 0x98
    hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant> m_graphId;  // 0xa0
    hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator> m_subTasks;  // 0xa8
    hknpSolverStepInfo * m_solverStepInfo;  // 0xb8
};
