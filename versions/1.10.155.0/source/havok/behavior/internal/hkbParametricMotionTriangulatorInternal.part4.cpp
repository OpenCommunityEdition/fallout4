#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141a68060
// hkLocalArray<hkVector2f>::hkLocalArray<hkVector2f>   hklocalarray.h:35
namespace f4m_141a68070 {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    friend struct hkLocalArrayVector2f_141a68070;
};

struct hkVector2f_141a68070 { float x, y; };

struct hkLocalArrayVector2f_141a68070
{
    hkLocalArrayVector2f_141a68070(int capacity);

    hkVector2f_141a68070* m_data;           // 0x00
    int m_size;                             // 0x08
    int m_capacityAndFlags;                 // 0x0c
    hkVector2f_141a68070* m_localMemory;    // 0x10
    int m_initialCapacity;                  // 0x18
};

// src: PC_PDB_2019 0x141a68070
hkLocalArrayVector2f_141a68070::hkLocalArrayVector2f_141a68070(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;
    void* memory = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (capacity * (int)sizeof(hkVector2f_141a68070) + 127) & ~127;
        char* p = allocator->cur;
        char* next = p + bytes;
        if (bytes > allocator->slabSize || next > allocator->end)
            memory = allocator->allocateFromNewSlab(bytes);
        else
        {
            allocator->cur = next;
            memory = p;
        }
    }
    m_data = (hkVector2f_141a68070*)memory;
    m_localMemory = (hkVector2f_141a68070*)memory;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace f4m_141a68070

// @f4 0x141a68180
// hkLocalArray<hkVector2f>::~hkLocalArray<hkVector2f>   hklocalarray.h:54
namespace f4m_141a68190 {
template <typename T> class hkLocalArray;

class hkLifoAllocator
{
protected:
    void slowBlockFree(void* block, int numBytes);
    template <typename T> friend class hkLocalArray;
public:
    char pad[0x10];
    int slabSize;               // 0x10
    int pad14;
    char* current;              // 0x18
    char* end;                  // 0x20
    char* firstNonLifoEnd;      // 0x28
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

class hkVector2f
{
public:
    float x, y;
};

template <typename T>
class hkLocalArray
{
public:
    ~hkLocalArray();

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    T* m_localMemory;           // 0x10
    int m_initialCapacity;      // 0x18
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

// src: PC_PDB_2019 0x141a68190
template <>
hkLocalArray<hkVector2f>::~hkLocalArray()
{
    hkVector2f* local = m_localMemory;
    if (local == m_data)
        m_size = 0;
    int bytes = (m_initialCapacity * (int)sizeof(hkVector2f) + 127) & 0xffffff80;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (bytes + 15) & 0xfffffff0;
    if (bytes > allocator->slabSize || (char*)local + aligned != allocator->current || allocator->firstNonLifoEnd == (char*)local)
        allocator->slowBlockFree(local, aligned);
    else
        allocator->current = (char*)local;
    int flags = m_capacityAndFlags;
    m_size = 0;
    if (flags >= 0)
    {
        hkMemoryAllocator& container = hkContainerHeapAllocator_s_alloc;
        container.bufFree(m_data, (flags & 0x3fffffff) * (int)sizeof(hkVector2f));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141a68190
