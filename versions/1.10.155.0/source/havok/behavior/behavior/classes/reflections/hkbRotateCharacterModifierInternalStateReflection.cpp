#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141de6200
// finishLoadedObjecthkbRotateCharacterModifierInternalState   hkbrotatecharactermodifierinternalstatereflection.cpp:66
namespace f4m_141de6210 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e5a970;

void finishLoadedObjecthkbRotateCharacterModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e5a970;
    }
}
}   // namespace f4m_141de6210

// @f4 0x141de6220
// cleanupLoadedObjecthkbRotateCharacterModifierInternalState   hkbrotatecharactermodifierinternalstatereflection.cpp:72
namespace f4m_141de6230 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbRotateCharacterModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de6230

// @f4 0x141de6230
// getVtablehkbRotateCharacterModifierInternalState   hkbrotatecharactermodifierinternalstatereflection.cpp:76
namespace f4m_141de6240 {
extern unsigned char DAT_142e5a970[];

void* getVtablehkbRotateCharacterModifierInternalState_f()
{
    return DAT_142e5a970;
}
}   // namespace f4m_141de6240

// @f4 0x141de6240
// hkbRotateCharacterModifierInternalState::hkbRotateCharacterModifierInternalState   hkbrotatecharactermodifierinternalstate.h:29
namespace f4m_141de6250 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e5a970[];

Object* hkbRotateCharacterModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e5a970;
    return apArg1;
}
}   // namespace f4m_141de6250

// @f4 0x141de6250
// hkbRotateCharacterModifierInternalState::~hkbRotateCharacterModifierInternalState
namespace f4m_141de6260 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbRotateCharacterModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de6260

// @f4 0x141de6260
// hkbRotateCharacterModifierInternalState::operator new   hkbrotatecharactermodifierinternalstate.h:24
namespace f4m_141de6270 {
class hkbRotateCharacterModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbRotateCharacterModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de6270

// @f4 0x141de6270
// hkbRotateCharacterModifierInternalState::operator delete   hkbrotatecharactermodifierinternalstate.h:24
namespace f4m_141de6280 {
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

void hkbRotateCharacterModifierInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de6280

// @f4 0x141de62c0
// hkbRotateCharacterModifierInternalState::`scalar deleting destructor'
namespace f4m_141de62d0 {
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

hkObj* target_141de62d0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de62d0

// @f4 0x142afebe0
// `dynamic initializer for 'hkbRotateCharacterModifierInternalStateClass''   hkbrotatecharactermodifierinternalstatereflection.cpp:56
namespace f4m_142afebf0 {
extern unsigned char hkbRotateCharacterModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbRotateCharacterModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbRotateCharacterModifierInternalStateClass()
{
    hkClass_ctor(hkbRotateCharacterModifierInternalStateClass_f, "hkbRotateCharacterModifierInternalState", hkReferencedObjectClass_f, 24, 0, 0, 0, 0, hkbRotateCharacterModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afebf0

// @f4 0x142afec50
// `dynamic initializer for 'hkbRotateCharacterModifierInternalStateTypeInfo''   hkbrotatecharactermodifierinternalstatereflection.cpp:98
namespace f4m_142afec60 {
extern const char* hkbRotateCharacterModifierInternalStateTypeInfo_f;
extern const char* DAT_146568cb8;
extern void* DAT_146568cc0;
extern void* DAT_146568cc8;
extern void* DAT_146568cd0;
extern unsigned __int64 DAT_146568cd8;
void* getVtablehkbRotateCharacterModifierInternalState_f();
void finishLoadedObjecthkbRotateCharacterModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbRotateCharacterModifierInternalState_f(void* apObject);

void init_hkbRotateCharacterModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbRotateCharacterModifierInternalState_f();
	hkbRotateCharacterModifierInternalStateTypeInfo_f = "hkbRotateCharacterModifierInternalState";
	DAT_146568cb8 = "!hkbRotateCharacterModifierInternalState";
	DAT_146568cc0 = finishLoadedObjecthkbRotateCharacterModifierInternalState_f;
	DAT_146568cc8 = cleanupLoadedObjecthkbRotateCharacterModifierInternalState_f;
	DAT_146568cd0 = pType;
	DAT_146568cd8 = 0x18;
}
}   // namespace f4m_142afec60
