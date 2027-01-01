#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/task/hktask.h"
#include "havok/common/base/thread/task/hktaskgraph.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkStringBuf;
class hknpCsAbstractJacGrid;
class hknpCsJacGridSchedulerInfo;
class hknpSimulationThreadContext;
class hknpSolverStepInfo;
class hknpSpaceSplitter;
struct hkContainerHeapAllocator;
struct hknpIdxRange;
struct hknpSolverSchedulerTask;
struct hknpSolverSchedulerTaskData;
template <class T, class U> class hkArray;
template <class T, T U, class V> struct hkHandle;
template <class TYPE> class hknpGrid;

struct hknpSolverSchedulerTaskData {
    enum ProcessType {
        PROCESS_STEP_JACOBIAN_CONSTRAINT,
        PROCESS_STEP_SUBINTEGRATE,
        PROCESS_GC_INACTIVE_CACHES,
        PROCESS_ADD_ACTIVE_BODY_PAIRS,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSolverSchedulerTaskData);
    hknpSolverSchedulerTaskData(ProcessType processType, unsigned char grid, unsigned char gridEntryIndex, unsigned char cellA, unsigned char cellB)
        : m_processType(processType), m_grid(grid), m_gridEntryIndex(gridEntryIndex), m_cellA(cellA), m_cellB(cellB), m_launchAB(false) {}
    hknpSolverSchedulerTaskData() {}
    hkEnum<ProcessType, unsigned char> m_processType;
    unsigned char m_grid;
    unsigned char m_gridEntryIndex;
    unsigned char m_cellA;
    unsigned char m_cellB;
    unsigned char m_launchAB;
    unsigned short m_pad;
};

struct __declspec(align(16)) hknpSolverSchedulerTask : public hkTask {
    hknpSolverSchedulerTask(hknpSolverStepInfo *solverStepInfo, hknpSolverSchedulerTaskData::ProcessType processType, unsigned char grid, unsigned char gridEntryIndex, unsigned char cellA, unsigned char cellB)
        : m_solverStepInfo(solverStepInfo), m_subStep(0), m_microStep(0) {
        ::new (reinterpret_cast<hkPlacementNewArg *>(&m_data)) hknpSolverSchedulerTaskData(processType, grid, gridEntryIndex, cellA, cellB);
    }
    hknpSolverSchedulerTask() {}
    virtual void process();
    virtual void getName(hkStringBuf &nameOut, hkStringBuf *nodeAttributesOut) const;
    hknpSolverStepInfo *m_solverStepInfo;
    hknpSolverSchedulerTaskData m_data;
    unsigned char m_subStep;
    unsigned char m_microStep;
};

class hknpSolverScheduler {
public:
    enum ScheduleType {
        SCHEDULE_STATIC,
        SCHEDULE_DYNAMIC,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSolverScheduler);
    static void addSolverTasks(hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator> &lastTaskInCell, hkTaskGraph *taskGraph, hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator> &tasks, int numSteps, int numMicroSteps, hknpSpaceSplitter *splitter, const hknpCsJacGridSchedulerInfo *jacGridInfos, hknpCsAbstractJacGrid *jacGrids, unsigned char numJacGrids, hknpGrid<hknpIdxRange> *motionGrid, ScheduleType scheduleType, hknpSolverStepInfo *solverStepInfo);
    static void addNonSolverTasks(hkTaskGraph *taskGraph, hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator> &tasks, int numTaskTypes, const hknpSolverSchedulerTaskData::ProcessType *taskTypes, hknpSolverStepInfo *solverStepInfo);
    static bool executeTask(const hknpSimulationThreadContext &tl, hknpSolverStepInfo *solverInfo, int iStep, int microStep, int threadIdx, const hknpSolverSchedulerTaskData &taskData);
};
