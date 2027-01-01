#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

// An array whose first memory is on the stack of the thread.
template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkLocalArray);
    hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        if (capacity) {
            this->m_data = hkAllocateStack<T>(capacity);
        }
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | static_cast<int>(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
    }

    void assertNotResized() {}
    hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    ~hkLocalArray() {
        if (!wasReallocated()) {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T *m_localMemory;
    int m_initialCapacity;
};
