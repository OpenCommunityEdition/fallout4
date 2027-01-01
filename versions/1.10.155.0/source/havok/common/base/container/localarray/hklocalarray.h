#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

// An array whose first memory is on the stack of the thread.
template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkLocalArray);
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        T *memory = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_data = memory;
        m_localMemory = memory;
        this->m_capacityAndFlags = capacity | static_cast<int>(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
    }

    void assertNotResized() {}
    hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    __forceinline ~hkLocalArray() {
        if (!wasReallocated()) {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T *m_localMemory;
    int m_initialCapacity;
};
