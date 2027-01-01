#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkprocess.h"

class hkProcessContext;
struct hkContainerHeapAllocator;

class hkStatisticsProcess : public hkReferencedObject, public hkProcess {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkStatisticsProcess);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerProcess();
    virtual int getProcessTag() { return m_tag; }
    static const char *getName() { return "Statistics"; }
    virtual void step(float);
protected:
    hkStatisticsProcess(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hkStatisticsProcess();
public:
    static unsigned int protocolVersion;
protected:
    static int m_tag;
    hkArray<hkProcessContext *, hkContainerHeapAllocator> m_contexts;
    hkArray<char, hkContainerHeapAllocator> m_infoBuffer;
    hkArray<char, hkContainerHeapAllocator> m_strBuffer;
};
