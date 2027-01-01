#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkpMoppPrimitiveInfo {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppPrimitiveInfo);
    unsigned int ID;
};

class hkpMoppVirtualMachine {
public:
    typedef int hkpMoppFixedPoint;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppVirtualMachine);
    hkpMoppVirtualMachine() {}
    ~hkpMoppVirtualMachine() {}
    int getNumHits() const { return m_primitives_out->getSize(); }
protected:
    void addHit(unsigned int, const unsigned int *);
    void initQuery(hkArray<hkpMoppPrimitiveInfo, hkContainerHeapAllocator> *);
    static int toIntMin(float);
    static int toIntMax(float);
    static int read24(const unsigned char *);
public:
    hkArray<hkpMoppPrimitiveInfo, hkContainerHeapAllocator> *m_primitives_out;
    int padding[3];
};
