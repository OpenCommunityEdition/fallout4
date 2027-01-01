#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141de2740
// finishLoadedObjecthkbEventDrivenModifierInternalState   hkbeventdrivenmodifierinternalstatereflection.cpp:66
namespace f4m_141de2750 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e502f0;

void finishLoadedObjecthkbEventDrivenModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e502f0;
    }
}
}   // namespace f4m_141de2750

// @f4 0x141de2760
// cleanupLoadedObjecthkbEventDrivenModifierInternalState   hkbeventdrivenmodifierinternalstatereflection.cpp:72
namespace f4m_141de2770 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbEventDrivenModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de2770

// @f4 0x141de2770
// getVtablehkbEventDrivenModifierInternalState   hkbeventdrivenmodifierinternalstatereflection.cpp:76
namespace f4m_141de2780 {
extern unsigned char DAT_142e502f0[];

void* getVtablehkbEventDrivenModifierInternalState_f()
{
    return DAT_142e502f0;
}
}   // namespace f4m_141de2780

// @f4 0x141de2780
// hkbEventDrivenModifierInternalState::hkbEventDrivenModifierInternalState   hkbeventdrivenmodifierinternalstate.h:29
namespace f4m_141de2790 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e502f0[];

Object* hkbEventDrivenModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e502f0;
    return apArg1;
}
}   // namespace f4m_141de2790

// @f4 0x141de2790
// hkbEventDrivenModifierInternalState::~hkbEventDrivenModifierInternalState
namespace f4m_141de27a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbEventDrivenModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de27a0

// @f4 0x141de27a0
// hkbEventDrivenModifierInternalState::operator new   hkbeventdrivenmodifierinternalstate.h:24
namespace f4m_141de27b0 {
class hkbEventDrivenModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbEventDrivenModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de27b0

// @f4 0x141de27b0
// hkbEventDrivenModifierInternalState::operator delete   hkbeventdrivenmodifierinternalstate.h:24
namespace f4m_141de27c0 {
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

void hkbEventDrivenModifierInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de27c0

// @f4 0x141de2800
// hkbEventDrivenModifierInternalState::`scalar deleting destructor'
namespace f4m_141de2810 {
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

hkObj* target_141de2810(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de2810

// @f4 0x142afbb90
// `dynamic initializer for 'hkbEventDrivenModifierInternalStateClass''   hkbeventdrivenmodifierinternalstatereflection.cpp:56
namespace f4m_142afbba0 {
extern unsigned char hkbEventDrivenModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbEventDrivenModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventDrivenModifierInternalStateClass()
{
    hkClass_ctor(hkbEventDrivenModifierInternalStateClass_f, "hkbEventDrivenModifierInternalState", hkReferencedObjectClass_f, 24, 0, 0, 0, 0, hkbEventDrivenModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afbba0

// @f4 0x142afbc00
// `dynamic initializer for 'hkbEventDrivenModifierInternalStateTypeInfo''   hkbeventdrivenmodifierinternalstatereflection.cpp:98
namespace f4m_142afbc10 {
extern const char* hkbEventDrivenModifierInternalStateTypeInfo_f;
extern const char* DAT_146566ec8;
extern void* DAT_146566ed0;
extern void* DAT_146566ed8;
extern void* DAT_146566ee0;
extern unsigned __int64 DAT_146566ee8;
void* getVtablehkbEventDrivenModifierInternalState_f();
void finishLoadedObjecthkbEventDrivenModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbEventDrivenModifierInternalState_f(void* apObject);

void init_hkbEventDrivenModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbEventDrivenModifierInternalState_f();
	hkbEventDrivenModifierInternalStateTypeInfo_f = "hkbEventDrivenModifierInternalState";
	DAT_146566ec8 = "!hkbEventDrivenModifierInternalState";
	DAT_146566ed0 = finishLoadedObjecthkbEventDrivenModifierInternalState_f;
	DAT_146566ed8 = cleanupLoadedObjecthkbEventDrivenModifierInternalState_f;
	DAT_146566ee0 = pType;
	DAT_146566ee8 = 0x18;
}
}   // namespace f4m_142afbc10
