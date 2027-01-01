#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/task/hktaskgraph.h"
#include "havok/common/base/types/hkhandle.h"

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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TaskInfo);
        void set(const hkTaskGraph::TaskInfo &);
        hkTask *m_task;
        int m_firstChildIndex;
        unsigned short m_numUnfinishedParents;
        unsigned short m_numChildren;
        unsigned char m_reaminingMultiplicity;
    };
    struct TaskDepth {
        static bool lessDepthFirst(const TaskDepth &, const TaskDepth &);
        static bool lessBreadthFirst(const TaskDepth &, const TaskDepth &);
        hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> m_taskId;
        int m_depth;
    };
    typedef hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> TaskId;
    typedef unsigned char Multiplicity;
    typedef unsigned int TaskIdAndMultiplicity;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkTaskScheduler);
    void init(const hkTaskGraph *, ExecutionPolicy);
    unsigned int getNextTask();
    void activateTask(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkTask *);
    hkTask *getTask(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>) const;
    unsigned int finishTask(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>);
    int getNumAvailableTasks() const;
    unsigned int getNumUnfinishedTasks() const;
protected:
    void calculateTaskDepths(hkArrayBase<TaskDepth> &);
    int calculateTaskDepthsRec(TaskDepth &, hkArrayBase<TaskDepth> &);
    void setDepthFirstExecOrderRec(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, int &, const hkArrayBase<int> &, hkArrayBase<TaskDepth> &, hkArrayBase<int> &);
    void reorderTasksForExecutionPolicy(ExecutionPolicy);
    void reshuffleTasks(hkArrayBase<int> &);
    hkArray<TaskInfo, hkContainerHeapAllocator> m_taskInfos;
    hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator> m_children;
    hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator> m_availableTasks;
    int m_nextTask;
    int m_numAvailableTasks;
    unsigned int m_numUnfinishedTasks;
};
