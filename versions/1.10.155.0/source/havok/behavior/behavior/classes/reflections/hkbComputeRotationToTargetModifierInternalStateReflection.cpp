#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1570
// finishLoadedObjecthkbComputeRotationToTargetModifierInternalState   hkbcomputerotationtotargetmodifierinternalstatereflection.cpp:66
namespace f4m_141de1580 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4d8e8;

void finishLoadedObjecthkbComputeRotationToTargetModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4d8e8;
    }
}
}   // namespace f4m_141de1580

// @f4 0x141de1590
// cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState   hkbcomputerotationtotargetmodifierinternalstatereflection.cpp:72
namespace f4m_141de15a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de15a0

// @f4 0x141de15a0
// getVtablehkbComputeRotationToTargetModifierInternalState   hkbcomputerotationtotargetmodifierinternalstatereflection.cpp:76
namespace f4m_141de15b0 {
extern unsigned char DAT_142e4d8e8[];

void* getVtablehkbComputeRotationToTargetModifierInternalState_f()
{
    return DAT_142e4d8e8;
}
}   // namespace f4m_141de15b0

// @f4 0x141de15b0
// hkbComputeRotationToTargetModifierInternalState::hkbComputeRotationToTargetModifierInternalState   hkbcomputerotationtotargetmodifierinternalstate.h:29
namespace f4m_141de15c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4d8e8[];

Object* hkbComputeRotationToTargetModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e4d8e8;
    return apArg1;
}
}   // namespace f4m_141de15c0

// @f4 0x141de15c0
// hkbComputeRotationToTargetModifierInternalState::~hkbComputeRotationToTargetModifierInternalState
namespace f4m_141de15d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbComputeRotationToTargetModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de15d0

// @f4 0x141de15d0
// hkbComputeRotationToTargetModifierInternalState::operator new   hkbcomputerotationtotargetmodifierinternalstate.h:24
namespace f4m_141de15e0 {
// src: PC_PDB_2019 0x141de15e0  static void* hkbComputeRotationToTargetModifierInternalState::operator new(unsigned __int64, void* p)
void* hkbComputeRotationToTargetModifierInternalState_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de15e0

// @f4 0x141de15e0
// hkbComputeRotationToTargetModifierInternalState::operator delete   hkbcomputerotationtotargetmodifierinternalstate.h:24
namespace f4m_141de15f0 {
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

void hkbComputeRotationToTargetModifierInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de15f0

// @f4 0x141de1630
// hkbComputeRotationToTargetModifierInternalState::`scalar deleting destructor'
namespace f4m_141de1640 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141de1640(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de1640

// @f4 0x142afaf00
// `dynamic initializer for 'hkbComputeRotationToTargetModifierInternalStateClass''   hkbcomputerotationtotargetmodifierinternalstatereflection.cpp:56
namespace f4m_142afaf10 {
extern unsigned char hkbComputeRotationToTargetModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbComputeRotationToTargetModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbComputeRotationToTargetModifierInternalStateClass()
{
    hkClass_ctor(hkbComputeRotationToTargetModifierInternalStateClass_f, "hkbComputeRotationToTargetModifierInternalState", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hkbComputeRotationToTargetModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afaf10

// @f4 0x142afaf70
// `dynamic initializer for 'hkbComputeRotationToTargetModifierInternalStateTypeInfo''   hkbcomputerotationtotargetmodifierinternalstatereflection.cpp:98
namespace f4m_142afaf80 {
struct ReflectionType
{
    const char* name;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int32_t finishing);
    void (*cleanupObject)(void* object);
    const void* vtable;
    size_t size;
};

extern ReflectionType hkbComputeRotationToTargetModifierInternalStateTypeInfo_f;

void finishLoadedObjecthkbComputeRotationToTargetModifierInternalState_f(void* object, int32_t finishing);
void cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState_f(void* object);
const void* getVtablehkbComputeRotationToTargetModifierInternalState_f();

void init_hkbComputeRotationToTargetModifierInternalStateTypeInfo()
{
    const void* vtable = getVtablehkbComputeRotationToTargetModifierInternalState_f();
    hkbComputeRotationToTargetModifierInternalStateTypeInfo_f.name = "hkbComputeRotationToTargetModifierInternalState";
    hkbComputeRotationToTargetModifierInternalStateTypeInfo_f.scopedName = "!hkbComputeRotationToTargetModifierInternalState";
    hkbComputeRotationToTargetModifierInternalStateTypeInfo_f.finishLoadedObject = finishLoadedObjecthkbComputeRotationToTargetModifierInternalState_f;
    hkbComputeRotationToTargetModifierInternalStateTypeInfo_f.cleanupObject = cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState_f;
    hkbComputeRotationToTargetModifierInternalStateTypeInfo_f.vtable = vtable;
    hkbComputeRotationToTargetModifierInternalStateTypeInfo_f.size = 32;
}
}   // namespace f4m_142afaf80
