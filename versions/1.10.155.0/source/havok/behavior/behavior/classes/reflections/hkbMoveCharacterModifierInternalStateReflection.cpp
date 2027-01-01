#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5ad0
// finishLoadedObjecthkbMoveCharacterModifierInternalState   hkbmovecharactermodifierinternalstatereflection.cpp:66
namespace f4m_141de5ae0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e596c0;

void finishLoadedObjecthkbMoveCharacterModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e596c0;
    }
}
}   // namespace f4m_141de5ae0

// @f4 0x141de5af0
// cleanupLoadedObjecthkbMoveCharacterModifierInternalState   hkbmovecharactermodifierinternalstatereflection.cpp:72
namespace f4m_141de5b00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbMoveCharacterModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5b00

// @f4 0x141de5b00
// getVtablehkbMoveCharacterModifierInternalState   hkbmovecharactermodifierinternalstatereflection.cpp:76
namespace f4m_141de5b10 {
extern unsigned char DAT_142e596c0[];

void* getVtablehkbMoveCharacterModifierInternalState_f()
{
    return DAT_142e596c0;
}
}   // namespace f4m_141de5b10

// @f4 0x141de5b10
// hkbMoveCharacterModifierInternalState::hkbMoveCharacterModifierInternalState   hkbmovecharactermodifierinternalstate.h:29
namespace f4m_141de5b20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e596c0[];

Object* hkbMoveCharacterModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e596c0;
    return apArg1;
}
}   // namespace f4m_141de5b20

// @f4 0x141de5b20
// hkbMoveCharacterModifierInternalState::~hkbMoveCharacterModifierInternalState
namespace f4m_141de5b30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbMoveCharacterModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de5b30

// @f4 0x141de5b30
// hkbMoveCharacterModifierInternalState::operator new   hkbmovecharactermodifierinternalstate.h:24
namespace f4m_141de5b40 {
class hkbMoveCharacterModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbMoveCharacterModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de5b40

// @f4 0x141de5b40
// hkbMoveCharacterModifierInternalState::operator delete   hkbmovecharactermodifierinternalstate.h:24
namespace f4m_141de5b50 {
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

void hkbMoveCharacterModifierInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de5b50

// @f4 0x141de5b90
// hkbMoveCharacterModifierInternalState::`scalar deleting destructor'
namespace f4m_141de5ba0 {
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

hkObj* target_141de5ba0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de5ba0

// @f4 0x142afe210
// `dynamic initializer for 'hkbMoveCharacterModifierInternalStateClass''   hkbmovecharactermodifierinternalstatereflection.cpp:56
namespace f4m_142afe220 {
extern unsigned char hkbMoveCharacterModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbMoveCharacterModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbMoveCharacterModifierInternalStateClass()
{
    hkClass_ctor(hkbMoveCharacterModifierInternalStateClass_f, "hkbMoveCharacterModifierInternalState", hkReferencedObjectClass_f, 24, 0, 0, 0, 0, hkbMoveCharacterModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afe220

// @f4 0x142afe280
// `dynamic initializer for 'hkbMoveCharacterModifierInternalStateTypeInfo''   hkbmovecharactermodifierinternalstatereflection.cpp:98
namespace f4m_142afe290 {
extern const char* hkbMoveCharacterModifierInternalStateTypeInfo_f;
extern const char* DAT_146568678;
extern void* DAT_146568680;
extern void* DAT_146568688;
extern void* DAT_146568690;
extern unsigned __int64 DAT_146568698;
void* getVtablehkbMoveCharacterModifierInternalState_f();
void finishLoadedObjecthkbMoveCharacterModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbMoveCharacterModifierInternalState_f(void* apObject);

void init_hkbMoveCharacterModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbMoveCharacterModifierInternalState_f();
	hkbMoveCharacterModifierInternalStateTypeInfo_f = "hkbMoveCharacterModifierInternalState";
	DAT_146568678 = "!hkbMoveCharacterModifierInternalState";
	DAT_146568680 = finishLoadedObjecthkbMoveCharacterModifierInternalState_f;
	DAT_146568688 = cleanupLoadedObjecthkbMoveCharacterModifierInternalState_f;
	DAT_146568690 = pType;
	DAT_146568698 = 0x18;
}
}   // namespace f4m_142afe290
