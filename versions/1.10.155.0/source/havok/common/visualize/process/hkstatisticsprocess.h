#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkProcessContext;
struct hkContainerHeapAllocator;

class hkStatisticsProcess : public hkReferencedObject, public hkProcess {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static hkProcess * create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerProcess();
    virtual int getProcessTag();
    static const char * getName();
    virtual void step(float);
protected:
    hkStatisticsProcess(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hkStatisticsProcess();
public:
    static unsigned int protocolVersion;
protected:
    static int m_tag;
    hkArray<hkProcessContext *, hkContainerHeapAllocator> m_contexts;  // 0x40
    hkArray<char, hkContainerHeapAllocator> m_infoBuffer;  // 0x50
    hkArray<char, hkContainerHeapAllocator> m_strBuffer;  // 0x60
};
