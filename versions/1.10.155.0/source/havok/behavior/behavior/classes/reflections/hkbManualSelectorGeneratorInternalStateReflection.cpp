#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5350
// finishLoadedObjecthkbManualSelectorGeneratorInternalState   hkbmanualselectorgeneratorinternalstatereflection.cpp:71
namespace f4m_141de5360 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e58ad0;

void finishLoadedObjecthkbManualSelectorGeneratorInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e58ad0;
    }
}
}   // namespace f4m_141de5360

// @f4 0x141de5370
// cleanupLoadedObjecthkbManualSelectorGeneratorInternalState   hkbmanualselectorgeneratorinternalstatereflection.cpp:77
namespace f4m_141de5380 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbManualSelectorGeneratorInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5380

// @f4 0x141de5380
// getVtablehkbManualSelectorGeneratorInternalState   hkbmanualselectorgeneratorinternalstatereflection.cpp:81
namespace f4m_141de5390 {
extern unsigned char DAT_142e58ad0[];

void* getVtablehkbManualSelectorGeneratorInternalState_f()
{
    return DAT_142e58ad0;
}
}   // namespace f4m_141de5390

// @f4 0x141de5390
// hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator>::hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141de53a0 {
struct Obj_141de53a0
{
    void* hkArray_ctor();
};

void* Obj_141de53a0::hkArray_ctor()
{
    return this;
}
}   // namespace f4m_141de53a0

// @f4 0x141de53a0
// hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::hkArrayBase<hkbStateMachine::ActiveTransitionInfo>   hkarray.h:291
namespace f4m_141de53b0 {
struct Obj_141de53b0
{
    void* hkArrayBase_ctor();
};

void* Obj_141de53b0::hkArrayBase_ctor()
{
    return this;
}
}   // namespace f4m_141de53b0

// @f4 0x141de53b0
// hkbManualSelectorGeneratorInternalState::hkbManualSelectorGeneratorInternalState   hkbmanualselectorgeneratorinternalstate.h:30
namespace f4m_141de53c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e58ad0[];

Object* hkbManualSelectorGeneratorInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e58ad0;
    return apArg1;
}
}   // namespace f4m_141de53c0

// @f4 0x141de53c0
// hkbManualSelectorGeneratorInternalState::~hkbManualSelectorGeneratorInternalState
namespace f4m_141de53d0 {
class Object_141de0800;

struct Item_141de53d0 {
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
};

struct ItemArray_141de53d0 {
    void* vptr;                 
    uint64_t unk08;             
    uint64_t unk10;             
    Item_141de53d0* items;      
    uint32_t size;              
    uint32_t capacity;          
};

class MemoryAllocator_141de53d0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t byteSize);
};

extern Object_141de0800 hkContainerHeapAllocator_s_alloc;
extern char DAT_142c4a7c0;

void hkbStateMachine_ActiveTransitionInfo_dtor(Item_141de53d0* item);

static inline MemoryAllocator_141de53d0* Allocator_141de53d0()
{
    return reinterpret_cast<MemoryAllocator_141de53d0*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

void hkbManualSelectorGeneratorInternalState_dtor(ItemArray_141de53d0* array)
{
    Item_141de53d0* items = array->items;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        hkbStateMachine_ActiveTransitionInfo_dtor(&items[index]);
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141de53d0()->unk20(array->items, (capacity & 0x3fffffff) * 40);
    array->items = 0;
    (&array->capacity)[0] = 0x80000000;
    array->vptr = reinterpret_cast<uint8_t*>(&DAT_142c4a7c0);
}
}   // namespace f4m_141de53d0

// @f4 0x141de5460
// hkbManualSelectorGeneratorInternalState::operator delete   hkbmanualselectorgeneratorinternalstate.h:24
namespace f4m_141de5470 {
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

void hkbManualSelectorGeneratorInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de5470

// @f4 0x141de54b0
// hkbManualSelectorGeneratorInternalState::`scalar deleting destructor'
namespace f4m_141de54c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbManualSelectorGeneratorInternalState_dtor(void* self);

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

hkObj* target_141de54c0(hkObj* self, uint32_t flags) {
    hkbManualSelectorGeneratorInternalState_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de54c0

// @f4 0x142afdab0
// `dynamic initializer for 'hkbManualSelectorGeneratorInternalStateClass''   hkbmanualselectorgeneratorinternalstatereflection.cpp:61
namespace f4m_142afdac0 {
extern unsigned char hkbManualSelectorGeneratorInternalStateClass_Members[];
extern unsigned char hkbManualSelectorGeneratorInternalStateClass_f[];
extern unsigned char hkReferencedObjectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbManualSelectorGeneratorInternalStateClass()
{
    hkClass_ctor(hkbManualSelectorGeneratorInternalStateClass_f, "hkbManualSelectorGeneratorInternalState", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hkbManualSelectorGeneratorInternalStateClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142afdac0

// @f4 0x142afdb20
// `dynamic initializer for 'hkbManualSelectorGeneratorInternalStateTypeInfo''   hkbmanualselectorgeneratorinternalstatereflection.cpp:103
namespace f4m_142afdb30 {
extern uint64_t DAT_146568218;
extern const char* hkbManualSelectorGeneratorInternalStateTypeInfo_f;
extern void* DAT_146568210;
extern const char* DAT_1465681f8;
extern void (*DAT_146568200)();
extern void (*DAT_146568208)();

void* getVtablehkbManualSelectorGeneratorInternalState_f();
void finishLoadedObjecthkbManualSelectorGeneratorInternalState_2();
void cleanupLoadedObjecthkbManualSelectorGeneratorInternalState_2();

// Fills a global class descriptor record.
void init_hkbManualSelectorGeneratorInternalStateTypeInfo()
{
    void* parent = getVtablehkbManualSelectorGeneratorInternalState_f();
    DAT_146568218 = 0x28;
    hkbManualSelectorGeneratorInternalStateTypeInfo_f = "hkbManualSelectorGeneratorInternalState";
    DAT_1465681f8 = "!hkbManualSelectorGeneratorInternalState";
    DAT_146568200 = finishLoadedObjecthkbManualSelectorGeneratorInternalState_2;
    DAT_146568208 = cleanupLoadedObjecthkbManualSelectorGeneratorInternalState_2;
    DAT_146568210 = parent;
}
}   // namespace f4m_142afdb30
