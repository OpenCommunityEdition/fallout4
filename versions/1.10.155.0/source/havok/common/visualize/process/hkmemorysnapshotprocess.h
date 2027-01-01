#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkprocess.h"

class hkProcessContext;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;

class hkMemorySnapshotProcess : public hkReferencedObject, public hkProcess {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkMemorySnapshotProcess);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerProcess();
    static const char *getName() { return "* Grab Memory Snapshot"; }
    virtual int getProcessTag() { return m_tag; }
    virtual void step(float);
protected:
    hkMemorySnapshotProcess(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int m_tag;
};
