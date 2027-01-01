#pragma once
#include "havok/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/common/base/container/minheap/hkminheap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/common/base/thread/semaphore/hksemaphore.h"
#include "havok/common/base/thread/task/hktask.h"
#include "havok/common/base/thread/task/hktaskgraph.h"
#include "havok/common/base/thread/task/hktaskscheduler.h"
#include "havok/common/base/types/hkbasedefs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"

template <class T> struct hkMinHeapDefaultOperations;

class hkTaskQueue : public hkReferencedObject {
public:
    enum GetNextTaskResult {
        TASK_OBTAINED,
        NO_TASK_AVAILABLE,
        GRAPH_FINISHED,
        QUEUE_CLOSED,
    };
    enum LockMode {
        DONT_LOCK,
        LOCK,
    };
    struct GraphIdDiscriminant {
    };
    enum WaitingMode {
        WAIT_UNTIL_ALL_TASKS_FINISHED,
        WAIT_UNTIL_NO_TASKS_REMAIN,
        WAIT_UNTIL_QUEUE_CLOSED,
        DONT_WAIT,
    };
    struct PrioritizedTask {
        PrioritizedTask();
        void setPriorityAndTaskId(unsigned char, hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>);
        hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> getTaskId() const;
        unsigned int operator<(const PrioritizedTask &) const;
        unsigned int m_priorityAndTaskId;
        hkHandle<unsigned char, 255, GraphIdDiscriminant> m_graphId;
        unsigned char m_reaminingMultiplicity;
    };
    enum TaskType {
        CPU_TASK,
        CPU_TASK_IN_GRAPH,
        SPU_TASK,
    };
    struct GraphInfo {
        struct FreeListArrayOperations {
            static void setEmpty(GraphInfo &, unsigned int);
            static unsigned int getNext(const GraphInfo &);
            static unsigned int isEmpty(const GraphInfo &);
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GraphInfo);
        GraphInfo();
        void checkThreadOwnership() const;
        hkTaskScheduler m_scheduler;
        int m_numRemainingTasks;
        unsigned char m_priority;
        WaitingMode m_ownerWaitingMode;
        hkBool m_isEmpty;
        hkDebugOnlyMember<int> m_ownerThreadId;
    };
    class EmptyTask : public hkTask {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(EmptyTask);
        virtual void process();
    };
    typedef hkHandle<unsigned char, 255, GraphIdDiscriminant> GraphId;
    typedef hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> TaskId;
    typedef unsigned char Multiplicity;
    typedef unsigned char Priority;
    typedef hkFreeListArray<GraphInfo, hkHandle<unsigned char, 255, GraphIdDiscriminant>, 8, GraphInfo::FreeListArrayOperations> FreeListArray;
    HK_DECLARE_CLASS_ALLOCATOR(hkTaskQueue);
    hkTaskQueue(int);
    hkHandle<unsigned char, 255, GraphIdDiscriminant> addGraph(const hkTaskGraph *, unsigned char, hkTaskScheduler::ExecutionPolicy);
    void removeGraph(hkHandle<unsigned char, 255, GraphIdDiscriminant>);
    void processTasks(WaitingMode);
    void processGraph(hkHandle<unsigned char, 255, GraphIdDiscriminant>, WaitingMode);
    void close();
    bool open();
    bool isOpen();
    unsigned int isGraphFinished(hkHandle<unsigned char, 255, GraphIdDiscriminant>) const;
    hkTask *getTask(const PrioritizedTask &) const;
    void activateTask(hkHandle<unsigned char, 255, GraphIdDiscriminant>, hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkTask *);
    GetNextTaskResult finishTaskAndGetNext(PrioritizedTask *, WaitingMode, const PrioritizedTask *);
    GetNextTaskResult finishTaskAndGetNextInGraph(PrioritizedTask *, WaitingMode, hkHandle<unsigned char, 255, GraphIdDiscriminant>, const PrioritizedTask *);
    GetNextTaskResult finishTaskAndGetNextForSpu(PrioritizedTask *, WaitingMode, const PrioritizedTask *);
    void finishTask(const PrioritizedTask &);
protected:
    const GraphInfo &getGraphInfo(hkHandle<unsigned char, 255, GraphIdDiscriminant>) const;
    GraphInfo &accessGraphInfo(hkHandle<unsigned char, 255, GraphIdDiscriminant>);
    hkFreeListArray<GraphInfo, hkHandle<unsigned char, 255, GraphIdDiscriminant>, 8, GraphInfo::FreeListArrayOperations> m_graphInfos;
    hkSemaphore m_graphSignals[8];
    hkMinHeap<PrioritizedTask, hkMinHeapDefaultOperations<PrioritizedTask> > m_queue;
    hkMinHeap<PrioritizedTask, hkMinHeapDefaultOperations<PrioritizedTask> > m_queueSpu;
    hkCriticalSection m_queueLock;
    EmptyTask m_emptyTask;
    int m_numThreadsWaiting;
    int m_numRemainingTasks;
    hkSemaphore m_taskAvailableSignal;
    hkSemaphore m_taskAvailableSignalSpu;
    hkBool m_isWaitingSpu;
    hkBool m_isQueueOpen;
    hkBool m_signalWhenNoTasksRemaining;
};
