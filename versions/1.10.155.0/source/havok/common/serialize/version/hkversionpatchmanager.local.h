#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

struct UidItem;
struct hkContainerHeapAllocator;

namespace `anonymous-namespace' {

struct ClassVersion {
    unsigned int operator==(const `anonymous-namespace'::ClassVersion &);
    const char * name;  // 0x0
    int version;  // 0x8
};

}  // namespace `anonymous-namespace'

template <class T>
struct HeapArray {
    // TODO insert: DEPENDENT insert(const T &)
    const T & top() const;
    // TODO getSize: DEPENDENT getSize()
    // TODO replaceTop: DEPENDENT replaceTop(const T &)
    // TODO popTop: DEPENDENT popTop()
    // TODO hasElement: DEPENDENT hasElement(const T &)
    hkArray<T, hkContainerHeapAllocator> m_elems;
};

struct UidItem {
    bool operator<(UidItem) const;
    bool operator==(UidItem) const;
    unsigned __int64 uid;  // 0x0
    int patchIndex;  // 0x8
};
