#include "f4_common.h"
#include <new>
#include <stddef.h>
#include <string.h>
namespace Umbra { class OutOfMemoryException {}; }

// 1.10.163: 0x1428f2000
namespace f4m_1428f2000 {
namespace Umbra
{
// src: RTTI
class OutOfMemoryException {};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t bytes, const char* info);
    virtual void deallocate(void* memory);
};

class RuntimeTomeGenerator
{
public:
    struct PortalCoordinatePair
    {
        int x;
        int y;
    };

    struct PortalBounds
    {
        PortalBounds& operator=(const PortalBounds& other)
        {
            minCoord = other.minCoord;
            maxCoord = other.maxCoord;
            return *this;
        }

        PortalCoordinatePair minCoord;
        PortalCoordinatePair maxCoord;
    };

    struct ExternalPortal
    {
        ExternalPortal()
        {
            bounds.minCoord.x = 0x7fffffff;
            bounds.minCoord.y = 0x7fffffff;
            bounds.maxCoord.x = -0x7fffffff;
            bounds.maxCoord.y = -0x7fffffff;
        }

        int uiUnknown00;
        int uiUnknown04;
        PortalBounds bounds;
        int uiUnknown18;
    };
};

template <class T>
class Array
{
public:
    bool pushBack(const T& item);

private:
    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};
}

void FUN_1428e91c0(Umbra::RuntimeTomeGenerator::ExternalPortal* destination,
                   const Umbra::RuntimeTomeGenerator::ExternalPortal* source, int count);

// src: reasoned (Umbra::Array<T>::pushBack, appending an ExternalPortal element)
template <>
bool Umbra::Array<Umbra::RuntimeTomeGenerator::ExternalPortal>::pushBack(
    const Umbra::RuntimeTomeGenerator::ExternalPortal& item)
{
    typedef Umbra::RuntimeTomeGenerator::ExternalPortal Portal;
    const int newSize = m_size + 1;
    const int oldSize = m_size;
    if (newSize > m_capacity)
    {
        const int doubled = newSize * 2;
        int minimum = 16;
        const int& capacity = minimum >= doubled ? minimum : doubled;
        const int newCapacity = capacity;
        const size_t headerSize = 16;
        char* block = static_cast<char*>(m_allocator->allocate(
            newCapacity * sizeof(Portal) + headerSize, 0));
        if (!block)
            throw Umbra::OutOfMemoryException();

        *reinterpret_cast<int*>(block) = newCapacity;
        Portal* replacement = reinterpret_cast<Portal*>(block + headerSize);
        for (int i = 0; i < newCapacity; ++i)
            new (replacement + i) Portal;

        m_capacity = newCapacity;
        if (replacement)
        {
            if (m_data)
            {
                if (m_size)
                {
                    const int& count = m_size <= newSize ? m_size : newSize;
                    FUN_1428e91c0(replacement, m_data, count);
                }
                if (m_data)
                    m_allocator->deallocate(reinterpret_cast<char*>(m_data) - headerSize);
            }
            m_data = replacement;
        }
    }

    m_size = newSize;
    m_data[oldSize] = item;
    return true;
}
}   // namespace f4m_1428f2000

// 1.10.163: 0x1428f21f0
namespace f4m_1428f21f0 {
// Appends one element to an Umbra array of heap blocks, growing it (doubled, at least 16) when full;
// throws when out of memory.

namespace Umbra
{
class RuntimeStructBuilder
{
public:
    struct HeapBlock
    {
        void* memory;
        int size;
        int used;
        void* next;
    };
};

void FUN_1428e9260(RuntimeStructBuilder::HeapBlock* destination, const RuntimeStructBuilder::HeapBlock* source, int count);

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
                    FUN_1428e9260(data, m_data, min2(m_size, newSize));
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

// src: PDB 1.10.155 0x1428f21f0
template <class T> bool Array<T>::pushBack(const T& element)
{
    int index = m_size;
    update(m_size + 1, true, false, false);
    m_data[index] = element;
    return true;
}

template bool Array<RuntimeStructBuilder::HeapBlock>::pushBack(const RuntimeStructBuilder::HeapBlock& element);
}
}   // namespace f4m_1428f21f0

