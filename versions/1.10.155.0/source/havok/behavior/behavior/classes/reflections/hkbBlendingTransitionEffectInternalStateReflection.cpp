#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141de05c0
// finishLoadedObjecthkbBlendingTransitionEffectInternalState   hkbblendingtransitioneffectinternalstatereflection.cpp:82
namespace f4m_141de05d0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e49638;

void finishLoadedObjecthkbBlendingTransitionEffectInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e49638;
    }
}
}   // namespace f4m_141de05d0

// @f4 0x141de05e0
// cleanupLoadedObjecthkbBlendingTransitionEffectInternalState   hkbblendingtransitioneffectinternalstatereflection.cpp:88
namespace f4m_141de05f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBlendingTransitionEffectInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de05f0

// @f4 0x141de05f0
// getVtablehkbBlendingTransitionEffectInternalState   hkbblendingtransitioneffectinternalstatereflection.cpp:92
namespace f4m_141de0600 {
extern unsigned char DAT_142e49638[];

void* getVtablehkbBlendingTransitionEffectInternalState_f()
{
    return DAT_142e49638;
}
}   // namespace f4m_141de0600

// @f4 0x141de0600
// hkbBlendingTransitionEffectInternalState::hkbBlendingTransitionEffectInternalState   hkbblendingtransitioneffectinternalstate.h:30
namespace f4m_141de0610 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e49638[];

Object* hkbBlendingTransitionEffectInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e49638;
    return apArg1;
}
}   // namespace f4m_141de0610

// @f4 0x141de0610
// hkbBlendingTransitionEffectInternalState::~hkbBlendingTransitionEffectInternalState
namespace f4m_141de0620 {
class Object_141de0800;

class Allocator_141de0620 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141de0800 hkContainerHeapAllocator_s_alloc;
extern char DAT_142c4a7c0;

struct Object_141de0620 {
    const void* const* vtable;
    uint8_t unk08[0x68];
    void* data;
    uint32_t unk78;
    int32_t count;
};

void hkbBlendingTransitionEffectInternalState_dtor(Object_141de0620* object)
{
    object->unk78 = 0;
    if (object->count >= 0)
    {
        uint32_t entryCount = static_cast<uint32_t>(object->count) & 0x3fffffffu;
        uint32_t bytes = entryCount * 48;
        Allocator_141de0620* allocator = reinterpret_cast<Allocator_141de0620*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(object->data, bytes);
    }
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    object->vtable = reinterpret_cast<const void* const*>(&DAT_142c4a7c0);
}
}   // namespace f4m_141de0620

// @f4 0x141de0680
// hkbBlendingTransitionEffectInternalState::operator delete   hkbblendingtransitioneffectinternalstate.h:24
namespace f4m_141de0690 {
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

void hkbBlendingTransitionEffectInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de0690

// @f4 0x142af9f60
// `dynamic initializer for 'hkbBlendingTransitionEffectInternalStateClass''   hkbblendingtransitioneffectinternalstatereflection.cpp:72
namespace f4m_142af9f70 {
extern unsigned char hkbBlendingTransitionEffectInternalStateClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbBlendingTransitionEffectInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbBlendingTransitionEffectInternalStateClass()
{
    hkClass_ctor(hkbBlendingTransitionEffectInternalStateClass_f, "hkbBlendingTransitionEffectInternalState", hkReferencedObjectClass_f, 144, 0, 0, 0, 0, hkbBlendingTransitionEffectInternalStateClass_Members_f, 13, 0, 0, 0, 2);
}
}   // namespace f4m_142af9f70

// @f4 0x142af9fd0
// `dynamic initializer for 'hkbBlendingTransitionEffectInternalStateClass_Members''   hkbblendingtransitioneffectinternalstatereflection.cpp:52
namespace f4m_142af9fe0 {
extern uint64_t hkbTransitionEffectSelfTransitionModeEnum;
extern uint64_t DAT_143856728;

void init_hkbBlendingTransitionEffectInternalStateClass_Members()
{
    DAT_143856728 = hkbTransitionEffectSelfTransitionModeEnum;
}
}   // namespace f4m_142af9fe0

// @f4 0x142af9fe0
// `dynamic initializer for 'hkbBlendingTransitionEffectInternalStateTypeInfo''   hkbblendingtransitioneffectinternalstatereflection.cpp:114
namespace f4m_142af9ff0 {
extern const char* hkbBlendingTransitionEffectInternalStateTypeInfo_f;
extern const char* DAT_146565db8;
extern void* DAT_146565dc0;
extern void* DAT_146565dc8;
extern void* DAT_146565dd0;
extern unsigned __int64 DAT_146565dd8;
void* getVtablehkbBlendingTransitionEffectInternalState_f();
void finishLoadedObjecthkbBlendingTransitionEffectInternalState_f(void* apObject);
void cleanupLoadedObjecthkbBlendingTransitionEffectInternalState_f(void* apObject);

void init_hkbBlendingTransitionEffectInternalStateTypeInfo()
{
	void* pType = getVtablehkbBlendingTransitionEffectInternalState_f();
	hkbBlendingTransitionEffectInternalStateTypeInfo_f = "hkbBlendingTransitionEffectInternalState";
	DAT_146565db8 = "!hkbBlendingTransitionEffectInternalState";
	DAT_146565dc0 = finishLoadedObjecthkbBlendingTransitionEffectInternalState_f;
	DAT_146565dc8 = cleanupLoadedObjecthkbBlendingTransitionEffectInternalState_f;
	DAT_146565dd0 = pType;
	DAT_146565dd8 = 0x90;
}
}   // namespace f4m_142af9ff0
