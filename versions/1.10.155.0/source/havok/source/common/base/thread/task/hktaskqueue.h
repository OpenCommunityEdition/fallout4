#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/container/minheap/hkminheap.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/source/common/base/thread/semaphore/hksemaphore.h"
#include "havok/source/common/base/thread/task/hktask.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/thread/task/hktaskscheduler.h"
#include "havok/source/common/base/types/hkbasedefs.h"
#include "havok/source/common/base/types/hkhandle.h"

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
        unsigned int operator<(const hkTaskQueue::PrioritizedTask &) const;
        unsigned int m_priorityAndTaskId;  // 0x0
        hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant> m_graphId;  // 0x4
        unsigned char m_reaminingMultiplicity;  // 0x5
    };
    enum TaskType {
        CPU_TASK,
        CPU_TASK_IN_GRAPH,
        SPU_TASK,
    };
    struct GraphInfo {
        struct FreeListArrayOperations {
            static void setEmpty(hkTaskQueue::GraphInfo &, unsigned int);
            static unsigned int getNext(const hkTaskQueue::GraphInfo &);
            static unsigned int isEmpty(const hkTaskQueue::GraphInfo &);
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        GraphInfo();
        void checkThreadOwnership() const;
        hkTaskScheduler m_scheduler;  // 0x0
        int m_numRemainingTasks;  // 0x40
        unsigned char m_priority;  // 0x44
        hkTaskQueue::WaitingMode m_ownerWaitingMode;  // 0x48
        hkBool m_isEmpty;  // 0x4c
        hkDebugOnlyMember<int> m_ownerThreadId;  // 0x50
    };
    class EmptyTask : public hkTask {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        virtual void process();
    };
    typedef hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant> GraphId;
    typedef hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> TaskId;
    typedef unsigned char Multiplicity;
    typedef unsigned char Priority;
    typedef hkFreeListArray<hkTaskQueue::GraphInfo, hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>, 8, hkTaskQueue::GraphInfo::FreeListArrayOperations> FreeListArray;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkTaskQueue(int);
    hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant> addGraph(const hkTaskGraph *, unsigned char, hkTaskScheduler::ExecutionPolicy);
    void removeGraph(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>);
    void processTasks(hkTaskQueue::WaitingMode);
    void processGraph(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>, hkTaskQueue::WaitingMode);
    void close();
    bool open();
    bool isOpen();
    unsigned int isGraphFinished(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>) const;
    hkTask * getTask(const hkTaskQueue::PrioritizedTask &) const;
    void activateTask(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>, hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkTask *);
    hkTaskQueue::GetNextTaskResult finishTaskAndGetNext(hkTaskQueue::PrioritizedTask *, hkTaskQueue::WaitingMode, const hkTaskQueue::PrioritizedTask *);
    hkTaskQueue::GetNextTaskResult finishTaskAndGetNextInGraph(hkTaskQueue::PrioritizedTask *, hkTaskQueue::WaitingMode, hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>, const hkTaskQueue::PrioritizedTask *);
    hkTaskQueue::GetNextTaskResult finishTaskAndGetNextForSpu(hkTaskQueue::PrioritizedTask *, hkTaskQueue::WaitingMode, const hkTaskQueue::PrioritizedTask *);
    void finishTask(const hkTaskQueue::PrioritizedTask &);
protected:
    const hkTaskQueue::GraphInfo & getGraphInfo(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>) const;
    hkTaskQueue::GraphInfo & accessGraphInfo(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>);
    hkFreeListArray<hkTaskQueue::GraphInfo, hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>, 8, hkTaskQueue::GraphInfo::FreeListArrayOperations> m_graphInfos;  // 0x10
    hkSemaphore m_graphSignals[8];  // 0x28
    hkMinHeap<hkTaskQueue::PrioritizedTask, hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask> > m_queue;  // 0x68
    hkMinHeap<hkTaskQueue::PrioritizedTask, hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask> > m_queueSpu;  // 0x78
    hkCriticalSection m_queueLock;  // 0x88
    hkTaskQueue::EmptyTask m_emptyTask;  // 0xb0
    int m_numThreadsWaiting;  // 0xc0
    int m_numRemainingTasks;  // 0xc4
    hkSemaphore m_taskAvailableSignal;  // 0xc8
    hkSemaphore m_taskAvailableSignalSpu;  // 0xd0
    hkBool m_isWaitingSpu;  // 0xd8
    hkBool m_isQueueOpen;  // 0xd9
    hkBool m_signalWhenNoTasksRemaining;  // 0xda
};