// 1.10.163: 0x1428f2310
namespace f4m_1428f2310 {
// Appends one element to an Umbra array of k-d tree splits, growing it (doubled, at least 16) when full;
// throws when out of memory.

namespace Umbra
{
class Allocator;

template <class A> class RuntimeSpatialSubdivision
{
public:
    struct KDSplit
    {
        int axis;
        float position;
    };
    struct Node
    {
        unsigned int left;
        unsigned int right;
    };
};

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

// src: PDB 1.10.155 0x1428f2310
template <class T> bool Array<T>::pushBack(const T& element)
{
    int index = m_size;
    update(m_size + 1, true, false, false);
    m_data[index] = element;
    return true;
}

template bool Array<RuntimeSpatialSubdivision<Allocator>::KDSplit>::pushBack(const RuntimeSpatialSubdivision<Allocator>::KDSplit& element);
}
}   // namespace f4m_1428f2310

// 1.10.163: 0x1428f2430
namespace f4m_1428f2430 {
namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t bytes, const char* info);
    virtual void deallocate(void* allocation);
};

class Portal
{
public:
    Portal()
        : m_unk00(0)
        , m_unk04(0)
        , m_unk08(0)
        , m_unk0C(0)
    {
    }

    uint32_t m_unk00;
    uint32_t m_unk04;
    uint32_t m_unk08;
    uint32_t m_unk0C;
};

template <class T>
inline const T& min(const T& a, const T& b)
{
    return a <= b ? a : b;
}

template <class T>
inline const T& max(const T& a, const T& b)
{
    return a <= b ? b : a;
}

class Base
{
protected:
    template <class T>
    T* newArray(void* mem, int count)
    {
        const size_t headerSize = 16;
        *reinterpret_cast<int*>(mem) = count;
        T* ptr = reinterpret_cast<T*>(reinterpret_cast<char*>(mem) + headerSize);
        // Q14: Guarding the signed count in a ptrdiff_t local before the != 0 countdown loop keeps
        // the signed jle entry check and dec/jne back-edge while matching the rbx/rdi/rbp/r12 assignment.
        ptrdiff_t remaining = count;
        if (remaining > 0)
        {
            for (T* slot = ptr; remaining != 0; --remaining, ++slot)
                new (slot) T;
        }
        return ptr;
    }

    template <class T>
    void deleteArray(T* ptr)
    {
        const size_t headerSize = 16;
        if (ptr)
            m_allocator->deallocate(reinterpret_cast<char*>(ptr) - headerSize);
    }

    Allocator* m_allocator;
};
}

void FUN_1428e9330(Umbra::Portal* destination, const Umbra::Portal* source, int count);

namespace Umbra
{
template <class T>
class Array : public Base
{
public:
    bool pushBack(const T& elem);

private:
    bool update(int newSize, bool copy, bool shrink, bool exact)
    {
        if (newSize == 0 && shrink)
        {
            deleteArray(m_data);
            m_data = 0;
            m_capacity = 0;
            m_size = 0;
            return true;
        }
        if (newSize > m_capacity || (shrink && newSize < m_capacity))
        {
            int newCap;
            if (exact)
            {
                newCap = newSize;
            }
            else
            {
                int dblCap = newSize * 2;
                int minCap = 16;
                newCap = max(dblCap, minCap);
            }
            const size_t headerSize = 16;
            void* mem = m_allocator->allocate(newCap * sizeof(T) + headerSize, 0);
            if (!mem)
                throw OutOfMemoryException();
            T* newData = newArray<T>(mem, newCap);
            m_capacity = newCap;
            if (newData)
            {
                if (m_data)
                {
                    if (copy && m_size)
                        FUN_1428e9330(newData, m_data, min(m_size, newSize));
                    deleteArray(m_data);
                }
                m_data = newData;
            }
        }
        m_size = newSize;
        return true;
    }

    T* m_data;
    int m_capacity;
    int m_size;
};

// src: reasoned (alphabetical sibling of Umbra::Array<Portal>::reset/resize/update at 0x1428f3530/0x1428f39f0/0x1428f5eb0)
template <>
bool Array<Portal>::pushBack(const Portal& elem)
{
    int oldSize = m_size;
    if (update(m_size + 1, true, false, false))
    {
        m_data[oldSize] = elem;
        return true;
    }
    return false;
}
}
}   // namespace f4m_1428f2430

