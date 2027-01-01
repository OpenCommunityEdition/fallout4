#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

struct hkContainerHeapAllocator;
template <class TYPE> class hknpGrid;

template <class TYPE>
class __declspec(align(16)) hknpGrid {
public:
    typedef TYPE Type;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpGrid);
    template <class WRITER, class RANGE>
    void addRange(WRITER &writer, int index, const RANGE &range);
    hknpGrid() {}
    void setSize(int size);
    int getSize();
    void clearGrid();
    void setInvalid();
    bool isEmpty() const;
    TYPE &operator[](int i) { return m_entries[i]; }
    const TYPE &operator[](int i) const { return m_entries[i]; }
    hkArray<TYPE, hkContainerHeapAllocator> m_entries;
};

template <class TYPE>
class hknpGridEntries {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpGridEntries);
    hknpGridEntries() : m_entries(0) {}
    void set(hknpGrid<TYPE> *grid) {
        if (grid) {
            m_entries = grid->m_entries.begin();
        }
    }
    hkPadSpu<TYPE *> m_entries;
};

struct hknpIdxRange {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpIdxRange);
    hknpIdxRange(int start, int numElements);
    hknpIdxRange() {}
    void clearRange() {
        m_start = -1;
        m_numElements = 0;
    }
    bool isEmpty() const;
    int m_start;
    int m_numElements;
};

#include "havok/physics/physics/dynamics/world/grid/hknpgrid.inl"
