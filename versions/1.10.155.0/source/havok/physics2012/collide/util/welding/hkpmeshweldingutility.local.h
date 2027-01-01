#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkContainerHeapAllocator;

struct hkEntry {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkEntry);
    float m_lo;
    float m_hi;
    float m_value;
};

class hkHistogram {
public:
    hkHistogram(bool);
    void addEntry(float, float, float);
    float evaluate();
private:
    float m_freeAngle;
    hkArray<hkEntry, hkContainerHeapAllocator> m_entries;
};
