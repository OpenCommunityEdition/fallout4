#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"

class hkTask;
struct hkContainerHeapAllocator;

struct hkTaskGraph {
    struct TaskIdDiscriminant {
    };
    struct TaskInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TaskInfo);
        hkRefPtr<hkTask> m_task;
        int m_multiplicity;
    };
    struct Dependency {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Dependency);
        hkHandle<unsigned short, 65535, TaskIdDiscriminant> m_parentId;
        hkHandle<unsigned short, 65535, TaskIdDiscriminant> m_childId;
    };
    typedef hkHandle<unsigned short, 65535, TaskIdDiscriminant> TaskId;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkTaskGraph);
    hkHandle<unsigned short, 65535, TaskIdDiscriminant> addTask(hkTask *, int);
    hkHandle<unsigned short, 65535, TaskIdDiscriminant> addTaskAndDontIncrementReference(hkTask *task, int multiplicity);
    void addDependency(hkHandle<unsigned short, 65535, TaskIdDiscriminant>, hkHandle<unsigned short, 65535, TaskIdDiscriminant>);
    void clear();
    const hkArray<TaskInfo, hkContainerHeapAllocator> &getTasks() const;
    const hkArray<Dependency, hkContainerHeapAllocator> &getDependencies() const;
    void reserve(int, int);
protected:
    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;
};
