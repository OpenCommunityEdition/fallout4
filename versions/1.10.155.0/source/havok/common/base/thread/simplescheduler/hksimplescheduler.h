#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"

class hkSimpleSchedulerTaskBuilder;
struct hkContainerHeapAllocator;

class hkSimpleSchedulerTaskBuilder {
public:
    struct TaskIdDiscriminant {
    };
    struct Object {
        Object();
        hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant> m_lastOutput;  // 0x0
    };
    struct TaskHeader {
        const unsigned char * getTaskData() const;
        unsigned char * getTaskData();
        void addDependentTask(hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant>);
        unsigned char m_numDependencies;  // 0x0
        unsigned char m_capacity;  // 0x1
        hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant> m_dependentTasks[1];  // 0x2
    };
    struct TaskInfo {
        unsigned short m_referenceCount;  // 0x0
        unsigned short m_taskOffset;  // 0x2
    };
    typedef hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant> TaskId;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSimpleSchedulerTaskBuilder(int);
    ~hkSimpleSchedulerTaskBuilder();
    hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant> addTask(const void *, int, int);
    void * getTaskData(hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant>);
    void addDependency(hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant>, hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant>);
    void addInput(hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant>, const hkSimpleSchedulerTaskBuilder::Object &);
    void addOutput(hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant>, hkSimpleSchedulerTaskBuilder::Object &);
    void finalize();
    void resetRuntimeData();
protected:
    hkSimpleSchedulerTaskBuilder::TaskHeader & getTaskHeader(hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant>);
    hkArray<hkSimpleSchedulerTaskBuilder::TaskInfo, hkContainerHeapAllocator> m_initialReferenceCounts;  // 0x0
    hkArray<unsigned char, hkContainerHeapAllocator> m_taskData;  // 0x10
    hkArray<hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant>, hkContainerHeapAllocator> m_finishedTasks;  // 0x20
    unsigned int m_numFinishedTasks;  // 0x30
    hkBool m_finalized;  // 0x34
    unsigned int m_lockCount;  // 0x38
    unsigned int m_numActiveThreads;  // 0x3c
};

class hkSimpleScheduler {
public:
    typedef hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant> TaskId;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSimpleScheduler();
    void initScheduler(const hkSimpleSchedulerTaskBuilder *);
    void exitScheduler(const hkSimpleSchedulerTaskBuilder *);
    hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant> getFirstTask(void **);
    hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant> finishTaskAndGetNextTask(hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant>, void **);
    void resetScheduler();
    void resetTasksRuntimeData(hkSimpleSchedulerTaskBuilder *);
protected:
    hkSimpleSchedulerTaskBuilder::TaskHeader & getTaskHeader(hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant>);
    hkArray<hkSimpleSchedulerTaskBuilder::TaskInfo, hkContainerHeapAllocator> m_referenceCounts;  // 0x0
    hkHandle<unsigned short, 65535, hkSimpleSchedulerTaskBuilder::TaskIdDiscriminant> m_activeTasks[128];  // 0x10
    int m_numActiveTasks;  // 0x110
    unsigned short * m_finishedTasks;  // 0x118
    int m_finishTasksByteSize;  // 0x120
    int m_numActiveThreadsDetected;  // 0x124
    unsigned int * m_numFinishedTasks;  // 0x128
    int m_numTotalTasks;  // 0x130
    int m_numProcessedFinishedTask;  // 0x134
    int m_numTasksRemovedFromTheActiveList;  // 0x138
    const unsigned char * m_taskData;  // 0x140
    int m_taskDataSize;  // 0x148
    const hkSimpleSchedulerTaskBuilder * m_schedulerPpu;  // 0x150
};
