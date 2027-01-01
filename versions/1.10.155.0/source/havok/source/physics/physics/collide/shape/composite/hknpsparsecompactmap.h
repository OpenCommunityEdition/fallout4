#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T> class hknpSparseCompactMap;
namespace hknpSparseCompactMapUtil { struct Entry; }

namespace hknpSparseCompactMapUtil {

struct Entry {
    bool operator<(const hknpSparseCompactMapUtil::Entry &) const;
    unsigned int m_key;  // 0x0
    unsigned int m_value;  // 0x4
};

}  // namespace hknpSparseCompactMapUtil

template <class T>
class hknpSparseCompactMap {
public:
    typedef hknpSparseCompactMap<T> ThisType;
    // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
    // TODO operator new: DEPENDENT * operator new(DEPENDENT)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
    // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
    // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
    static const hkClass & staticClass();
    // TODO hknpSparseCompactMap: DEPENDENT hknpSparseCompactMap()
    // TODO hknpSparseCompactMap: DEPENDENT hknpSparseCompactMap(hkFinishLoadedObjectFlag)
    // TODO buildMap: DEPENDENT buildMap(DEPENDENT, DEPENDENT, DEPENDENT, hknpSparseCompactMapUtil::Entry *, DEPENDENT)
    // TODO lookup: DEPENDENT lookup(DEPENDENT)
    static const hkInternalClassMember Members[0];
    // TODO m_secondaryKeyMask: its type differs between instantiations, such as unsigned int
    // TODO m_sencondaryKeyBits: its type differs between instantiations, such as unsigned int
    hkArray<T, hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<T, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};
