#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1a50
// finishLoadedObjecthkbDetectCloseToGroundModifierInternalState   hkbdetectclosetogroundmodifierinternalstatereflection.cpp:66
namespace f4m_141de1a60 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4ed40;

void finishLoadedObjecthkbDetectCloseToGroundModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4ed40;
    }
}
}   // namespace f4m_141de1a60

// @f4 0x141de1a70
// cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState   hkbdetectclosetogroundmodifierinternalstatereflection.cpp:72
namespace f4m_141de1a80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1a80

// @f4 0x141de1a80
// getVtablehkbDetectCloseToGroundModifierInternalState   hkbdetectclosetogroundmodifierinternalstatereflection.cpp:76
namespace f4m_141de1a90 {
extern unsigned char DAT_142e4ed40[];

void* getVtablehkbDetectCloseToGroundModifierInternalState_f()
{
    return DAT_142e4ed40;
}
}   // namespace f4m_141de1a90

// @f4 0x141de1a90
// hkbDetectCloseToGroundModifierInternalState::hkbDetectCloseToGroundModifierInternalState   hkbdetectclosetogroundmodifierinternalstate.h:29
namespace f4m_141de1aa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4ed40[];

Object* hkbDetectCloseToGroundModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e4ed40;
    return apArg1;
}
}   // namespace f4m_141de1aa0

// @f4 0x141de1aa0
// hkbDetectCloseToGroundModifierInternalState::~hkbDetectCloseToGroundModifierInternalState
namespace f4m_141de1ab0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbDetectCloseToGroundModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de1ab0

// @f4 0x141de1ab0
// hkbDetectCloseToGroundModifierInternalState::operator new   hkbdetectclosetogroundmodifierinternalstate.h:24
namespace f4m_141de1ac0 {
class hkbDetectCloseToGroundModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbDetectCloseToGroundModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de1ac0

// @f4 0x141de1ac0
// hkbDetectCloseToGroundModifierInternalState::operator delete   hkbdetectclosetogroundmodifierinternalstate.h:24
namespace f4m_141de1ad0 {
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

void hkbDetectCloseToGroundModifierInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de1ad0

// @f4 0x141de1b10
// hkbDetectCloseToGroundModifierInternalState::`scalar deleting destructor'
namespace f4m_141de1b20 {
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

hkObj* target_141de1b20(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de1b20

// @f4 0x142afb3e0
// `dynamic initializer for 'hkbDetectCloseToGroundModifierInternalStateClass''   hkbdetectclosetogroundmodifierinternalstatereflection.cpp:56
namespace f4m_142afb3f0 {
extern unsigned char hkbDetectCloseToGroundModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbDetectCloseToGroundModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbDetectCloseToGroundModifierInternalStateClass()
{
    hkClass_ctor(hkbDetectCloseToGroundModifierInternalStateClass_f, "hkbDetectCloseToGroundModifierInternalState", hkReferencedObjectClass_f, 24, 0, 0, 0, 0, hkbDetectCloseToGroundModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afb3f0

// @f4 0x142afb450
// `dynamic initializer for 'hkbDetectCloseToGroundModifierInternalStateTypeInfo''   hkbdetectclosetogroundmodifierinternalstatereflection.cpp:98
namespace f4m_142afb460 {
extern const char* hkbDetectCloseToGroundModifierInternalStateTypeInfo_f;
extern const char* DAT_146566a28;
extern void* DAT_146566a30;
extern void* DAT_146566a38;
extern void* DAT_146566a40;
extern unsigned __int64 DAT_146566a48;
void* getVtablehkbDetectCloseToGroundModifierInternalState_f();
void finishLoadedObjecthkbDetectCloseToGroundModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState_f(void* apObject);

void init_hkbDetectCloseToGroundModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbDetectCloseToGroundModifierInternalState_f();
	hkbDetectCloseToGroundModifierInternalStateTypeInfo_f = "hkbDetectCloseToGroundModifierInternalState";
	DAT_146566a28 = "!hkbDetectCloseToGroundModifierInternalState";
	DAT_146566a30 = finishLoadedObjecthkbDetectCloseToGroundModifierInternalState_f;
	DAT_146566a38 = cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState_f;
	DAT_146566a40 = pType;
	DAT_146566a48 = 0x18;
}
}   // namespace f4m_142afb460
