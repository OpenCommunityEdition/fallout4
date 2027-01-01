#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

// At most N elements, without an allocation.
template <class T, int N>
class hkFixedInplaceArray {
public:
    typedef T ItemType;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkFixedInplaceArray);
    hkFixedInplaceArray() : m_size(0) {}
    int getSize() const { return m_size; }
    bool isFull() const { return m_size == N; }
    void clear() { m_size = 0; }
    int getCapacity() const { return N; }
    T *begin() { return m_data; }
    const T *begin() const { return m_data; }

    void append(const T *items, int count) {
        while (count) {
            pushBack(*items++);
            count--;
        }
    }

    void setSize(int size) { m_size = size; }
    void setSizeUnchecked(int size) { m_size = size; }
    hkBool isEmpty() const { return m_size == 0; }
    T &expandOne() { return m_data[m_size++]; }

    T *expandBy(int n) {
        T *t = m_data + m_size;
        m_size += n;
        return t;
    }

    T &operator[](int i) { return m_data[i]; }
    const T &operator[](int i) const { return m_data[i]; }
    void pushBack(const T &e) { expandOne() = e; }
    void pushBackUnchecked(const T &e) { expandOne() = e; }
    void popBack() { m_size--; }

    void removeAt(int index) {
        m_size--;
        if (m_size != index) {
            m_data[index] = m_data[m_size];
        }
    }

    void insertAt(int index, const T &e) {
        for (int i = m_size; i > index; --i) {
            m_data[i] = m_data[i - 1];
        }
        m_data[index] = e;
        m_size++;
    }

    T &back() { return m_data[m_size - 1]; }
    const T &back() const { return m_data[m_size - 1]; }

    int indexOf(const T &v) const {
        for (int i = 0; i < m_size; ++i) {
            if (m_data[i] == v) {
                return i;
            }
        }
        return -1;
    }

protected:
    T m_data[N];
    int m_size;
};
