#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkThreadPool;
class hkVisualDebugger;
struct hkContainerHeapAllocator;

class hkProcessContext {
public:
    virtual ~hkProcessContext();
    virtual const char *getType() = 0;
    virtual void setOwner(hkVisualDebugger *vdb) { m_owner = vdb; }
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkProcessContext);
    hkProcessContext();
    void syncTimers(hkThreadPool *);
    void addThreadPoolTimers(hkThreadPool *);
    hkVisualDebugger *m_owner;
    hkInplaceArray<const char *, 6, hkContainerHeapAllocator> m_monitorStreamBegins;
    hkInplaceArray<const char *, 6, hkContainerHeapAllocator> m_monitorStreamEnds;
};
