#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1230
// finishLoadedObjecthkbComputeDirectionModifierInternalState   hkbcomputedirectionmodifierinternalstatereflection.cpp:69
namespace f4m_141de1240 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4d008;

void finishLoadedObjecthkbComputeDirectionModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4d008;
    }
}
}   // namespace f4m_141de1240

// @f4 0x141de1250
// cleanupLoadedObjecthkbComputeDirectionModifierInternalState   hkbcomputedirectionmodifierinternalstatereflection.cpp:75
namespace f4m_141de1260 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbComputeDirectionModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1260

// @f4 0x141de1260
// getVtablehkbComputeDirectionModifierInternalState   hkbcomputedirectionmodifierinternalstatereflection.cpp:79
namespace f4m_141de1270 {
extern unsigned char DAT_142e4d008[];

void* getVtablehkbComputeDirectionModifierInternalState_f()
{
    return DAT_142e4d008;
}
}   // namespace f4m_141de1270

// @f4 0x141de1270
// hkbComputeDirectionModifierInternalState::hkbComputeDirectionModifierInternalState   hkbcomputedirectionmodifierinternalstate.h:29
namespace f4m_141de1280 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4d008[];

Object* hkbComputeDirectionModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e4d008;
    return apArg1;
}
}   // namespace f4m_141de1280

// @f4 0x141de1280
// hkbComputeDirectionModifierInternalState::~hkbComputeDirectionModifierInternalState
namespace f4m_141de1290 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbComputeDirectionModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de1290

// @f4 0x141de1290
// hkbComputeDirectionModifierInternalState::operator new   hkbcomputedirectionmodifierinternalstate.h:24
namespace f4m_141de12a0 {
// src: PC_PDB_2019 0x141de12a0  static void* hkbComputeDirectionModifierInternalState::operator new(unsigned __int64, void* p)
void* hkbComputeDirectionModifierInternalState_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de12a0

// @f4 0x141de12a0
// hkbComputeDirectionModifierInternalState::operator delete   hkbcomputedirectionmodifierinternalstate.h:24
namespace f4m_141de12b0 {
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

void hkbComputeDirectionModifierInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de12b0

// @f4 0x141de12f0
// hkbComputeDirectionModifierInternalState::`scalar deleting destructor'
namespace f4m_141de1300 {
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

hkObj* target_141de1300(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de1300

// @f4 0x142afabc0
// `dynamic initializer for 'hkbComputeDirectionModifierInternalStateClass''   hkbcomputedirectionmodifierinternalstatereflection.cpp:59
namespace f4m_142afabd0 {
extern unsigned char hkbComputeDirectionModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbComputeDirectionModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbComputeDirectionModifierInternalStateClass()
{
    hkClass_ctor(hkbComputeDirectionModifierInternalStateClass_f, "hkbComputeDirectionModifierInternalState", hkReferencedObjectClass_f, 48, 0, 0, 0, 0, hkbComputeDirectionModifierInternalStateClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142afabd0

// @f4 0x142afac30
// `dynamic initializer for 'hkbComputeDirectionModifierInternalStateTypeInfo''   hkbcomputedirectionmodifierinternalstatereflection.cpp:101
namespace f4m_142afac40 {
extern const char* hkbComputeDirectionModifierInternalStateTypeInfo_f;
extern const char* DAT_146566528;
extern void* DAT_146566530;
extern void* DAT_146566538;
extern void* DAT_146566540;
extern unsigned __int64 DAT_146566548;
void* getVtablehkbComputeDirectionModifierInternalState_f();
void finishLoadedObjecthkbComputeDirectionModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbComputeDirectionModifierInternalState_f(void* apObject);

void init_hkbComputeDirectionModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbComputeDirectionModifierInternalState_f();
	hkbComputeDirectionModifierInternalStateTypeInfo_f = "hkbComputeDirectionModifierInternalState";
	DAT_146566528 = "!hkbComputeDirectionModifierInternalState";
	DAT_146566530 = finishLoadedObjecthkbComputeDirectionModifierInternalState_f;
	DAT_146566538 = cleanupLoadedObjecthkbComputeDirectionModifierInternalState_f;
	DAT_146566540 = pType;
	DAT_146566548 = 0x30;
}
}   // namespace f4m_142afac40
