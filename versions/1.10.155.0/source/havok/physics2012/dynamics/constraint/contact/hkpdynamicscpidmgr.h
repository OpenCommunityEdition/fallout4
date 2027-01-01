#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

template <class T, class U> class hkArray;

class hkpDynamicsCpIdMgr {
public:
    typedef unsigned char hkpValueType;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpDynamicsCpIdMgr);
    hkpDynamicsCpIdMgr();
    ~hkpDynamicsCpIdMgr() {}
    int newId(int);
    int indexOf(int value) const;
    void freeId(int);
    void decrementValuesGreater(int);
    void getAllUsedIds(hkArray<unsigned short, hkContainerHeapAllocator> &) const;
    unsigned char getValueAt(int id) const { return m_values[id]; }
    hkInplaceArray<unsigned char, 8, hkContainerHeapAllocator> m_values;
};
