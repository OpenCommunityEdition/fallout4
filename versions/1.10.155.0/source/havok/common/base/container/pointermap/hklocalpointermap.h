#pragma once
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

// A map for a number of elements that is known before. They are on the stack of the thread.
template <class KEY, class VAL, class Allocator = hkContainerHeapAllocator>
class hkLocalPointerMap : public hkPointerMap<KEY, VAL, Allocator> {
public:
    hkLocalPointerMap(int capacity) : hkPointerMap<KEY, VAL, Allocator>(hkPointerMap<KEY, VAL, Allocator>::UNINITIALIZED) {
        m_numData = hkPointerMap<KEY, VAL, Allocator>::getSizeInBytesFor(capacity);
        m_data = hkAllocateStack<char>(m_numData, "LocalPointerMap");
        this->init(m_data.val(), m_numData);
    }

    ~hkLocalPointerMap() {
        this->m_map.clearAndDeallocate(Allocator().get(this));
        hkDeallocateStack<char>(m_data, m_numData);
    }

    unsigned int insert(KEY key, VAL val) { return hkPointerMap<KEY, VAL, Allocator>::insert(key, val); }

private:
    hkPadSpu<char *> m_data;
    int m_numData;
};
