#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include <emmintrin.h>
#include <windows.h>
#include <cstdint>
#include <Windows.h>

// @f4 0x1419d09a0
// hkLocalBuffer<hkMatrix4f>::hkLocalBuffer<hkMatrix4f>   hklocalbuffer.h:69
namespace f4m_1419d09b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMatrix4f {
    float elements[16];
};

class hkLifoAllocator {
public:
    void* blockAlloc(int numBytes) {
        char* current = m_cur;
        const int alignedSize = (numBytes + 127) & ~127;
        char* next = current + alignedSize;
        if (alignedSize > m_slabSize || next > m_end) {
            return allocateFromNewSlab(alignedSize);
        }
        m_cur = next;
        return current;
    }

protected:
    void* allocateFromNewSlab(int numBytes);

private:
    char allocatorPrefix[0x10];
    int m_slabSize;
    char* m_cur;
    char* m_end;
};

template <class T>
class hkFixedArray {
protected:
    T* m_data;
    int m_size;
};

template <class T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    hkLocalBuffer(int capacity, const char* what);
};

// src: PC_PDB_2019 0x1419d09b0
template <>
hkLocalBuffer<hkMatrix4f>::hkLocalBuffer(int capacity, const char*) {
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    m_data = static_cast<hkMatrix4f*>(allocator->blockAlloc(capacity * static_cast<int>(sizeof(hkMatrix4f))));
    m_size = capacity;
}
}   // namespace f4m_1419d09b0

// @f4 0x1419d0a10
// hkArray<hkDisplayGeometry *,hkContainerHeapAllocator>::~hkArray<hkDisplayGeometry *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419d0a20 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419d0a20)

struct hkMemoryAllocator_1419d0a20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419d0a20 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419d0a20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419d0a20*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419d0a20<Elem_1419d0a20>;
}   // namespace f4m_1419d0a20

// @f4 0x1419d0a80
// hkInplaceArray<hkDisplayGeometry *,1,hkContainerHeapAllocator>::~hkInplaceArray<hkDisplayGeometry *,1,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1419d0a90 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419d0a90)

struct hkMemoryAllocator_1419d0a90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419d0a90 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419d0a90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419d0a90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419d0a90<Elem_1419d0a90>;
}   // namespace f4m_1419d0a90

// @f4 0x1419d0ae0
// hkInplaceArray<hkDisplayGeometry *,8,hkContainerHeapAllocator>::~hkInplaceArray<hkDisplayGeometry *,8,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1419d0af0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419d0af0)

struct hkMemoryAllocator_1419d0af0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419d0af0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419d0af0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419d0af0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419d0af0<Elem_1419d0af0>;
}   // namespace f4m_1419d0af0

// @f4 0x1419d0b40
// hkLocalBuffer<hkMatrix4f>::~hkLocalBuffer<hkMatrix4f>   hklocalbuffer.h:76
namespace f4m_1419d0b50 {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};

class hkMatrix4f {
    float elements[16];
};

// src: PC_PDB_2019 0x1419d0b50
template <>
hkLocalBuffer<hkMatrix4f>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hkMatrix4f)) + 127) & ~127;
    hkMatrix4f* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->blockFree(p, numBytes);
}
}   // namespace f4m_1419d0b50

// @f4 0x1419d0bf0
// hkArrayBase<hkDisplayGeometry *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419d0c00 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419d0c00

// @f4 0x1419d0c80
// hkArray<hkDisplayGeometry *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419d0c90 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419d0c90)

struct hkMemoryAllocator_1419d0c90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419d0c90 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419d0c90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419d0c90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419d0c90<Elem_1419d0c90>;
}   // namespace f4m_1419d0c90
