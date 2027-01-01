#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkVector4f;
struct hkContainerHeapAllocator;

class hkFindUniquePositionsUtil {
public:
    struct Entry {
        HK_DECLARE_POD_TYPE();
        int m_positionIndex;
        int m_nextEntryIndex;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkFindUniquePositionsUtil);
    void reset(int);
    int addPosition(const hkVector4f &);
    void addPositions(const hkVector4f *, int);
    int findPosition(const hkVector4f &) const;
    static int getSizeInBytesFor(int);
    void setBuffer(void *, int);
    static unsigned int hashVector(const hkVector4f &);
    hkArray<hkVector4f, hkContainerHeapAllocator> m_positions;
    hkPointerMap<unsigned int, int, hkContainerHeapAllocator> m_hashMap;
    hkArray<Entry, hkContainerHeapAllocator> m_entries;
};
