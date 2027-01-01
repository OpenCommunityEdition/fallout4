#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

struct hkpAgent1nSector {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgent1nSector);
    void *getBegin() { return m_data; }
    void *getEnd();
    void *getEndOfCapacity();
    int getCapacity() { return 496; }
    int getFreeBytes();
    hkpAgent1nSector(hkFinishLoadedObjectFlag);
    hkpAgent1nSector() : m_bytesAllocated(0) {}
    static const hkInternalClassMember Members[];
    unsigned int m_bytesAllocated;
    unsigned int m_pad0;
    unsigned int m_pad1;
    unsigned int m_pad2;
    unsigned char m_data[496];
};

struct hkpAgent1nTrack {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgent1nTrack);
    hkArray<hkpAgent1nSector *, hkContainerHeapAllocator> m_sectors;
};
