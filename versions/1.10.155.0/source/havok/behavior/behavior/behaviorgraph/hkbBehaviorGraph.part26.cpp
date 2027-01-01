#include "f4_common.h"
#include <Windows.h>
#include <windows.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x1417443c0
// hkLocalBuffer<hkbGeneratorOutput const *>::hkLocalBuffer<hkbGeneratorOutput const *>   hklocalbuffer.h:69
namespace f4m_1417443d0 {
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

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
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
    hkLocalBuffer(int capacity, const char* what);
};

class hkbGeneratorOutput;

// src: PC_PDB_2019 0x1417443d0
template <>
hkLocalBuffer<hkbGeneratorOutput const*>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (capacity * static_cast<int>(sizeof(hkbGeneratorOutput const*)) + 127) & ~127;
    m_data = reinterpret_cast<hkbGeneratorOutput const**>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace f4m_1417443d0

// @f4 0x141744420
// hkLocalPointerMap<short,hkbNodeInternalStateInfo const *,hkContainerHeapAllocator>::hkLocalPointerMap<short,hkbNodeInternalStateInfo const *,hkContainerHeapAllocator>   hklocalpointermap.h:21
namespace f4m_141744430 {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

template <typename T> struct hkMapOperations
{
};

class hkbNodeInternalStateInfo;
struct hkContainerHeapAllocator
{
};

class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    template <typename K, typename V, typename A> friend class hkLocalPointerMap;
};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    static int getSizeInBytesFor(int numElements);
    void init(void* buffer, int sizeInBytes);

    void* elem;             // 0x00
    int numElems;           // 0x08
    int hashMod;            // 0x0c
};

typedef hkMapBase<unsigned long long, unsigned long long, hkMapOperations<unsigned long long> > hkMap64;

template <typename K, typename V, typename A>
class hkLocalPointerMap : public hkMap64
{
public:
    hkLocalPointerMap(int numKeys);

    void* buffer;           // 0x10
    int sizeInBytes;        // 0x18
};

// src: PC_PDB_2019 0x141744430
template <typename K, typename V, typename A>
hkLocalPointerMap<K, V, A>::hkLocalPointerMap(int numKeys)
{
    int size = getSizeInBytesFor(numKeys);
    sizeInBytes = size;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = (size + 127) & ~127;
    char* p = allocator->cur;
    char* next = p + bytes;
    void* memory;
    if (bytes > allocator->slabSize || next > allocator->end)
        memory = allocator->allocateFromNewSlab(bytes);
    else
    {
        allocator->cur = next;
        memory = p;
    }
    buffer = memory;
    init(buffer, sizeInBytes);
}

template hkLocalPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>::hkLocalPointerMap(int);
}   // namespace f4m_141744430

// @f4 0x1417444a0
// hkLocalPointerMap<hkbGenerator *,int,hkContainerHeapAllocator>::hkLocalPointerMap<hkbGenerator *,int,hkContainerHeapAllocator>   hklocalpointermap.h:21
namespace f4m_1417444b0 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1417444b0 {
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

struct hkLocalPointerMap_1417444b0 {
    char pad[0x10];
    void* m_storage;
    int m_sizeInBytes;

    void* init(void* buf, int bytes);   // src: reasoned
    hkLocalPointerMap_1417444b0* hkLocalPointerMap_ctor(int numKeys);
};
int hkMapBase_getSizeInBytesFor(int numKeys);
void hkMapBase_init(void* self, void* buf, int bytes);

hkLocalPointerMap_1417444b0* hkLocalPointerMap_1417444b0::hkLocalPointerMap_ctor(int numKeys)
{
    int bytes = hkMapBase_getSizeInBytesFor(numKeys);
    m_sizeInBytes = bytes;
    hkLifoAllocator_1417444b0* stack = (hkLifoAllocator_1417444b0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    m_storage = stack->fastBlockAlloc(bytes);
    hkMapBase_init(this, m_storage, m_sizeInBytes);
    return this;
}
}   // namespace f4m_1417444b0

// @f4 0x141744aa0
// hkArray<hkbBehaviorGraph::GlobalTransitionData *,hkContainerHeapAllocator>::~hkArray<hkbBehaviorGraph::GlobalTransitionData *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141744ab0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141744ab0)

struct hkMemoryAllocator_141744ab0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141744ab0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141744ab0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141744ab0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141744ab0<Elem_141744ab0>;
}   // namespace f4m_141744ab0

// @f4 0x141744b00
// hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator>::~hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141744b10 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_141744b10 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_141744b10 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_dtor_2(PointerArray_141744b10* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_141744b10* allocator = reinterpret_cast<Object_141744b10*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141744b10

// @f4 0x141744bc0
// hkArray<hkbNode *,hkContainerHeapAllocator>::~hkArray<hkbNode *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141744bd0 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_141744bd0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_141744bd0 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_dtor_3(PointerArray_141744bd0* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_141744bd0* allocator = reinterpret_cast<Object_141744bd0*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141744bd0
