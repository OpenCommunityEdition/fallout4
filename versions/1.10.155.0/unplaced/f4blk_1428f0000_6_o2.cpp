#include "f4_common.h"
#include <stddef.h>
#include <new>
#include <intrin.h>
#include <string.h>


// 1.10.163: 0x1428f6d90
namespace f4m_1428f6d90 {
// Appends one element to an Umbra array of characters, growing it (doubled, at least 16) when full;
// throws when out of memory.

namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool pushBack(const T& element);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f6d90
template <class T> bool Array<T>::pushBack(const T& element)
{
    int index = m_size;
    update(m_size + 1, true, false, false);
    m_data[index] = element;
    return true;
}

template bool Array<char>::pushBack(const char& element);
}
}   // namespace f4m_1428f6d90
