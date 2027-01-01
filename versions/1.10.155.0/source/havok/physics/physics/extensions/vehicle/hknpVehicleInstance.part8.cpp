#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "hkAabb16.h"
#include <windows.h>
#include <cstdint>

// @f4 0x141f9b220
// hkAllocateStack<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>   hkmemoryrouter.h:372
namespace f4m_141f9b230 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_141f9b230 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_f(int count)
{
    hkLifoAllocator_141f9b230* stack = (hkLifoAllocator_141f9b230*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(count * 64);
}
}   // namespace f4m_141f9b230

// @f4 0x141f9b270
// hkDeallocateStack<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>   hkmemoryrouter.h:385
namespace f4m_141f9b280 {
struct hkLifoAllocator_141f9b280;
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141f9b280* self, void* p, int numBytes);

struct hkLifoAllocator_141f9b280 {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;


    void fastBlockFree(char* p, int numBytes) {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && p + rounded == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
            return;
        }
        hkLifoAllocator_slowBlockFree(this, p, rounded);
    }
};

struct hkLifoAllocator_141f9b280;
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141f9b280* self, void* p, int numBytes);  // src: reasoned

extern DWORD hkMemoryRouter_s_memoryRouter;  // src: reasoned

struct hkbGeneratorOutput_141f9b280 { char d[64]; };

// src: PC_PDB_2019 0x141f9b280
void hkDeallocateStack_f(hkbGeneratorOutput_141f9b280* ptr, int n) {
    int bytes = (n * 64 + 127) & ~127;
    hkLifoAllocator_141f9b280* stack = (hkLifoAllocator_141f9b280*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    stack->fastBlockFree((char*)ptr, bytes);
}
}   // namespace f4m_141f9b280

// @f4 0x141f9b540
// hkArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput,hkContainerHeapAllocator>::~hkArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f9b550 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f9b550)

struct hkMemoryAllocator_141f9b550 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f9b550 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141f9b550 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f9b550*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f9b550<Elem_141f9b550>;
}   // namespace f4m_141f9b550

// @f4 0x141f9b670
// hkLocalArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::~hkLocalArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>   hklocalarray.h:54
namespace f4m_141f9b680 {
// src: placeholder name for hkLocalArray destructor hkLocalArray_dtor (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub_141f9b680 {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub_141f9b680();
};
hkLocalArrayStub_141f9b680::~hkLocalArrayStub_141f9b680()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 6) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 6));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f9b680

// @f4 0x141f9b8d0
// hkArrayBase<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f9b8e0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f9b8e0)

struct hkMemoryAllocator_141f9b8e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f9b8e0 {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase_141f9b8e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f9b8e0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f9b8e0<Elem_141f9b8e0>;
}   // namespace f4m_141f9b8e0

// @f4 0x141f9b930
// hkArrayBase<hknpVehicleInstance::WheelInfo>::_reserve   hkarray.inl:76
namespace f4m_141f9b940 {
struct HashSlot_141f94f20;
struct HashTable_141f94f20;

struct HashSlot_141f9b940
{
    uint32_t value;
};

struct HashTable_141f9b940
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f94f20*,void*,HashTable_141f94f20*,int,int);

HashSlot_141f9b940* hkArrayBase_reserve(HashTable_141f9b940* table, HashSlot_141f9b940* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f94f20*)slot, key, (HashTable_141f94f20*)table, capacity, 0xC0);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f9b940

// @f4 0x141f9ba90
// hkArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f9baa0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f9baa0)

struct hkMemoryAllocator_141f9baa0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f9baa0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141f9baa0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f9baa0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f9baa0<Elem_141f9baa0>;
}   // namespace f4m_141f9baa0
