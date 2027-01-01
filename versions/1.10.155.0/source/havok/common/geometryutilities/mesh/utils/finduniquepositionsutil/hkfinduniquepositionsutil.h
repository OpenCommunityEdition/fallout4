#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

class hkVector4f;
struct hkContainerHeapAllocator;
namespace hkTrait { template <int T> struct TraitBool; }

class hkFindUniquePositionsUtil {
public:
    struct Entry {
        char operator==(const hkTrait::TraitBool<1> &) const;
        int m_positionIndex;  // 0x0
        int m_nextEntryIndex;  // 0x4
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void reset(int);
    int addPosition(const hkVector4f &);
    void addPositions(const hkVector4f *, int);
    int findPosition(const hkVector4f &) const;
    static int getSizeInBytesFor(int);
    void setBuffer(void *, int);
    static unsigned int hashVector(const hkVector4f &);
    hkArray<hkVector4f, hkContainerHeapAllocator> m_positions;  // 0x0
    hkPointerMap<unsigned int, int, hkContainerHeapAllocator> m_hashMap;  // 0x10
    hkArray<hkFindUniquePositionsUtil::Entry, hkContainerHeapAllocator> m_entries;  // 0x20
};
