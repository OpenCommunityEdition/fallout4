#pragma once
#include "havok/common/base/container/array/hkarray.h"

class hkThreadPool;
class hkVisualDebugger;
struct hkContainerHeapAllocator;

class hkProcessContext {
public:
    virtual ~hkProcessContext();
    virtual const char * getType() = 0;
    virtual void setOwner(hkVisualDebugger * vdb);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkProcessContext();
    void syncTimers(hkThreadPool *);
    void addThreadPoolTimers(hkThreadPool *);
    hkVisualDebugger * m_owner;  // 0x8
    hkInplaceArray<const char *, 6, hkContainerHeapAllocator> m_monitorStreamBegins;  // 0x10
    hkInplaceArray<const char *, 6, hkContainerHeapAllocator> m_monitorStreamEnds;  // 0x50
};
