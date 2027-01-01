#pragma once
#include "havok/source/common/base/thread/task/hktask.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/types/hkbasetypes.h"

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
template <class T, int U, class V> struct hkHandle;
template <class T> class hknpGrid;

struct hknpSolverSchedulerTaskData {
    enum ProcessType {
        PROCESS_STEP_JACOBIAN_CONSTRAINT,
        PROCESS_STEP_SUBINTEGRATE,
        PROCESS_GC_INACTIVE_CACHES,
        PROCESS_ADD_ACTIVE_BODY_PAIRS,
    };
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpSolverSchedulerTaskData(hknpSolverSchedulerTaskData::ProcessType processType, unsigned char grid, unsigned char gridEntryIndex, unsigned char cellA, unsigned char cellB);
    hknpSolverSchedulerTaskData();
    hkEnum<hknpSolverSchedulerTaskData::ProcessType, unsigned char> m_processType;  // 0x0
    unsigned char m_grid;  // 0x1
    unsigned char m_gridEntryIndex;  // 0x2
    unsigned char m_cellA;  // 0x3
    unsigned char m_cellB;  // 0x4
    unsigned char m_launchAB;  // 0x5
    unsigned short m_pad;  // 0x6
};

struct hknpSolverSchedulerTask : public hkTask {
    hknpSolverSchedulerTask(hknpSolverStepInfo * solverStepInfo, hknpSolverSchedulerTaskData::ProcessType processType, unsigned char grid, unsigned char gridEntryIndex, unsigned char cellA, unsigned char cellB);
    hknpSolverSchedulerTask();
    virtual void process();
    virtual void getName(hkStringBuf & nameOut, hkStringBuf * nodeAttributesOut) const;
    hknpSolverStepInfo * m_solverStepInfo;  // 0x10
    hknpSolverSchedulerTaskData m_data;  // 0x18
    unsigned char m_subStep;  // 0x20
    unsigned char m_microStep;  // 0x21
};

class hknpSolverScheduler {
public:
    enum ScheduleType {
        SCHEDULE_STATIC,
        SCHEDULE_DYNAMIC,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void addSolverTasks(hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator> & lastTaskInCell, hkTaskGraph * taskGraph, hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator> & tasks, int numSteps, int numMicroSteps, hknpSpaceSplitter * splitter, const hknpCsJacGridSchedulerInfo * jacGridInfos, hknpCsAbstractJacGrid * jacGrids, unsigned char numJacGrids, hknpGrid<hknpIdxRange> * motionGrid, hknpSolverScheduler::ScheduleType scheduleType, hknpSolverStepInfo * solverStepInfo);
    static void addNonSolverTasks(hkTaskGraph * taskGraph, hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator> & tasks, int numTaskTypes, const hknpSolverSchedulerTaskData::ProcessType * taskTypes, hknpSolverStepInfo * solverStepInfo);
    static bool executeTask(const hknpSimulationThreadContext & tl, hknpSolverStepInfo * solverInfo, int iStep, int microStep, int threadIdx, const hknpSolverSchedulerTaskData & taskData);
};
