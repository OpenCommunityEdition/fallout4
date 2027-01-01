#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"

struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
namespace hkcdDynamicTree { struct DynamicStorage32; }

namespace {

struct MapKey32 {
    MapKey32(unsigned int);
    MapKey32();
    unsigned int m_key;
    hkBool m_isValid;
};

struct MapOperationsMapKey32 {
    static unsigned int hash(MapKey32, unsigned int);
    static void invalidate(MapKey32 &);
    static unsigned int isValid(MapKey32);
    static unsigned int equal(MapKey32, MapKey32);
};

struct NeighborsQuery {
    NeighborsQuery(unsigned int, hkArray<unsigned int, hkContainerHeapAllocator> &);
    void processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext &);
    unsigned int m_queriedKey;
    hkArray<unsigned int, hkContainerHeapAllocator> &m_neighbors;
};

}  // namespace `anonymous-namespace'
