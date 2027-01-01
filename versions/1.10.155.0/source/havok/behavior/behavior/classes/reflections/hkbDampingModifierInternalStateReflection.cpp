#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1710
// finishLoadedObjecthkbDampingModifierInternalState   hkbdampingmodifierinternalstatereflection.cpp:71
namespace f4m_141de1720 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4e478;

void finishLoadedObjecthkbDampingModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4e478;
    }
}
}   // namespace f4m_141de1720

// @f4 0x141de1730
// cleanupLoadedObjecthkbDampingModifierInternalState   hkbdampingmodifierinternalstatereflection.cpp:77
namespace f4m_141de1740 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDampingModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1740

// @f4 0x141de1740
// getVtablehkbDampingModifierInternalState   hkbdampingmodifierinternalstatereflection.cpp:81
namespace f4m_141de1750 {
extern unsigned char DAT_142e4e478[];

void* getVtablehkbDampingModifierInternalState_f()
{
    return DAT_142e4e478;
}
}   // namespace f4m_141de1750

// @f4 0x141de1750
// hkbDampingModifierInternalState::hkbDampingModifierInternalState   hkbdampingmodifierinternalstate.h:29
namespace f4m_141de1760 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4e478[];

Object* hkbDampingModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e4e478;
    return apArg1;
}
}   // namespace f4m_141de1760

// @f4 0x141de1760
// hkbDampingModifierInternalState::~hkbDampingModifierInternalState
namespace f4m_141de1770 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbDampingModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de1770

// @f4 0x141de1770
// hkbDampingModifierInternalState::operator new   hkbdampingmodifierinternalstate.h:24
namespace f4m_141de1780 {
class hkbDampingModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbDampingModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de1780

// @f4 0x141de1780
// hkbDampingModifierInternalState::operator delete   hkbdampingmodifierinternalstate.h:24
namespace f4m_141de1790 {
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

void hkbDampingModifierInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de1790

// @f4 0x141de17d0
// hkbDampingModifierInternalState::`scalar deleting destructor'
namespace f4m_141de17e0 {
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

hkObj* target_141de17e0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de17e0

// @f4 0x142afb0a0
// `dynamic initializer for 'hkbDampingModifierInternalStateClass''   hkbdampingmodifierinternalstatereflection.cpp:61
namespace f4m_142afb0b0 {
extern unsigned char hkbDampingModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbDampingModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbDampingModifierInternalStateClass()
{
    hkClass_ctor(hkbDampingModifierInternalStateClass_f, "hkbDampingModifierInternalState", hkReferencedObjectClass_f, 80, 0, 0, 0, 0, hkbDampingModifierInternalStateClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142afb0b0

// @f4 0x142afb110
// `dynamic initializer for 'hkbDampingModifierInternalStateTypeInfo''   hkbdampingmodifierinternalstatereflection.cpp:103
namespace f4m_142afb120 {
extern const void* hkbDampingModifierInternalStateTypeInfo_f;
extern const void* DAT_146566828;
extern void (*DAT_146566830)();
extern void (*DAT_146566838)();
extern void* DAT_146566840;
extern unsigned __int64 DAT_146566848;
extern char DAT_142e4e498[];
extern char DAT_142e4e4b8[];
void* getVtablehkbDampingModifierInternalState_f();
void finishLoadedObjecthkbDampingModifierInternalState_f();
void cleanupLoadedObjecthkbDampingModifierInternalState_f();

void init_hkbDampingModifierInternalStateTypeInfo()
{
	void* pResult = getVtablehkbDampingModifierInternalState_f();
	hkbDampingModifierInternalStateTypeInfo_f = DAT_142e4e498;
	DAT_146566828 = DAT_142e4e4b8;
	DAT_146566830 = finishLoadedObjecthkbDampingModifierInternalState_f;
	DAT_146566838 = cleanupLoadedObjecthkbDampingModifierInternalState_f;
	DAT_146566840 = pResult;
	DAT_146566848 = 0x50;
}
}   // namespace f4m_142afb120
