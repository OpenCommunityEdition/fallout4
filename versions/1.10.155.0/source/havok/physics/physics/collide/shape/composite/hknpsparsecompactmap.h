#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class KEY> class hknpSparseCompactMap;
namespace hknpSparseCompactMapUtil { struct Entry; }

namespace hknpSparseCompactMapUtil {

struct Entry {
    bool operator<(const hknpSparseCompactMapUtil::Entry &) const;
    unsigned int m_key;
    unsigned int m_value;
};

}  // namespace hknpSparseCompactMapUtil

template <class KEY>
class hknpSparseCompactMap {
public:
    typedef hknpSparseCompactMap<KEY> ThisType;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSparseCompactMap);
    static const hkClass &staticClass();
    hknpSparseCompactMap();
    hknpSparseCompactMap(hkFinishLoadedObjectFlag);
    void buildMap(int, int, int, hknpSparseCompactMapUtil::Entry *, int);
    unsigned int lookup(unsigned int) const;
    static const hkInternalClassMember Members[];
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<KEY, hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<KEY, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};