// 1.10.163: 0x1428f2ea0
namespace f4m_1428f2ea0 {
namespace Umbra {

class Allocator_1428f2ea0 {
public:
    virtual ~Allocator_1428f2ea0();
    virtual void* allocate(size_t auiSize, const char* apInfo = 0);
};

template <class T>
class Array {
public:
    bool pushBack(const T& arItem);
    unsigned char pad00[0x18];
};

class RuntimeStructBuilder {
public:
    struct HeapBlock {
        char* pBase;
        char* pCurrent;
        uint32_t uiSize;
    };


    unsigned char pad00[0x8d];
    bool bHasHeap;
    unsigned char pad8e[0x2];
    Array<HeapBlock> kHeaps;
};

static inline char* allocAligned16(Allocator_1428f2ea0* apAllocator, size_t auiSize)
{
    char* pRaw = static_cast<char*>(apAllocator->allocate(auiSize + 0x14));
    if (!pRaw)
        return 0;
    char* pAligned = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pRaw) + 0x13) & ~static_cast<uintptr_t>(0xf));
    reinterpret_cast<uint32_t*>(pAligned)[-1] = static_cast<uint32_t>(pAligned - pRaw);
    return pAligned;
}

}

// src: PC_PDB_2019 0x1428f2ea0
bool FUN_1428f2ea0(Umbra::RuntimeStructBuilder* apBuilder, Umbra::Allocator_1428f2ea0* apAllocator, size_t auiSize)
{
    if (auiSize < 0x40)
        return false;
    size_t uiHeapSize = auiSize - 0x40;
    Umbra::RuntimeStructBuilder::HeapBlock kBlock;
    kBlock.pBase = Umbra::allocAligned16(apAllocator, uiHeapSize);
    if (!kBlock.pBase)
        return false;
    kBlock.pCurrent = kBlock.pBase;
    kBlock.uiSize = static_cast<uint32_t>(uiHeapSize);
    if (!apBuilder->kHeaps.pushBack(kBlock))
        return false;
    apBuilder->bHasHeap = true;
    return true;
}
}   // namespace f4m_1428f2ea0

// 1.10.163: 0x1428f2f40
namespace f4m_1428f2f40 {
// Resets an Umbra array of integers to a new size without keeping its contents (reallocated to exactly that
// size when it does not fit); throws when out of memory.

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
    bool reset(int newSize);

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

// src: PDB 1.10.155 0x1428f2f40
template <class T> bool Array<T>::reset(int newSize)
{
    return update(newSize, false, false, true);
}

template bool Array<int>::reset(int newSize);
}
}   // namespace f4m_1428f2f40

// 1.10.163: 0x1428f2fd0
namespace f4m_1428f2fd0 {
class Allocator {
public:
    virtual void Unk00();
    virtual void* Allocate(size_t size, uint32_t flags);
    virtual void Free(void* memory);
};

struct CountedHeader {
    int32_t count;
    int32_t unk04;
    uint64_t unk08;
};

struct IntBuffer {
    bool FUN_1428f2fd0(int32_t count);

    Allocator* allocator;
    int32_t* data;
    int32_t capacity;
    int32_t size;
};

namespace Umbra {
class OutOfMemoryException {
};
}

// Grows the buffer to hold count values and sets the size.
bool IntBuffer::FUN_1428f2fd0(int32_t count) {
    if (count > capacity) {
        CountedHeader* header = static_cast<CountedHeader*>(allocator->Allocate(count * sizeof(int32_t) + sizeof(CountedHeader), 0));
        if (!header) {
            throw Umbra::OutOfMemoryException();
        }
        header->count = count;
        capacity = count;
        int32_t* values = reinterpret_cast<int32_t*>(header + 1);
        if (values) {
            if (data) {
                allocator->Free(reinterpret_cast<CountedHeader*>(data) - 1);
            }
            data = values;
        }
    }
    size = count;
    return true;
}
}   // namespace f4m_1428f2fd0
