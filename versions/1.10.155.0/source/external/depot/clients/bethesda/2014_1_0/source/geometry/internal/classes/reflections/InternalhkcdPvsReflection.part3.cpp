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
