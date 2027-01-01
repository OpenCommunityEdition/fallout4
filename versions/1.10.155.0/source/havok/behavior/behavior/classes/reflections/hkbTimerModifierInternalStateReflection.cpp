#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7910
// finishLoadedObjecthkbTimerModifierInternalState   hkbtimermodifierinternalstatereflection.cpp:66
namespace f4m_141de7920 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e5e750;

void finishLoadedObjecthkbTimerModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e5e750;
    }
}
}   // namespace f4m_141de7920

// @f4 0x141de7930
// cleanupLoadedObjecthkbTimerModifierInternalState   hkbtimermodifierinternalstatereflection.cpp:72
namespace f4m_141de7940 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbTimerModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de7940

// @f4 0x141de7940
// getVtablehkbTimerModifierInternalState   hkbtimermodifierinternalstatereflection.cpp:76
namespace f4m_141de7950 {
extern unsigned char DAT_142e5e750[];

void* getVtablehkbTimerModifierInternalState_f()
{
    return DAT_142e5e750;
}
}   // namespace f4m_141de7950

// @f4 0x141de7950
// hkbTimerModifierInternalState::hkbTimerModifierInternalState   hkbtimermodifierinternalstate.h:29
namespace f4m_141de7960 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e5e750[];

Object* hkbTimerModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e5e750;
    return apArg1;
}
}   // namespace f4m_141de7960

// @f4 0x141de7960
// hkbTimerModifierInternalState::~hkbTimerModifierInternalState
namespace f4m_141de7970 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbTimerModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de7970

// @f4 0x141de7970
// hkbTimerModifierInternalState::operator new   hkbtimermodifierinternalstate.h:24
namespace f4m_141de7980 {
class hkbTimerModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbTimerModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de7980

// @f4 0x141de7980
// hkbTimerModifierInternalState::operator delete   hkbtimermodifierinternalstate.h:24
namespace f4m_141de7990 {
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

void hkbTimerModifierInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de7990

// @f4 0x141de79d0
// hkbTimerModifierInternalState::`scalar deleting destructor'
namespace f4m_141de79e0 {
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

hkObj* target_141de79e0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de79e0

// @f4 0x142afff30
// `dynamic initializer for 'hkbTimerModifierInternalStateClass''   hkbtimermodifierinternalstatereflection.cpp:56
namespace f4m_142afff40 {
extern unsigned char hkbTimerModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbTimerModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbTimerModifierInternalStateClass()
{
    hkClass_ctor(hkbTimerModifierInternalStateClass_f, "hkbTimerModifierInternalState", hkReferencedObjectClass_f, 24, 0, 0, 0, 0, hkbTimerModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afff40

// @f4 0x142afffa0
// `dynamic initializer for 'hkbTimerModifierInternalStateTypeInfo''   hkbtimermodifierinternalstatereflection.cpp:98
namespace f4m_142afffb0 {
void finishLoadedObjecthkbTimerModifierInternalState_f(void* object);
void cleanupLoadedObjecthkbTimerModifierInternalState_f(void* object);
void* getVtablehkbTimerModifierInternalState_f();

struct TypeInfo_142afffb0
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142afffb0 hkbTimerModifierInternalStateTypeInfo_f;

// Registers the Havok type info for hkbTimerModifierInternalState (src: STRING "hkbTimerModifierInternalState").
void init_hkbTimerModifierInternalStateTypeInfo()
{
    void* classInfo = getVtablehkbTimerModifierInternalState_f();
    hkbTimerModifierInternalStateTypeInfo_f.name = "hkbTimerModifierInternalState";
    hkbTimerModifierInternalStateTypeInfo_f.scopedName = "!hkbTimerModifierInternalState";
    hkbTimerModifierInternalStateTypeInfo_f.finishLoaded = finishLoadedObjecthkbTimerModifierInternalState_f;
    hkbTimerModifierInternalStateTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthkbTimerModifierInternalState_f;
    hkbTimerModifierInternalStateTypeInfo_f.classInfo = classInfo;
    hkbTimerModifierInternalStateTypeInfo_f.size = 0x18;
}
}   // namespace f4m_142afffb0
