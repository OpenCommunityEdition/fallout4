#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4280
// finishLoadedObjecthkbGetUpModifierInternalState   hkbgetupmodifierinternalstatereflection.cpp:68
namespace f4m_141de4290 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e54700;

void finishLoadedObjecthkbGetUpModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e54700;
    }
}
}   // namespace f4m_141de4290

// @f4 0x141de42a0
// cleanupLoadedObjecthkbGetUpModifierInternalState   hkbgetupmodifierinternalstatereflection.cpp:74
namespace f4m_141de42b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGetUpModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de42b0

// @f4 0x141de42b0
// getVtablehkbGetUpModifierInternalState   hkbgetupmodifierinternalstatereflection.cpp:78
namespace f4m_141de42c0 {
extern unsigned char DAT_142e54700[];

void* getVtablehkbGetUpModifierInternalState_f()
{
    return DAT_142e54700;
}
}   // namespace f4m_141de42c0

// @f4 0x141de42c0
// hkbGetUpModifierInternalState::hkbGetUpModifierInternalState   hkbgetupmodifierinternalstate.h:29
namespace f4m_141de42d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e54700[];

Object* hkbGetUpModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e54700;
    return apArg1;
}
}   // namespace f4m_141de42d0

// @f4 0x141de42d0
// hkbGetUpModifierInternalState::~hkbGetUpModifierInternalState
namespace f4m_141de42e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbGetUpModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de42e0

// @f4 0x141de42e0
// hkbGetUpModifierInternalState::operator new   hkbgetupmodifierinternalstate.h:24
namespace f4m_141de42f0 {
class hkbGetUpModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbGetUpModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de42f0

// @f4 0x141de42f0
// hkbGetUpModifierInternalState::operator delete   hkbgetupmodifierinternalstate.h:24
namespace f4m_141de4300 {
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

void hkbGetUpModifierInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de4300

// @f4 0x141de4340
// hkbGetUpModifierInternalState::`scalar deleting destructor'
namespace f4m_141de4350 {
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

hkObj* target_141de4350(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de4350

// @f4 0x142afcb90
// `dynamic initializer for 'hkbGetUpModifierInternalStateClass''   hkbgetupmodifierinternalstatereflection.cpp:58
namespace f4m_142afcba0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkbGetUpModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbGetUpModifierInternalStateClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbGetUpModifierInternalStateClass()
{
    hkClass_ctor(hkbGetUpModifierInternalStateClass_f, "hkbGetUpModifierInternalState", hkReferencedObjectClass_f, 32,
                  0, 0, 0, 0, hkbGetUpModifierInternalStateClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142afcba0

// @f4 0x142afcc00
// `dynamic initializer for 'hkbGetUpModifierInternalStateTypeInfo''   hkbgetupmodifierinternalstatereflection.cpp:100
namespace f4m_142afcc10 {
extern const char* hkbGetUpModifierInternalStateTypeInfo_f;
extern const char* DAT_1465678a8;
extern void* DAT_1465678b0;
extern void* DAT_1465678b8;
extern void* DAT_1465678c0;
extern unsigned __int64 DAT_1465678c8;
void* getVtablehkbGetUpModifierInternalState_f();
void finishLoadedObjecthkbGetUpModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbGetUpModifierInternalState_f(void* apObject);

void init_hkbGetUpModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbGetUpModifierInternalState_f();
	hkbGetUpModifierInternalStateTypeInfo_f = "hkbGetUpModifierInternalState";
	DAT_1465678a8 = "!hkbGetUpModifierInternalState";
	DAT_1465678b0 = finishLoadedObjecthkbGetUpModifierInternalState_f;
	DAT_1465678b8 = cleanupLoadedObjecthkbGetUpModifierInternalState_f;
	DAT_1465678c0 = pType;
	DAT_1465678c8 = 0x20;
}
}   // namespace f4m_142afcc10
