#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <xmmintrin.h>
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141876fb0
// hkMemoryAllocator::_bufAlloc<hkaSkeletonMapperData::ChainMapping>   hkmemoryallocator.h:187
namespace f4m_141876fc0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ChainMapping
{
    uint8_t unknown000[0x70];
};

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int& size);
};

ChainMapping* hkMemoryAllocator_bufAlloc(hkMemoryAllocator* object, int& size)
{
    int bytes = size * 0x70;
    void* memory = object->unknown018(bytes);
    size = bytes / 0x70;
    return static_cast<ChainMapping*>(memory);
}
}   // namespace f4m_141876fc0

// @f4 0x141877000
// hkMemoryAllocator::_bufAlloc<hkaSkeletonMapperData::PartitionMappingRange>   hkmemoryallocator.h:187
namespace f4m_141877010 {
struct Allocator_141877010 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_2(Allocator_141877010* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141877010

// @f4 0x141877040
// hkMemoryAllocator::_bufAlloc<hkaSkeletonMapperData::SimpleMapping>   hkmemoryallocator.h:187
namespace f4m_141877050 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkaSkeletonMapperData {
    struct SimpleMapping {
        uint8_t unknown000[1];
    };
};

struct hkMemoryAllocator {
    virtual void* unknown000(unsigned int);
    virtual void* unknown008(int);
    virtual void unknown010(void*, int);
    virtual void* unknown018(int&);
    virtual void unknown020(void*, int);
    virtual void* unknown028(void*, int, int&);
    virtual void unknown030(void**, int, int);
    virtual void unknown038(void**, int, int);
    virtual void unknown040(void*);
    virtual int unknown048(const void*, int);
    virtual void unknown050();
    virtual void* unknown058();
};

hkaSkeletonMapperData::SimpleMapping* hkMemoryAllocator_bufAlloc_3(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut * 64;
    void* memory = object->unknown018(n);
    reqNumInOut = n / 64;
    return (hkaSkeletonMapperData::SimpleMapping*)memory;
}
}   // namespace f4m_141877050

// @f4 0x141877140
// hkAllocateStack<hkaSkeleton::Partition>   hkmemoryrouter.h:372
namespace f4m_141877150 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_141877150 {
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
    hkLifoAllocator_141877150* stack = (hkLifoAllocator_141877150*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(count * 16);
}
}   // namespace f4m_141877150

// @f4 0x141877190
// hkDeallocateStack<hkaSkeleton::Partition>   hkmemoryrouter.h:385
namespace f4m_1418771a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            hkLifoAllocator_slowBlockFree(this, p, numBytes);
        }
    }
};

struct Element_1418771a0 {
    char bytes[0x10];
};

// src: PC_PDB_2019 0x1418771a0 (hkDeallocateStack<hkaSkeleton::Partition>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_f(Element_1418771a0* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element_1418771a0) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace f4m_1418771a0

// @f4 0x141877380
// hkaSkeletonMapper::operator delete   hkaskeletonmapper.h:27
namespace f4m_141877390 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkaSkeletonMapper_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141877390

// @f4 0x141877500
// hkArray<hkaSkeletonMapperData::PartitionMappingRange,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141877510 {
struct hkMemoryAllocator_141877510 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray_141877510 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141877510& operator=(const hkArray_141877510& a);
};

// src: PC_PDB_2019 0x141877510
hkArray_141877510& hkArray_141877510::operator=(const hkArray_141877510& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141877510*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141877510*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141877510

// @f4 0x141877690
// hkRefPtr<hkaSkeleton const >::operator=   hkrefptr.inl:73
namespace f4m_1418776a0 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1418776a0)

struct hkRefObj_1418776a0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_1418776a0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_1418776a0 {
    const hkRefObj_1418776a0* m_pntr;

    void hkRefPtr_op_assign(const hkRefPtr_1418776a0& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_1418776a0(hkRefPtr_1418776a0* a, const hkRefPtr_1418776a0& b) {
    a->hkRefPtr_op_assign(b);
}
}   // namespace f4m_1418776a0

// @f4 0x141878120
// hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::copyFromArray   hkarray.inl:119
namespace f4m_141878130 {
// hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::copyFromArray
// src: PDB 1.10.155

class hkMemoryAllocator
{
public:
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* memory, int numBytes) = 0;
    virtual void* blockRealloc(void* memory, int numBytes) = 0;
    virtual void* bufAlloc(int& numBytes) = 0;
    virtual void bufFree(void* memory, int numBytes) = 0;
};

struct hkaSkeletonMapperData
{
    struct PartitionMappingRange
    {
        int partitionIndex;
        int rangeIndex;
    };
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        ELEMENT_SIZE = sizeof(T)
    };

    hkArrayBase& copyFromArray(hkMemoryAllocator* allocator, const hkArrayBase& array);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
hkArrayBase<T>& hkArrayBase<T>::copyFromArray(hkMemoryAllocator* allocator, const hkArrayBase& array)
{
    int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < array.m_size)
    {
        if (m_capacityAndFlags >= 0)
        {
            allocator->bufFree(m_data, capacity * ELEMENT_SIZE);
        }

        int numBytes = array.m_size * ELEMENT_SIZE;
        m_data = static_cast<T*>(allocator->bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / ELEMENT_SIZE;
    }

    int count = array.m_size;
    m_size = count;
    T* dst = m_data;
    const T* src = array.m_data;
    for (int i = 0; i < count; ++i)
    {
        dst[i] = src[i];
    }
    return *this;
}

template class hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>;
}   // namespace f4m_141878130
