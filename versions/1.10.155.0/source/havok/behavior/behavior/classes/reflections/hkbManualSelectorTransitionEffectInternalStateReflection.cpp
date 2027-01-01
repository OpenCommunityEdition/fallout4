#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5590
// finishLoadedObjecthkbManualSelectorTransitionEffectInternalState   hkbmanualselectortransitioneffectinternalstatereflection.cpp:66
namespace f4m_141de55a0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e58f10;

void finishLoadedObjecthkbManualSelectorTransitionEffectInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e58f10;
    }
}
}   // namespace f4m_141de55a0

// @f4 0x141de55b0
// cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState   hkbmanualselectortransitioneffectinternalstatereflection.cpp:72
namespace f4m_141de55c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de55c0

// @f4 0x141de55c0
// getVtablehkbManualSelectorTransitionEffectInternalState   hkbmanualselectortransitioneffectinternalstatereflection.cpp:76
namespace f4m_141de55d0 {
extern unsigned char DAT_142e58f10[];

void* getVtablehkbManualSelectorTransitionEffectInternalState_f()
{
    return DAT_142e58f10;
}
}   // namespace f4m_141de55d0

// @f4 0x141de55d0
// hkbManualSelectorTransitionEffectInternalState::hkbManualSelectorTransitionEffectInternalState   hkbmanualselectortransitioneffectinternalstate.h:29
namespace f4m_141de55e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e58f10[];

Object* hkbManualSelectorTransitionEffectInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e58f10;
    return apArg1;
}
}   // namespace f4m_141de55e0

// @f4 0x141de55e0
// hkbManualSelectorTransitionEffectInternalState::~hkbManualSelectorTransitionEffectInternalState
namespace f4m_141de55f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbManualSelectorTransitionEffectInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de55f0

// @f4 0x141de55f0
// hkbManualSelectorTransitionEffectInternalState::operator new   hkbmanualselectortransitioneffectinternalstate.h:24
namespace f4m_141de5600 {
class hkbManualSelectorTransitionEffectInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbManualSelectorTransitionEffectInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de5600

// @f4 0x141de5600
// hkbManualSelectorTransitionEffectInternalState::operator delete   hkbmanualselectortransitioneffectinternalstate.h:24
namespace f4m_141de5610 {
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

void hkbManualSelectorTransitionEffectInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de5610

// @f4 0x141de5650
// hkbManualSelectorTransitionEffectInternalState::`scalar deleting destructor'
namespace f4m_141de5660 {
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

hkObj* target_141de5660(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de5660

// @f4 0x142afdc60
// `dynamic initializer for 'hkbManualSelectorTransitionEffectInternalStateClass''   hkbmanualselectortransitioneffectinternalstatereflection.cpp:56
namespace f4m_142afdc70 {
void hkClass_ctor(void* record, const char* name, void* parent, uint32_t size, void* first, int firstCount, void* second, int secondCount, void* third, int thirdCount, void* fourth, void* fifth, int sixthCount, int flags);

extern char hkbManualSelectorTransitionEffectInternalStateClass_f;
extern char hkReferencedObjectClass_f;
extern char hkbManualSelectorTransitionEffectInternalStateClass_Members;

// Static initializer: registers the hkbManualSelectorTransitionEffectInternalState class description.
void init_hkbManualSelectorTransitionEffectInternalStateClass()
{
    hkClass_ctor(&hkbManualSelectorTransitionEffectInternalStateClass_f, "hkbManualSelectorTransitionEffectInternalState", &hkReferencedObjectClass_f, 0x18, 0, 0, 0, 0, &hkbManualSelectorTransitionEffectInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afdc70

// @f4 0x142afdcd0
// `dynamic initializer for 'hkbManualSelectorTransitionEffectInternalStateTypeInfo''   hkbmanualselectortransitioneffectinternalstatereflection.cpp:98
namespace f4m_142afdce0 {
extern const char* hkbManualSelectorTransitionEffectInternalStateTypeInfo_f;
extern const char* DAT_1465682f8;
extern void* DAT_146568300;
extern void* DAT_146568308;
extern void* DAT_146568310;
extern unsigned __int64 DAT_146568318;
void* getVtablehkbManualSelectorTransitionEffectInternalState_f();
void finishLoadedObjecthkbManualSelectorTransitionEffectInternalState_f(void* apObject);
void cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState_f(void* apObject);

void init_hkbManualSelectorTransitionEffectInternalStateTypeInfo()
{
	void* pType = getVtablehkbManualSelectorTransitionEffectInternalState_f();
	hkbManualSelectorTransitionEffectInternalStateTypeInfo_f = "hkbManualSelectorTransitionEffectInternalState";
	DAT_1465682f8 = "!hkbManualSelectorTransitionEffectInternalState";
	DAT_146568300 = finishLoadedObjecthkbManualSelectorTransitionEffectInternalState_f;
	DAT_146568308 = cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState_f;
	DAT_146568310 = pType;
	DAT_146568318 = 0x18;
}
}   // namespace f4m_142afdce0
