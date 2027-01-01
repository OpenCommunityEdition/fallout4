#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4a40
// finishLoadedObjecthkbJigglerModifierInternalState   hkbjigglermodifierinternalstatereflection.cpp:72
namespace f4m_141de4a50 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e566e8;

void finishLoadedObjecthkbJigglerModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e566e8;
    }
}
}   // namespace f4m_141de4a50

// @f4 0x141de4a60
// cleanupLoadedObjecthkbJigglerModifierInternalState   hkbjigglermodifierinternalstatereflection.cpp:78
namespace f4m_141de4a70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbJigglerModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4a70

// @f4 0x141de4a70
// getVtablehkbJigglerModifierInternalState   hkbjigglermodifierinternalstatereflection.cpp:82
namespace f4m_141de4a80 {
extern unsigned char DAT_142e566e8[];

void* getVtablehkbJigglerModifierInternalState_f()
{
    return DAT_142e566e8;
}
}   // namespace f4m_141de4a80

// @f4 0x141de4a80
// hkbJigglerModifierInternalState::hkbJigglerModifierInternalState   hkbjigglermodifierinternalstate.h:31
namespace f4m_141de4a90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e566e8[];

Object* hkbJigglerModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e566e8;
    return apArg1;
}
}   // namespace f4m_141de4a90

// @f4 0x141de4a90
// hkbJigglerModifierInternalState::~hkbJigglerModifierInternalState
namespace f4m_141de4aa0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkbJigglerModifierInternalState_dtor(Object* apArg1)
{
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value & 0x3fffffff) * 0x10);
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
    int value2 = (&apArg1->m1c)[0];
    apArg1->m18 = 0;
    if (value2 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m10, (value2 & 0x3fffffff) * 0x10);
    }
    apArg1->m10 = 0;
    (&apArg1->m1c)[0] = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de4aa0

// @f4 0x141de4b40
// hkbJigglerModifierInternalState::operator delete   hkbjigglermodifierinternalstate.h:24
namespace f4m_141de4b50 {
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

void hkbJigglerModifierInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de4b50

// @f4 0x141de4b90
// hkbJigglerModifierInternalState::`scalar deleting destructor'
namespace f4m_141de4ba0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbJigglerModifierInternalState_dtor(void* self);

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

hkObj* target_141de4ba0(hkObj* self, uint32_t flags) {
    hkbJigglerModifierInternalState_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de4ba0

// @f4 0x142afd320
// `dynamic initializer for 'hkbJigglerModifierInternalStateClass''   hkbjigglermodifierinternalstatereflection.cpp:62
namespace f4m_142afd330 {
extern unsigned char hkbJigglerModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbJigglerModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbJigglerModifierInternalStateClass()
{
    hkClass_ctor(hkbJigglerModifierInternalStateClass_f, "hkbJigglerModifierInternalState", hkReferencedObjectClass_f, 56, 0, 0, 0, 0, hkbJigglerModifierInternalStateClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142afd330

// @f4 0x142afd390
// `dynamic initializer for 'hkbJigglerModifierInternalStateTypeInfo''   hkbjigglermodifierinternalstatereflection.cpp:104
namespace f4m_142afd3a0 {
extern const void* hkbJigglerModifierInternalStateTypeInfo_f;
extern const void* DAT_146567d48;
extern void (*DAT_146567d50)();
extern void (*DAT_146567d58)();
extern void* DAT_146567d60;
extern unsigned __int64 DAT_146567d68;
extern char DAT_142e56708[];
extern char DAT_142e56728[];
void* getVtablehkbJigglerModifierInternalState_f();
void finishLoadedObjecthkbJigglerModifierInternalState_f();
void cleanupLoadedObjecthkbJigglerModifierInternalState_f();

void init_hkbJigglerModifierInternalStateTypeInfo()
{
	void* pResult = getVtablehkbJigglerModifierInternalState_f();
	hkbJigglerModifierInternalStateTypeInfo_f = DAT_142e56708;
	DAT_146567d48 = DAT_142e56728;
	DAT_146567d50 = finishLoadedObjecthkbJigglerModifierInternalState_f;
	DAT_146567d58 = cleanupLoadedObjecthkbJigglerModifierInternalState_f;
	DAT_146567d60 = pResult;
	DAT_146567d68 = 0x38;
}
}   // namespace f4m_142afd3a0
