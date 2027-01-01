#pragma once
#include "havok/common/base/container/array/hkarray.h"

struct UidItem;
struct hkContainerHeapAllocator;

namespace  {

struct ClassVersion {
    unsigned int operator==(const ClassVersion &);
    const char *name;
    int version;
};

}  // namespace

template <class T>
struct HeapArray {
    void insert(const T &);
    const T &top() const;
    int getSize() const;
    void replaceTop(const T &);
    void popTop();
    bool hasElement(const T &);
    hkArray<T, hkContainerHeapAllocator> m_elems;
};

struct UidItem {
    bool operator<(UidItem) const;
    bool operator==(UidItem) const;
    unsigned __int64 uid;
    int patchIndex;
};
