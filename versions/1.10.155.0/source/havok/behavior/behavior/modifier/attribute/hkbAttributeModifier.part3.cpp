#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x141ecbe20
// hkbAttributeModifier::cloneNode   hkbattributemodifier.cpp:32
namespace f4m_141ecbe30 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbAttributeModifier_ctor(uint64_t, uint64_t);

void hkbAttributeModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x68));
  if (value1 == 0) {
    return;
  }
  hkbAttributeModifier_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ecbe30

// @f4 0x141ecbe70
// hkbAttributeModifier::isValid   hkbattributemodifier.cpp:37
namespace f4m_141ecbe80 {
struct IndexList_141ecbe80 {
    uint8_t unk00[0x58];
    int64_t* indices;
    int32_t count;
};

void hkStringPtr_op_assign(void* context, const char* message);

bool hkbAttributeModifier_isValid(IndexList_141ecbe80* list, void* unused, void* context)
{
    int64_t count = list->count;
    int64_t i = 0;
    if (count > 0) {
        int64_t* index = list->indices;
        do {
            if (*(int32_t*)index == -1) {
                hkStringPtr_op_assign(context, "One of the assignment index is unspecified.");
                return false;
            }
            ++i;
            index = index + 1;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_141ecbe80

// @f4 0x141ecbec0
// hkbAttributeModifier::modify   hkbattributemodifier.cpp:55
namespace f4m_141ecbed0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x198];
    void* m198; // +0x198
};

void hkbAttributeModifierUtils_modifyInternal(void*, void*);

void hkbAttributeModifier_modify(void* apArg1, Object* apArg2)
{
    hkbAttributeModifierUtils_modifyInternal(apArg1, apArg2->m10->m198);
}
}   // namespace f4m_141ecbed0

// @f4 0x141ecbee0
// hkbAttributeModifier::hkbAttributeModifier   hkbattributemodifier.cpp:24
namespace f4m_141ecbef0 {
// src: PC_PDB_2019 0x141ecbef0

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkArrayBase
{
public:
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    void* m_unk08;
    void* m_unk10;
    void* m_unk18[4];
    void* m_name;
    unsigned char m_unk40[3];
    unsigned char m_nodeType;
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    unsigned char m_unk44[0x14];
};

class hkbAttributeModifier : public hkbModifier
{
public:
    hkbAttributeModifier(hkFinishLoadedObjectFlag flag);

    hkArrayBase m_assignments;
};

hkbAttributeModifier::hkbAttributeModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    if (flag.m_finishing)
        m_nodeType = 0x41;
}
}   // namespace f4m_141ecbef0

// @f4 0x141ecc020
// hkbAttributeModifier::~hkbAttributeModifier
namespace f4m_141ecc030 {
struct hkContainerHeapAllocator
{
    virtual void firstSlot();
    virtual void secondSlot();
    virtual void thirdSlot();
    virtual void fourthSlot();
    virtual void bufFree(void* apData, int aByteCount);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

inline hkContainerHeapAllocator& GetAllocator_141ecc030() { return hkContainerHeapAllocator_s_alloc; }

struct Object_141ecc030
{
    char pad00[0x58];
    void* m_data;               // 0x58
    int m_size;                 // 0x60
    int m_capacityAndFlags;     // 0x64
};

void hkbNode_dtor(Object_141ecc030* self);

void hkbAttributeModifier_dtor(Object_141ecc030* self)
{
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0)
        GetAllocator_141ecc030().bufFree(self->m_data, 8 * (self->m_capacityAndFlags & 0x3fffffff));
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
    hkbNode_dtor(self);
}
}   // namespace f4m_141ecc030

// @f4 0x141ecc080
// hkbAttributeModifier::operator new   hkbattributemodifier.h:25
namespace f4m_141ecc090 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbAttributeModifier_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ecc090

// @f4 0x141ecc0b0
// hkbAttributeModifier::operator delete   hkbattributemodifier.h:25
namespace f4m_141ecc0c0 {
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

void hkbAttributeModifier_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ecc0c0
