#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de38d0
// finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState   hkbextrapolatingtransitioneffectinternalstatereflection.cpp:81
namespace f4m_141de38e0 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkbGeneratorSyncInfo_ctor(uint64_t);

extern unsigned char DAT_142e51770[];

void finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e51770);
        hkbGeneratorSyncInfo_ctor((arg1 + 16));
    }
}
}   // namespace f4m_141de38e0

// @f4 0x141de3900
// cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState   hkbextrapolatingtransitioneffectinternalstatereflection.cpp:87
namespace f4m_141de3910 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de3910

// @f4 0x141de3910
// getVtablehkbExtrapolatingTransitionEffectInternalState   hkbextrapolatingtransitioneffectinternalstatereflection.cpp:91
namespace f4m_141de3920 {
extern "C" void hkbGeneratorSyncInfo_ctor(void* self, int flag);
extern "C" char DAT_142e51770;

struct hkObj
{
    void* m_vtable;
    char m_pad[0x10];
    char m_rest[0x160];
};

// src: PC_PDB_2019 0x141de3920
void* getVtablehkbExtrapolatingTransitionEffectInternalState_f()
{
    hkObj obj;
    obj.m_vtable = &DAT_142e51770;
    hkbGeneratorSyncInfo_ctor((char*)&obj + 0x10, 0);
    return obj.m_vtable;
}
}   // namespace f4m_141de3920

// @f4 0x141de3970
// hkbExtrapolatingTransitionEffectInternalState::~hkbExtrapolatingTransitionEffectInternalState
namespace f4m_141de3980 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x138];
    void* m140; // +0x140
    int m148; // +0x148
    int m14c; // +0x14c
    void* m150; // +0x150
    int m158; // +0x158
    int m15c; // +0x15c
    void* m160; // +0x160
    int m168; // +0x168
    int m16c; // +0x16c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkbExtrapolatingTransitionEffectInternalState_dtor(Object* apArg1)
{
    int value = apArg1->m16c;
    apArg1->m168 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m160, (value & 0x3fffffff) * 4);
    }
    apArg1->m160 = 0;
    apArg1->m16c = 0x80000000;
    int value3 = (&apArg1->m15c)[0];
    apArg1->m158 = 0;
    if (value3 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m150, ((value3 & 0x3fffffff) + (value3 & 0x3fffffff) * 2) * 0x10);
    }
    apArg1->m150 = 0;
    (&apArg1->m15c)[0] = 0x80000000;
    int value5 = apArg1->m14c;
    apArg1->m148 = 0;
    if (value5 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m140, ((value5 & 0x3fffffff) + (value5 & 0x3fffffff) * 2) * 0x10);
    }
    apArg1->m140 = 0;
    (&apArg1->m14c)[0] = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de3980

// @f4 0x141de3a80
// hkbExtrapolatingTransitionEffectInternalState::operator delete   hkbextrapolatingtransitioneffectinternalstate.h:24
namespace f4m_141de3a90 {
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

void hkbExtrapolatingTransitionEffectInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de3a90

// @f4 0x141de3ad0
// hkbExtrapolatingTransitionEffectInternalState::`scalar deleting destructor'
namespace f4m_141de3ae0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbExtrapolatingTransitionEffectInternalState_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141de3ae0(hkObj* self, uint32_t flags) {
    hkbExtrapolatingTransitionEffectInternalState_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x180 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de3ae0

// @f4 0x142afc300
// `dynamic initializer for 'hkbExtrapolatingTransitionEffectInternalStateClass''   hkbextrapolatingtransitioneffectinternalstatereflection.cpp:71
namespace f4m_142afc310 {
extern unsigned char hkbExtrapolatingTransitionEffectInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbExtrapolatingTransitionEffectInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbExtrapolatingTransitionEffectInternalStateClass()
{
    hkClass_ctor(hkbExtrapolatingTransitionEffectInternalStateClass_f, "hkbExtrapolatingTransitionEffectInternalState", hkReferencedObjectClass_f, 384, 0, 0, 0, 0, hkbExtrapolatingTransitionEffectInternalStateClass_Members, 11, 0, 0, 0, 1);
}
}   // namespace f4m_142afc310

// @f4 0x142afc370
// `dynamic initializer for 'hkbExtrapolatingTransitionEffectInternalStateTypeInfo''   hkbextrapolatingtransitioneffectinternalstatereflection.cpp:113
namespace f4m_142afc380 {
extern const char* hkbExtrapolatingTransitionEffectInternalStateTypeInfo_f;
extern const char* DAT_146567368;
extern void* DAT_146567370;
extern void* DAT_146567378;
extern void* DAT_146567380;
extern unsigned __int64 DAT_146567388;
void* getVtablehkbExtrapolatingTransitionEffectInternalState_f();
void finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState_f(void* apObject);
void cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState_f(void* apObject);

void init_hkbExtrapolatingTransitionEffectInternalStateTypeInfo()
{
	void* pType = getVtablehkbExtrapolatingTransitionEffectInternalState_f();
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo_f = "hkbExtrapolatingTransitionEffectInternalState";
	DAT_146567368 = "!hkbExtrapolatingTransitionEffectInternalState";
	DAT_146567370 = finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState_f;
	DAT_146567378 = cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState_f;
	DAT_146567380 = pType;
	DAT_146567388 = 0x180;
}
}   // namespace f4m_142afc380
