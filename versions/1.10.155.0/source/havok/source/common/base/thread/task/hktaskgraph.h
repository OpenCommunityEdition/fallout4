#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkTask;
struct hkContainerHeapAllocator;

struct hkTaskGraph {
    struct TaskIdDiscriminant {
    };
    struct TaskInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkRefPtr<hkTask> m_task;  // 0x0
        int m_multiplicity;  // 0x8
    };
    struct Dependency {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> m_parentId;  // 0x0
        hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> m_childId;  // 0x2
    };
    typedef hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> TaskId;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> addTask(hkTask *, int);
    hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> addTaskAndDontIncrementReference(hkTask * task, int multiplicity);
    void addDependency(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>);
    void clear();
    const hkArray<hkTaskGraph::TaskInfo, hkContainerHeapAllocator> & getTasks() const;
    const hkArray<hkTaskGraph::Dependency, hkContainerHeapAllocator> & getDependencies() const;
    void reserve(int, int);
protected:
    hkArray<hkTaskGraph::TaskInfo, hkContainerHeapAllocator> m_tasks;  // 0x0
    hkArray<hkTaskGraph::Dependency, hkContainerHeapAllocator> m_dependencies;  // 0x10
};
