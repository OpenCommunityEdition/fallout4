#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de18b0
// finishLoadedObjecthkbDelayedModifierInternalState   hkbdelayedmodifierinternalstatereflection.cpp:67
namespace f4m_141de18c0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4e788;

void finishLoadedObjecthkbDelayedModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4e788;
    }
}
}   // namespace f4m_141de18c0

// @f4 0x141de18d0
// cleanupLoadedObjecthkbDelayedModifierInternalState   hkbdelayedmodifierinternalstatereflection.cpp:73
namespace f4m_141de18e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDelayedModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de18e0

// @f4 0x141de18e0
// getVtablehkbDelayedModifierInternalState   hkbdelayedmodifierinternalstatereflection.cpp:77
namespace f4m_141de18f0 {
extern unsigned char DAT_142e4e788[];

void* getVtablehkbDelayedModifierInternalState_f()
{
    return DAT_142e4e788;
}
}   // namespace f4m_141de18f0

// @f4 0x141de18f0
// hkbDelayedModifierInternalState::hkbDelayedModifierInternalState   hkbdelayedmodifierinternalstate.h:29
namespace f4m_141de1900 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4e788[];

Object* hkbDelayedModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e4e788;
    return apArg1;
}
}   // namespace f4m_141de1900

// @f4 0x141de1900
// hkbDelayedModifierInternalState::~hkbDelayedModifierInternalState
namespace f4m_141de1910 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbDelayedModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de1910

// @f4 0x141de1910
// hkbDelayedModifierInternalState::operator new   hkbdelayedmodifierinternalstate.h:24
namespace f4m_141de1920 {
class hkbDelayedModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbDelayedModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de1920

// @f4 0x141de1920
// hkbDelayedModifierInternalState::operator delete   hkbdelayedmodifierinternalstate.h:24
namespace f4m_141de1930 {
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

void hkbDelayedModifierInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de1930

// @f4 0x141de1970
// hkbDelayedModifierInternalState::`scalar deleting destructor'
namespace f4m_141de1980 {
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

hkObj* target_141de1980(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de1980

// @f4 0x142afb240
// `dynamic initializer for 'hkbDelayedModifierInternalStateClass''   hkbdelayedmodifierinternalstatereflection.cpp:57
namespace f4m_142afb250 {
extern unsigned char hkbDelayedModifierInternalStateClass_Members[];
extern unsigned char hkbDelayedModifierInternalStateClass_f[];
extern unsigned char hkReferencedObjectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbDelayedModifierInternalStateClass()
{
    hkClass_ctor(hkbDelayedModifierInternalStateClass_f, "hkbDelayedModifierInternalState", hkReferencedObjectClass_f, 24, 0, 0, 0, 0, hkbDelayedModifierInternalStateClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afb250

// @f4 0x142afb2b0
// `dynamic initializer for 'hkbDelayedModifierInternalStateTypeInfo''   hkbdelayedmodifierinternalstatereflection.cpp:99
namespace f4m_142afb2c0 {
extern const char* hkbDelayedModifierInternalStateTypeInfo_f;
extern const char* DAT_146566928;
extern void* DAT_146566930;
extern void* DAT_146566938;
extern void* DAT_146566940;
extern unsigned __int64 DAT_146566948;
void* getVtablehkbDelayedModifierInternalState_f();
void finishLoadedObjecthkbDelayedModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbDelayedModifierInternalState_f(void* apObject);

void init_hkbDelayedModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbDelayedModifierInternalState_f();
	hkbDelayedModifierInternalStateTypeInfo_f = "hkbDelayedModifierInternalState";
	DAT_146566928 = "!hkbDelayedModifierInternalState";
	DAT_146566930 = finishLoadedObjecthkbDelayedModifierInternalState_f;
	DAT_146566938 = cleanupLoadedObjecthkbDelayedModifierInternalState_f;
	DAT_146566940 = pType;
	DAT_146566948 = 0x18;
}
}   // namespace f4m_142afb2c0
