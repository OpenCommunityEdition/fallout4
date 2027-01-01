#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4420
// finishLoadedObjecthkbGetWorldFromModelModifierInternalState   hkbgetworldfrommodelmodifierinternalstatereflection.cpp:67
namespace f4m_141de4430 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e54968;

void finishLoadedObjecthkbGetWorldFromModelModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e54968;
    }
}
}   // namespace f4m_141de4430

// @f4 0x141de4440
// cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState   hkbgetworldfrommodelmodifierinternalstatereflection.cpp:73
namespace f4m_141de4450 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4450

// @f4 0x141de4450
// getVtablehkbGetWorldFromModelModifierInternalState   hkbgetworldfrommodelmodifierinternalstatereflection.cpp:77
namespace f4m_141de4460 {
extern unsigned char DAT_142e54968[];

void* getVtablehkbGetWorldFromModelModifierInternalState_f()
{
    return DAT_142e54968;
}
}   // namespace f4m_141de4460

// @f4 0x141de4460
// hkbGetWorldFromModelModifierInternalState::hkbGetWorldFromModelModifierInternalState   hkbgetworldfrommodelmodifierinternalstate.h:29
namespace f4m_141de4470 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e54968[];

Object* hkbGetWorldFromModelModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e54968;
    return apArg1;
}
}   // namespace f4m_141de4470

// @f4 0x141de4470
// hkbGetWorldFromModelModifierInternalState::~hkbGetWorldFromModelModifierInternalState
namespace f4m_141de4480 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbGetWorldFromModelModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de4480

// @f4 0x141de4480
// hkbGetWorldFromModelModifierInternalState::operator new   hkbgetworldfrommodelmodifierinternalstate.h:24
namespace f4m_141de4490 {
class hkbGetWorldFromModelModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbGetWorldFromModelModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de4490

// @f4 0x141de4490
// hkbGetWorldFromModelModifierInternalState::operator delete   hkbgetworldfrommodelmodifierinternalstate.h:24
namespace f4m_141de44a0 {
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

void hkbGetWorldFromModelModifierInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de44a0

// @f4 0x141de44e0
// hkbGetWorldFromModelModifierInternalState::`scalar deleting destructor'
namespace f4m_141de44f0 {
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

hkObj* target_141de44f0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de44f0

// @f4 0x142afcd30
// `dynamic initializer for 'hkbGetWorldFromModelModifierInternalStateClass''   hkbgetworldfrommodelmodifierinternalstatereflection.cpp:57
namespace f4m_142afcd40 {
extern unsigned char hkbGetWorldFromModelModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbGetWorldFromModelModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbGetWorldFromModelModifierInternalStateClass()
{
    hkClass_ctor(hkbGetWorldFromModelModifierInternalStateClass_f, "hkbGetWorldFromModelModifierInternalState", hkReferencedObjectClass_f, 48, 0, 0, 0, 0, hkbGetWorldFromModelModifierInternalStateClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afcd40

// @f4 0x142afcda0
// `dynamic initializer for 'hkbGetWorldFromModelModifierInternalStateTypeInfo''   hkbgetworldfrommodelmodifierinternalstatereflection.cpp:99
namespace f4m_142afcdb0 {
struct HavokTypeInfo
{
    const char* name;
    const char* signature;
    void (*finishLoadedObject)(void*, int32_t);
    void (*cleanupLoadedObject)(void*);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkbGetWorldFromModelModifierInternalStateTypeInfo_f;
void finishLoadedObjecthkbGetWorldFromModelModifierInternalState_f(void* object, int32_t finishing);
void cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState_f(void* object);
const void* getVtablehkbGetWorldFromModelModifierInternalState_f();

void init_hkbGetWorldFromModelModifierInternalStateTypeInfo()
{
    const void* vtable = getVtablehkbGetWorldFromModelModifierInternalState_f();
    hkbGetWorldFromModelModifierInternalStateTypeInfo_f.name = "hkbGetWorldFromModelModifierInternalState";
    hkbGetWorldFromModelModifierInternalStateTypeInfo_f.signature = "!hkbGetWorldFromModelModifierInternalState";
    hkbGetWorldFromModelModifierInternalStateTypeInfo_f.finishLoadedObject = finishLoadedObjecthkbGetWorldFromModelModifierInternalState_f;
    hkbGetWorldFromModelModifierInternalStateTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState_f;
    hkbGetWorldFromModelModifierInternalStateTypeInfo_f.vtable = vtable;
    hkbGetWorldFromModelModifierInternalStateTypeInfo_f.objectSize = 0x30;
}
}   // namespace f4m_142afcdb0
