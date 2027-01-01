#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkprocess.h"

class hkProcessContext;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkMemorySnapshotProcess : public hkReferencedObject, public hkProcess {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static hkProcess * create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerProcess();
    static const char * getName();
    virtual int getProcessTag();
    virtual void step(float);
protected:
    hkMemorySnapshotProcess(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int m_tag;
};
