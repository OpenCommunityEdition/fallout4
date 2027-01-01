#include "f4_common.h"
#include <cstdint>

// @f4 0x141de7c10
// finishLoadedObjecthkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPair   hksetreflection.cpp:271
namespace f4m_141de7c20 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPair_f() {
}
}   // namespace f4m_141de7c20

// @f4 0x141de7c20
// cleanupLoadedObjecthkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPair   hksetreflection.cpp:277
namespace f4m_141de7c30 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7c30)

struct hkMemoryAllocator_141de7c30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de7c30 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de7c30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7c30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7c30<Elem_141de7c30>;
}   // namespace f4m_141de7c30

// @f4 0x141de7c90
// finishLoadedObjecthkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedint   hksetreflection.cpp:324
namespace f4m_141de7ca0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedint_f() {
}
}   // namespace f4m_141de7ca0

// @f4 0x141de7ca0
// cleanupLoadedObjecthkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedint   hksetreflection.cpp:330
namespace f4m_141de7cb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7cb0)

struct hkMemoryAllocator_141de7cb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de7cb0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de7cb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7cb0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7cb0<Elem_141de7cb0>;
}   // namespace f4m_141de7cb0

// @f4 0x141de7d10
// finishLoadedObjecthkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglong   hksetreflection.cpp:377
namespace f4m_141de7d20 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlong() {
}
}   // namespace f4m_141de7d20

// @f4 0x141de7d20
// cleanupLoadedObjecthkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglong   hksetreflection.cpp:383
namespace f4m_141de7d30 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7d30)

struct hkMemoryAllocator_141de7d30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de7d30 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de7d30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7d30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7d30<Elem_141de7d30>;
}   // namespace f4m_141de7d30

// @f4 0x141de82e0
// hkSet<unsigned int,hkContainerHeapAllocator,hkMapOperations<unsigned int> >::`scalar deleting destructor'
namespace f4m_141de82f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141de82f0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de82f0

// @f4 0x141de8360
// hkSet<hkIntRealPair,hkContainerHeapAllocator,hkMapOperations<hkIntRealPair> >::`scalar deleting destructor'
namespace f4m_141de8370 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141de8370(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de8370

// @f4 0x141de83e0
// hkSet<unsigned __int64,hkContainerHeapAllocator,hkMapOperations<unsigned __int64> >::`scalar deleting destructor'
namespace f4m_141de83f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141de83f0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de83f0

// @f4 0x142b00180
// `dynamic initializer for 'hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass''   hksetreflection.cpp:265
namespace f4m_142b00190 {
extern unsigned char hkSet_Members[];
extern unsigned char hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass()
{
    hkClass_ctor(hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass_f, "hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPair", 0, 24, 0, 0, 0, 0, hkSet_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b00190

// @f4 0x142b001e0
// `dynamic initializer for 'hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass''   hksetreflection.cpp:318
namespace f4m_142b001f0 {
extern unsigned char hkSet_Members_2[];
extern unsigned char hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass()
{
    hkClass_ctor(hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass_f, "hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedint", 0, 24, 0, 0, 0, 0, hkSet_Members_2, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b001f0

// @f4 0x142b00240
// `dynamic initializer for 'hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass''   hksetreflection.cpp:371
namespace f4m_142b00250 {
extern unsigned char hkSet_Members_3[];
extern unsigned char hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass()
{
    hkClass_ctor(hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass_f, "hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglong", 0, 24, 0, 0, 0, 0, hkSet_Members_3, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b00250
