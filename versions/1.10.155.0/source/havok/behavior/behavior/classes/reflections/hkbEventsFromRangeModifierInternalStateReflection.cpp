#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de3220
// finishLoadedObjecthkbEventsFromRangeModifierInternalState   hkbeventsfromrangemodifierinternalstatereflection.cpp:69
namespace f4m_141de3230 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e50ba0;

void finishLoadedObjecthkbEventsFromRangeModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e50ba0;
    }
}
}   // namespace f4m_141de3230

// @f4 0x141de3240
// cleanupLoadedObjecthkbEventsFromRangeModifierInternalState   hkbeventsfromrangemodifierinternalstatereflection.cpp:75
namespace f4m_141de3250 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbEventsFromRangeModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de3250

// @f4 0x141de3250
// getVtablehkbEventsFromRangeModifierInternalState   hkbeventsfromrangemodifierinternalstatereflection.cpp:79
namespace f4m_141de3260 {
extern unsigned char DAT_142e50ba0[];

void* getVtablehkbEventsFromRangeModifierInternalState_f()
{
    return DAT_142e50ba0;
}
}   // namespace f4m_141de3260

// @f4 0x141de3260
// hkbEventsFromRangeModifierInternalState::hkbEventsFromRangeModifierInternalState   hkbeventsfromrangemodifierinternalstate.h:30
namespace f4m_141de3270 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e50ba0[];

Object* hkbEventsFromRangeModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e50ba0;
    return apArg1;
}
}   // namespace f4m_141de3270

// @f4 0x141de3270
// hkbEventsFromRangeModifierInternalState::~hkbEventsFromRangeModifierInternalState
namespace f4m_141de3280 {
class Object_141de0800;

class Allocator_141de3280 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141de0800 hkContainerHeapAllocator_s_alloc;
extern char DAT_142c4a7c0;

struct Object_141de3280 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void hkbEventsFromRangeModifierInternalState_dtor(Object_141de3280* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count) & 0x3fffffffu;
        Allocator_141de3280* allocator = reinterpret_cast<Allocator_141de3280*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = reinterpret_cast<const void* const*>(&DAT_142c4a7c0);
}
}   // namespace f4m_141de3280

// @f4 0x141de32e0
// hkbEventsFromRangeModifierInternalState::operator delete   hkbeventsfromrangemodifierinternalstate.h:24
namespace f4m_141de32f0 {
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

void hkbEventsFromRangeModifierInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de32f0

// @f4 0x142afbf50
// `dynamic initializer for 'hkbEventsFromRangeModifierInternalStateClass''   hkbeventsfromrangemodifierinternalstatereflection.cpp:59
namespace f4m_142afbf60 {
extern unsigned char hkbEventsFromRangeModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbEventsFromRangeModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventsFromRangeModifierInternalStateClass()
{
    hkClass_ctor(hkbEventsFromRangeModifierInternalStateClass_f, "hkbEventsFromRangeModifierInternalState", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hkbEventsFromRangeModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afbf60

// @f4 0x142afbfc0
// `dynamic initializer for 'hkbEventsFromRangeModifierInternalStateTypeInfo''   hkbeventsfromrangemodifierinternalstatereflection.cpp:101
namespace f4m_142afbfd0 {
extern const char* hkbEventsFromRangeModifierInternalStateTypeInfo_f;
extern const char* DAT_146567118;
extern void* DAT_146567120;
extern void* DAT_146567128;
extern void* DAT_146567130;
extern unsigned __int64 DAT_146567138;
void* getVtablehkbEventsFromRangeModifierInternalState_f();
void finishLoadedObjecthkbEventsFromRangeModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbEventsFromRangeModifierInternalState_f(void* apObject);

void init_hkbEventsFromRangeModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbEventsFromRangeModifierInternalState_f();
	hkbEventsFromRangeModifierInternalStateTypeInfo_f = "hkbEventsFromRangeModifierInternalState";
	DAT_146567118 = "!hkbEventsFromRangeModifierInternalState";
	DAT_146567120 = finishLoadedObjecthkbEventsFromRangeModifierInternalState_f;
	DAT_146567128 = cleanupLoadedObjecthkbEventsFromRangeModifierInternalState_f;
	DAT_146567130 = pType;
	DAT_146567138 = 0x20;
}
}   // namespace f4m_142afbfd0
