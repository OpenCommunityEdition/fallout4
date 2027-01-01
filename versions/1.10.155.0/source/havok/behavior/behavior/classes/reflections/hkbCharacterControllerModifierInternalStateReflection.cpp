#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de0a90
// hkbCharacterControllerModifierInternalState::staticClass   hkbcharactercontrollermodifierinternalstatereflection.cpp:61
namespace f4m_141de0aa0 {
extern unsigned char hkbCharacterControllerModifierInternalStateClass_f[];

void* hkbCharacterControllerModifierInternalState_staticClass()
{
    return hkbCharacterControllerModifierInternalStateClass_f;
}
}   // namespace f4m_141de0aa0

// @f4 0x141de0aa0
// finishLoadedObjecthkbCharacterControllerModifierInternalState   hkbcharactercontrollermodifierinternalstatereflection.cpp:68
namespace f4m_141de0ab0 {
extern uint8_t DAT_142e4ae20;

void finishLoadedObjecthkbCharacterControllerModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4ae20;
    }
}
}   // namespace f4m_141de0ab0

// @f4 0x141de0ac0
// cleanupLoadedObjecthkbCharacterControllerModifierInternalState   hkbcharactercontrollermodifierinternalstatereflection.cpp:74
namespace f4m_141de0ad0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbCharacterControllerModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de0ad0

// @f4 0x141de0ad0
// getVtablehkbCharacterControllerModifierInternalState   hkbcharactercontrollermodifierinternalstatereflection.cpp:78
namespace f4m_141de0ae0 {
extern unsigned char DAT_142e4ae20[];

void* getVtablehkbCharacterControllerModifierInternalState_f()
{
    return DAT_142e4ae20;
}
}   // namespace f4m_141de0ae0

// @f4 0x141de0ae0
// hkbCharacterControllerModifierInternalState::hkbCharacterControllerModifierInternalState   hkbcharactercontrollermodifierinternalstate.h:29
namespace f4m_141de0af0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4ae20[];

Object* hkbCharacterControllerModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e4ae20;
    return apArg1;
}
}   // namespace f4m_141de0af0

// @f4 0x141de0af0
// hkbCharacterControllerModifierInternalState::~hkbCharacterControllerModifierInternalState
namespace f4m_141de0b00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbCharacterControllerModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de0b00

// @f4 0x141de0b00
// hkbCharacterControllerModifierInternalState::operator new   hkbcharactercontrollermodifierinternalstate.h:24
namespace f4m_141de0b10 {
// src: PC_PDB_2019 0x141de0b10  static void* hkbCharacterControllerModifierInternalState::operator new(unsigned __int64, void* p)
void* hkbCharacterControllerModifierInternalState_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de0b10

// @f4 0x141de0b10
// hkbCharacterControllerModifierInternalState::operator delete   hkbcharactercontrollermodifierinternalstate.h:24
namespace f4m_141de0b20 {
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

void hkbCharacterControllerModifierInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de0b20

// @f4 0x141de0b60
// hkbCharacterControllerModifierInternalState::`scalar deleting destructor'
namespace f4m_141de0b70 {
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

hkObj* target_141de0b70(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de0b70

// @f4 0x142afa360
// `dynamic initializer for 'hkbCharacterControllerModifierInternalStateClass''   hkbcharactercontrollermodifierinternalstatereflection.cpp:58
namespace f4m_142afa370 {
struct hkClassMember_142afa370;

// src: modding community (Havok hkClass)
struct hkClass_142afa370
{
    void hkClass_ctor(const char* className, const hkClass_142afa370* parent, int32_t objectSize, const void* interfaces,
                       int32_t numInterfaces, const void* enums, int32_t numEnums, const hkClassMember_142afa370* members,
                       int32_t numMembers, const void* defaults, const void* attributes, uint32_t flags, int32_t version); // constructor

    uint8_t unk00[0x50];
};

extern hkClass_142afa370             hkbCharacterControllerModifierInternalStateClass_f;
extern const hkClass_142afa370       hkReferencedObjectClass_f; // the parent class
extern const hkClassMember_142afa370 hkbCharacterControllerModifierInternalStateClass_Members[3];

// Static initialiser: the class description of hkbCharacterControllerModifierInternalState.
void init_hkbCharacterControllerModifierInternalStateClass()
{
    hkbCharacterControllerModifierInternalStateClass_f.hkClass_ctor("hkbCharacterControllerModifierInternalState", &hkReferencedObjectClass_f, 0x30, NULL, 0, NULL, 0, hkbCharacterControllerModifierInternalStateClass_Members, 3, NULL, NULL, 0, 0);
}
}   // namespace f4m_142afa370

// @f4 0x142afa3d0
// `dynamic initializer for 'hkbCharacterControllerModifierInternalStateTypeInfo''   hkbcharactercontrollermodifierinternalstatereflection.cpp:100
namespace f4m_142afa3e0 {
extern const char* hkbCharacterControllerModifierInternalStateTypeInfo_f;
extern const char* DAT_146566008;
extern void* DAT_146566010;
extern void* DAT_146566018;
extern void* DAT_146566020;
extern unsigned __int64 DAT_146566028;
void* getVtablehkbCharacterControllerModifierInternalState_f();
void finishLoadedObjecthkbCharacterControllerModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbCharacterControllerModifierInternalState_f(void* apObject);

void init_hkbCharacterControllerModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbCharacterControllerModifierInternalState_f();
	hkbCharacterControllerModifierInternalStateTypeInfo_f = "hkbCharacterControllerModifierInternalState";
	DAT_146566008 = "!hkbCharacterControllerModifierInternalState";
	DAT_146566010 = finishLoadedObjecthkbCharacterControllerModifierInternalState_f;
	DAT_146566018 = cleanupLoadedObjecthkbCharacterControllerModifierInternalState_f;
	DAT_146566020 = pType;
	DAT_146566028 = 0x30;
}
}   // namespace f4m_142afa3e0
