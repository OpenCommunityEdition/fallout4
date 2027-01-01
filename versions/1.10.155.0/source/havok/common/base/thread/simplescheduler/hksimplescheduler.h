#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"

class hkSimpleSchedulerTaskBuilder;
struct hkContainerHeapAllocator;

class hkSimpleSchedulerTaskBuilder {
public:
    struct TaskIdDiscriminant {
    };
    struct Object {
        Object();
        hkHandle<unsigned short, 65535, TaskIdDiscriminant> m_lastOutput;
    };
    struct TaskHeader {
        const unsigned char *getTaskData() const;
        unsigned char *getTaskData();
        void addDependentTask(hkHandle<unsigned short, 65535, TaskIdDiscriminant>);
        unsigned char m_numDependencies;
        unsigned char m_capacity;
        hkHandle<unsigned short, 65535, TaskIdDiscriminant> m_dependentTasks[1];
    };
    struct TaskInfo {
        unsigned short m_referenceCount;
        unsigned short m_taskOffset;
    };
    typedef hkHandle<unsigned short, 65535, TaskIdDiscriminant> TaskId;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSimpleSchedulerTaskBuilder);
    hkSimpleSchedulerTaskBuilder(int);
    ~hkSimpleSchedulerTaskBuilder();
    hkHandle<unsigned short, 65535, TaskIdDiscriminant> addTask(const void *, int, int);
    void *getTaskData(hkHandle<unsigned short, 65535, TaskIdDiscriminant>);
    void addDependency(hkHandle<unsigned short, 65535, TaskIdDiscriminant>, hkHandle<unsigned short, 65535, TaskIdDiscriminant>);
    void addInput(hkHandle<unsigned short, 65535, TaskIdDiscriminant>, const Object &);
    void addOutput(hkHandle<unsigned short, 65535, TaskIdDiscriminant>, Object &);
    void finalize();
    void resetRuntimeData();
protected:
    TaskHeader &getTaskHeader(hkHandle<unsigned short, 65535, TaskIdDiscriminant>);
    hkArray<TaskInfo, hkContainerHeapAllocator> m_initialReferenceCounts;
    hkArray<unsigned char, hkContainerHeapAllocator> m_taskData;
    hkArray<hkHandle<unsigned short, 65535, TaskIdDiscriminant>, hkContainerHeapAllocator> m_finishedTasks;
    unsigned int m_numFinishedTasks;
    hkBool m_finalized;
    unsigned int m_lockCount;
    unsigned int m_numActiveThreads;
};

class hkSimpleScheduler {
public:
    typedef hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant> TaskId;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSimpleScheduler);
    hkSimpleScheduler();
    void initScheduler(const hkSimpleSchedulerTaskBuilder *);
    void exitScheduler(const hkSimpleSchedulerTaskBuilder *);
    hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant> getFirstTask(void **);
    hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant> finishTaskAndGetNextTask(hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant>, void **);
    void resetScheduler();
    void resetTasksRuntimeData(hkSimpleSchedulerTaskBuilder *);
protected:
    hkSimpleSchedulerTaskBuilder::TaskHeader &getTaskHeader(hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant>);
    hkArray<hkSimpleSchedulerTaskBuilder::TaskInfo, hkContainerHeapAllocator> m_referenceCounts;
    hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant> m_activeTasks[128];
    int m_numActiveTasks;
    unsigned short *m_finishedTasks;
    int m_finishTasksByteSize;
    int m_numActiveThreadsDetected;
    unsigned int *m_numFinishedTasks;
    int m_numTotalTasks;
    int m_numProcessedFinishedTask;
    int m_numTasksRemovedFromTheActiveList;
    const unsigned char *m_taskData;
    int m_taskDataSize;
    const hkSimpleSchedulerTaskBuilder *m_schedulerPpu;
};
