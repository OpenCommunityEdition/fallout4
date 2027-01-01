#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1bf0
// finishLoadedObjecthkbDockingGeneratorInternalState   hkbdockinggeneratorinternalstatereflection.cpp:69
namespace f4m_141de1c00 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4f518;

void finishLoadedObjecthkbDockingGeneratorInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4f518;
    }
}
}   // namespace f4m_141de1c00

// @f4 0x141de1c10
// cleanupLoadedObjecthkbDockingGeneratorInternalState   hkbdockinggeneratorinternalstatereflection.cpp:75
namespace f4m_141de1c20 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDockingGeneratorInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1c20

// @f4 0x141de1c20
// getVtablehkbDockingGeneratorInternalState   hkbdockinggeneratorinternalstatereflection.cpp:79
namespace f4m_141de1c30 {
extern unsigned char DAT_142e4f518[];

void* getVtablehkbDockingGeneratorInternalState_f()
{
    return DAT_142e4f518;
}
}   // namespace f4m_141de1c30

// @f4 0x141de1c30
// hkbDockingGeneratorInternalState::hkbDockingGeneratorInternalState   hkbdockinggeneratorinternalstate.h:29
namespace f4m_141de1c40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4f518[];

Object* hkbDockingGeneratorInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e4f518;
    return apArg1;
}
}   // namespace f4m_141de1c40

// @f4 0x141de1c40
// hkbDockingGeneratorInternalState::~hkbDockingGeneratorInternalState
namespace f4m_141de1c50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbDockingGeneratorInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de1c50

// @f4 0x141de1c50
// hkbDockingGeneratorInternalState::operator new   hkbdockinggeneratorinternalstate.h:24
namespace f4m_141de1c60 {
class hkbDockingGeneratorInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbDockingGeneratorInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de1c60

// @f4 0x141de1c60
// hkbDockingGeneratorInternalState::operator delete   hkbdockinggeneratorinternalstate.h:24
namespace f4m_141de1c70 {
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

void hkbDockingGeneratorInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de1c70

// @f4 0x141de1cb0
// hkbDockingGeneratorInternalState::`scalar deleting destructor'
namespace f4m_141de1cc0 {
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

hkObj* target_141de1cc0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de1cc0

// @f4 0x142afb5b0
// `dynamic initializer for 'hkbDockingGeneratorInternalStateClass''   hkbdockinggeneratorinternalstatereflection.cpp:59
namespace f4m_142afb5c0 {
extern "C" {
extern char hkbDockingGeneratorInternalStateClass_Members;
extern char hkReferencedObjectClass_f;
extern char hkbDockingGeneratorInternalStateClass_f;

// Registers a Havok behavior type descriptor in the behavior type table.
void* hkClass_ctor(void* table, const char* name, const void* typeInfo, int size,
                    const void* reserved, int flags, const void* unused1, int unused2,
                    const void* extra, int category, const void* unused3, const void* unused4,
                    int unused5, int unused6);
}

// Registers the hkbDockingGeneratorInternalState type descriptor.
// src: STRING "hkbDockingGeneratorInternalState"
void registerHkbDockingGeneratorInternalState()
{
    hkClass_ctor(&hkbDockingGeneratorInternalStateClass_f, "hkbDockingGeneratorInternalState", &hkReferencedObjectClass_f, 0x20,
                  nullptr, 0, nullptr, 0, &hkbDockingGeneratorInternalStateClass_Members, 4, nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142afb5c0

// @f4 0x142afb620
// `dynamic initializer for 'hkbDockingGeneratorInternalStateTypeInfo''   hkbdockinggeneratorinternalstatereflection.cpp:101
namespace f4m_142afb630 {
extern const char* hkbDockingGeneratorInternalStateTypeInfo_f;
extern const char* DAT_146566b28;
extern void* DAT_146566b30;
extern void* DAT_146566b38;
extern void* DAT_146566b40;
extern unsigned __int64 DAT_146566b48;
void* getVtablehkbDockingGeneratorInternalState_f();
void finishLoadedObjecthkbDockingGeneratorInternalState_f(void* apObject);
void cleanupLoadedObjecthkbDockingGeneratorInternalState_f(void* apObject);

void init_hkbDockingGeneratorInternalStateTypeInfo()
{
	void* pType = getVtablehkbDockingGeneratorInternalState_f();
	hkbDockingGeneratorInternalStateTypeInfo_f = "hkbDockingGeneratorInternalState";
	DAT_146566b28 = "!hkbDockingGeneratorInternalState";
	DAT_146566b30 = finishLoadedObjecthkbDockingGeneratorInternalState_f;
	DAT_146566b38 = cleanupLoadedObjecthkbDockingGeneratorInternalState_f;
	DAT_146566b40 = pType;
	DAT_146566b48 = 0x20;
}
}   // namespace f4m_142afb630
