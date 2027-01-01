#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

template <class T>
class hkFixedArray {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkFixedArray);
    hkFixedArray(T *buffer, int) : m_data(buffer) {}
    T &operator[](int i) { return m_data.val()[i]; }
    const T &operator[](int i) const { return m_data.val()[i]; }
    T *begin() { return m_data; }
    const T *begin() const { return m_data; }

protected:
    hkFixedArray() {}
    hkPadSpu<T *> m_data;
    hkPadSpu<int> m_size;
};

// A number of elements on the stack of the thread. Nothing constructs them.
template <class T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    hkLocalBuffer(int capacity, const char *what = "Buffer") {
        this->m_data = hkAllocateStack<T>(capacity, what);
        this->m_size = capacity;
    }

    ~hkLocalBuffer() { hkDeallocateStack<T>(this->m_data, this->m_size); }
    int getSize() const { return this->m_size; }
};
