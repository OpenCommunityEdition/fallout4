#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>

// @f4 0x141def080
// cleanupLoadedObjecthkcdStaticPvsBlockHeader   internalhkcdpvsreflection.cpp:86
namespace f4m_141def090 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdStaticPvsBlockHeader_f() {
}
}   // namespace f4m_141def090

// @f4 0x141def090
// finishLoadedObjecthkcdStaticPvs   internalhkcdpvsreflection.cpp:139
namespace f4m_141def0a0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkcdStaticPvs_f() {
}
}   // namespace f4m_141def0a0

// @f4 0x141def0a0
// cleanupLoadedObjecthkcdStaticPvs   internalhkcdpvsreflection.cpp:145
namespace f4m_141def0b0 {
void hkcdStaticPvs_dtor();

void cleanupLoadedObjecthkcdStaticPvs_f(void)
{
    hkcdStaticPvs_dtor();
    return;
}
}   // namespace f4m_141def0b0

// @f4 0x141def0b0
// hkArrayUtil::destruct<hkcdStaticPvs::BlockHeader>   hkarrayutil.inl:66
namespace f4m_141def0c0 {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct() {
}
}   // namespace f4m_141def0c0

// @f4 0x141def0c0
// hkArray<hkcdStaticPvs::BlockHeader,hkContainerHeapAllocator>::hkArray<hkcdStaticPvs::BlockHeader,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141def0d0 {
// src: PC_PDB_2019 0x141def0d0
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkcdStaticPvs {
public:
    hkcdStaticPvs(class hkFinishLoadedObjectFlag);
};

hkcdStaticPvs::hkcdStaticPvs(class hkFinishLoadedObjectFlag)
{
}
}   // namespace f4m_141def0d0

// @f4 0x141def0d0
// hkArrayBase<hkcdStaticPvs::BlockHeader>::hkArrayBase<hkcdStaticPvs::BlockHeader>   hkarray.h:291
namespace f4m_141def0e0 {
struct Obj_141def0e0
{
    void* hkArrayBase_ctor();
};

void* Obj_141def0e0::hkArrayBase_ctor()
{
    return this;
}
}   // namespace f4m_141def0e0

// @f4 0x141def0e0
// hkcdStaticPvs::hkcdStaticPvs   hkcdpvs.h:84
namespace f4m_141def0f0 {
struct Obj_141def0f0
{
    void* hkcdStaticPvs_ctor();
};

void* Obj_141def0f0::hkcdStaticPvs_ctor()
{
    return this;
}
}   // namespace f4m_141def0f0

// @f4 0x141def0f0
// hkArray<hkcdStaticPvs::BlockHeader,hkContainerHeapAllocator>::~hkArray<hkcdStaticPvs::BlockHeader,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141def100 {
// src: PC_PDB_2019 0x140060630 (twin 0x141def100)

struct hkMemoryAllocator_141def100 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141def100 {
    uint64_t f;
};

template <typename T>
struct hkArray_141def100 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141def100*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141def100<Elem_141def100>;
}   // namespace f4m_141def100

// @f4 0x141def260
// hkcdStaticPvs::operator delete   hkcdpvs.h:20
namespace f4m_141def270 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadContext
{
    uint8_t unk00[0x58];
    void* allocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*free)(void* allocator, void* object, uint32_t size);
};

void hkcdStaticPvs_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = context->allocator;
        AllocatorVtable* vtable = *(AllocatorVtable**)allocator;
        vtable->free(allocator, object, 0x70);
    }
}
}   // namespace f4m_141def270

// @f4 0x141def2a0
// hkcdStaticPvs::`scalar deleting destructor'
namespace f4m_141def2b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdStaticPvs_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141def2b0(void* self, uint32_t flags) {
    hkcdStaticPvs_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x70);
    }
    return self;
}
}   // namespace f4m_141def2b0

// @f4 0x141def2f0
// hkArrayBase<hkcdStaticPvs::BlockHeader>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141def300 {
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
}   // namespace f4m_141def300

// @f4 0x141def360
// hkArray<hkcdStaticPvs::BlockHeader,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141def370 {
// src: PC_PDB_2019 0x140060630 (twin 0x141def370)

struct hkMemoryAllocator_141def370 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141def370 {
    uint64_t f;
};

template <typename T>
struct hkArray_141def370 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141def370*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141def370<Elem_141def370>;
}   // namespace f4m_141def370

// @f4 0x142b05030
// `dynamic initializer for 'hkcdStaticPvsBlockHeaderClass''   internalhkcdpvsreflection.cpp:76
namespace f4m_142b05040 {
extern const char hkcdStaticPvs_BlockHeaderClass_Members[];
extern unsigned char hkcdStaticPvsBlockHeaderClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticPvsBlockHeaderClass()
{
    hkClass_ctor(hkcdStaticPvsBlockHeaderClass_f, "hkcdStaticPvsBlockHeader", 0, 8, 0, 0, 0, 0, hkcdStaticPvs_BlockHeaderClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b05040

// @f4 0x142b05090
// `dynamic initializer for 'hkcdStaticPvsClass''   internalhkcdpvsreflection.cpp:129
namespace f4m_142b050a0 {
extern unsigned char hkcdStaticPvsClass_Members[];
extern unsigned char hkcdStaticPvsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticPvsClass()
{
    hkClass_ctor(hkcdStaticPvsClass_f, "hkcdStaticPvs", 0, 112, 0, 0, 0, 0, hkcdStaticPvsClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b050a0
