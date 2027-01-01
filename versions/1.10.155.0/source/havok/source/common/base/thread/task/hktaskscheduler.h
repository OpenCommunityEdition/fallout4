#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/types/hkhandle.h"

class hkTask;
struct hkContainerHeapAllocator;
template <class T> class hkArrayBase;

class hkTaskScheduler {
public:
    enum ExecutionPolicy {
        EXECUTION_POLICY_DEFAULT,
        EXECUTION_POLICY_BREADTH_FIRST,
        EXECUTION_POLICY_DEPTH_FIRST,
    };
    struct TaskInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void set(const hkTaskGraph::TaskInfo &);
        hkTask * m_task;  // 0x0
        int m_firstChildIndex;  // 0x8
        unsigned short m_numUnfinishedParents;  // 0xc
        unsigned short m_numChildren;  // 0xe
        unsigned char m_reaminingMultiplicity;  // 0x10
    };
    struct TaskDepth {
        static bool lessDepthFirst(const hkTaskScheduler::TaskDepth &, const hkTaskScheduler::TaskDepth &);
        static bool lessBreadthFirst(const hkTaskScheduler::TaskDepth &, const hkTaskScheduler::TaskDepth &);
        hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> m_taskId;  // 0x0
        int m_depth;  // 0x4
    };
    typedef hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> TaskId;
    typedef unsigned char Multiplicity;
    typedef unsigned int TaskIdAndMultiplicity;
    typedef hkCompileError::StaticAssertTest<1> hkStaticAssertTypedef77;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void init(const hkTaskGraph *, hkTaskScheduler::ExecutionPolicy);
    unsigned int getNextTask();
    void activateTask(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkTask *);
    hkTask * getTask(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>) const;
    unsigned int finishTask(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>);
    int getNumAvailableTasks() const;
    unsigned int getNumUnfinishedTasks() const;
protected:
    void calculateTaskDepths(hkArrayBase<hkTaskScheduler::TaskDepth> &);
    int calculateTaskDepthsRec(hkTaskScheduler::TaskDepth &, hkArrayBase<hkTaskScheduler::TaskDepth> &);
    void setDepthFirstExecOrderRec(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, int &, const hkArrayBase<int> &, hkArrayBase<hkTaskScheduler::TaskDepth> &, hkArrayBase<int> &);
    void reorderTasksForExecutionPolicy(hkTaskScheduler::ExecutionPolicy);
    void reshuffleTasks(hkArrayBase<int> &);
    hkArray<hkTaskScheduler::TaskInfo, hkContainerHeapAllocator> m_taskInfos;  // 0x0
    hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator> m_children;  // 0x10
    hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator> m_availableTasks;  // 0x20
    int m_nextTask;  // 0x30
    int m_numAvailableTasks;  // 0x34
    unsigned int m_numUnfinishedTasks;  // 0x38
};
