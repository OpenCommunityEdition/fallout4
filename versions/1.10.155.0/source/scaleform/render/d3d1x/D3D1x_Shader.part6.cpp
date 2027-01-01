#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <string.h>

// @f4 0x14233a500
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::HashNode<Scale   sf_hash.h:690
namespace f4m_14233a510 {
struct Key_14233a510
{
    bool operator==(const Key_14233a510& other) const { return other.a == a && other.c == c && other.b == b; }

    uint32_t a;         // 0x00
    uint32_t b;         // 0x04
    uint64_t c;         // 0x08
};

// Scaleform FixedSizeHash<C>: sdbm hash over the key's bytes.
struct FixedSizeHash_14233a510
{
    static uint64_t SDBM_Hash(const void* dataIn, uint64_t size, uint64_t seed = 5381)
    {
        const uint8_t* data = (const uint8_t*)dataIn;
        uint64_t h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (uint64_t)data[size];
        }
        return h;
    }

    uint64_t operator()(const Key_14233a510& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(Key_14233a510);
        return SDBM_Hash(p, size);
    }
};

struct Node_14233a510
{
    bool operator==(const Key_14233a510& key) const { return first == key; }

    Key_14233a510 first;    // 0x00
    char second[0x18];      // 0x10
};

struct Entry_14233a510
{
    bool IsEmpty() const { return nextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return hashValue; }

    int64_t nextInChain;    // 0x00: -2 empty, -1 end of chain
    uint64_t hashValue;     // 0x08
    Node_14233a510 value;   // 0x10
};

struct TableType_14233a510
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    Entry_14233a510 entries[1];     // 0x10
};

// Scaleform HashSetBase::findIndex.
struct HashSet_14233a510
{
    const Entry_14233a510& E(uint64_t index) const { return pTable->entries[index]; }

    int64_t findIndexCore(const Key_14233a510& key, uint64_t hashValue) const
    {
        uint64_t index = hashValue;
        const Entry_14233a510* e = &E(index);
        if (e->IsEmpty() || e->GetCachedHash(pTable->sizeMask) != index)
            return -1;
        for (;;)
        {
            if (e->GetCachedHash(pTable->sizeMask) == hashValue && e->value == key)
                return index;
            index = e->nextInChain;
            if (index == (uint64_t)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    int64_t Scaleform_HashSetBase_findIndexAlt(const Key_14233a510& key) const;

    TableType_14233a510* pTable;
};

int64_t HashSet_14233a510::Scaleform_HashSetBase_findIndexAlt(const Key_14233a510& key) const
{
    if (pTable == 0)
        return -1;
    uint64_t hashValue = FixedSizeHash_14233a510()(key) & pTable->sizeMask;
    return findIndexCore(key, hashValue);
}
}   // namespace f4m_14233a510

// @f4 0x14233a5b0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::HashNode<Scale   sf_hash.h:700
namespace f4m_14233a5c0 {
struct KeyData_14233a5c0 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
};

struct Node_14233a5c0 {
    int64_t next;     
    uint64_t key;     
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

int64_t Scaleform_HashSetBase_findIndexCore(void** containerPtr, KeyData_14233a5c0** keyPtr, uint64_t index)
{
    Node_14233a5c0* nodes = (Node_14233a5c0*)*containerPtr;
    int64_t result = index;

    Node_14233a5c0* node = (Node_14233a5c0*)((uint8_t*)nodes + result * 0x38 + 0x10);
    if (node->next != -2 && node->key == index)
    {
        for (;;)
        {
            if (node->key == index)
            {
                KeyData_14233a5c0* key = *keyPtr;
                if (key->unk00 == node->unk10 &&
                    key->unk08 == node->unk18 &&
                    key->unk04 == node->unk14)
                {
                    return result;
                }
            }

            int64_t next = node->next;
            if (next == -1)
                break;

            result = next;
            node = (Node_14233a5c0*)((uint8_t*)nodes + result * 0x38 + 0x10);
        }
    }

    return -1;
}
}   // namespace f4m_14233a5c0

// @f4 0x14233a620
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::HashNode<Scale   sf_hash.h:700
namespace f4m_14233a630 {
int64_t Scaleform_HashSetBase_findIndexCore_2(int64_t *argument1,int *argument2,int64_t argument3)
{
  int64_t *value1;
  int64_t value2 = argument3;

  value1 = (int64_t *)(argument3 * 0x38 + 0x10 + *argument1);
  if ((*value1 != -2) && (value1[1] == argument3)) {
    while( true ) {
      if ((value1[1] == argument3) &&
         (((*argument2 == (int)value1[2] && (*(int64_t *)(argument2 + 2) == value1[3])) &&
          (argument2[1] == *(int *)((int64_t)value1 + 0x14))))) {
        return value2;
      }
      value2 = *value1;
      if (value2 == -1) break;
      value1 = (int64_t *)(value2 * 0x38 + 0x10 + *argument1);
    }
  }
  return -1;
}
}   // namespace f4m_14233a630

// @f4 0x14233a960
// Scaleform::Render::D3D1x::ShaderManager::ShaderManager   d3d1x_shader.cpp:293
namespace f4m_14233a970 {
struct PoolOwner;

extern const void* DAT_142eeb750[];

// Slot links of a pooled entry.
struct PoolSlot {
    void* first;
    void* last;
    uint8_t payload[0x68];

    PoolSlot() : first(0), last(0) {}
};

struct SequencedPoolSlot {
    uint64_t sequence;
    PoolSlot slot;
};

struct PoolList {
    void* head;
    void* tail;
    PoolList() : head(0), tail(0) {}
};
struct PoolLink {
    void* next;
    PoolLink() : next(0) {}
};
struct PoolHeader {
    const void* const* dispatch;
    PoolList pending;
    PoolList active;
    PoolOwner* owner;
    PoolLink recycled;

    PoolHeader(PoolOwner* poolOwner) : owner(poolOwner) { dispatch = DAT_142eeb750; }
};

struct SlotPool : PoolHeader {
    SequencedPoolSlot large[0x507];
    PoolSlot small[0x1fb];
    void* current;
    uint32_t activeCount;

    SlotPool(PoolOwner* poolOwner);
};

SlotPool::SlotPool(PoolOwner* poolOwner) : PoolHeader(poolOwner) {
    current = 0;
    activeCount = 0;
    memset(small, 0, sizeof(small));
    memset(large, 0, sizeof(large));
}
}   // namespace f4m_14233a970

// @f4 0x14233ac90
// Scaleform::Render::D3D1x::SysVertexFormat::~SysVertexFormat
namespace f4m_14233aca0 {
extern "C" {
    typedef void (*FUN_VTABLE_CALL_14206C1D0)(void*);
    void Render_SystemVertexFormat_dtor(void* param);
}

void D3D1x_SysVertexFormat_dtor(void* self) {
    void* target = *(void**)((uint8_t*)self + 0x10);
    if (target != nullptr) {
        void** vtable = (void**)(*(void**)target);
        FUN_VTABLE_CALL_14206C1D0 func = (FUN_VTABLE_CALL_14206C1D0)(*(void**)((uint8_t*)vtable + 0x10));
        func(target);
    }
    Render_SystemVertexFormat_dtor(self);
}
}   // namespace f4m_14233aca0

// @f4 0x14233aeb0
// Scaleform::Render::D3D1x::ShaderManager::`scalar deleting destructor'
namespace f4m_14233aec0 {
void D3D1x_ShaderManager_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* D3D1x_ShaderManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    D3D1x_ShaderManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14233aec0

// @f4 0x14233aee0
// Scaleform::Render::D3D1x::SysVertexFormat::`scalar deleting destructor'
namespace f4m_14233aef0 {
class Heap_14233aef0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Free(void* memory);   // 0x60
};

extern Heap_14233aef0* Scaleform_Memory_pGlobalHeap;

class Releasable_14233aef0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Release();            // 0x10
};

struct ReleasePtr_14233aef0
{
    Releasable_14233aef0* object;
};

// Stand-in for the base class; its destructor is Render_SystemVertexFormat_dtor.
class Base_FUN_14233e780
{
public:
    virtual ~Base_FUN_14233e780();

    static void operator delete(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }

    char pad08[0x8];
};

class Derived_14233aef0 : public Base_FUN_14233e780
{
public:
    void* D3D1x_SysVertexFormat_scalar_deleting_destructor(uint32_t flags);

    ReleasePtr_14233aef0 resource;     // 0x10
};

// Deleting destructor: releases the resource, runs the base destructor, and frees the object when bit 0 is set.
void* Derived_14233aef0::D3D1x_SysVertexFormat_scalar_deleting_destructor(uint32_t flags)
{
    if (resource.object)
        resource.object->Release();
    this->Base_FUN_14233e780::~Base_FUN_14233e780();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_14233aef0

// @f4 0x14233af30
// Scaleform::Render::SystemVertexFormat::`scalar deleting destructor'
namespace f4m_14233af40 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Render_SystemVertexFormat_dtor(void* apThis);

void* Render_SystemVertexFormat_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_SystemVertexFormat_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14233af40

// @f4 0x14233c4a0
// Scaleform::Render::D3D1x::ShaderManager::Reset   d3d1x_shader.cpp:457
namespace f4m_14233c4b0 {
struct Resource_14233c4b0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void Release() = 0;
};

struct Registration_14233c4b0
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct Slot120_14233c4b0
{
    Resource_14233c4b0* resource;
    uint8_t unk08[0x70];
};

struct Slot128_14233c4b0
{
    Resource_14233c4b0* resource;
    uint8_t unk08[0x78];
};

struct Allocator_14233c4b0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void Deallocate(void* object) = 0;
};

struct ListNode_14233c4b0
{
    ListNode_14233c4b0* next;
};

struct Item_14233c4b0
{
    void* object;
    uint8_t unk08[0x20];
};

struct Node2_14233c4b0
{
    Node2_14233c4b0* next;
    uint32_t count;
    uint8_t unk0c[0x24];
    Item_14233c4b0 items[1];
};

template <class T>
struct Ptr_14233c4b0
{
    T* pObject;
    Ptr_14233c4b0& operator=(T* p)
    {
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
};

struct Holder_14233c4b0
{
    void* unk00;
    ListNode_14233c4b0* list1Head;
    ListNode_14233c4b0* list1Tail;
    Node2_14233c4b0* list2Head;
    Node2_14233c4b0* list2Tail;
    uint8_t unk28[0x18];
    Slot128_14233c4b0 slots2[0x507];
    union
    {
        Slot120_14233c4b0 slots1[0x1fb];
        struct
        {
            uint8_t unk283c0[0xeda0];
            Ptr_14233c4b0<Resource_14233c4b0> special;
        } tail;
    };
};

extern Registration_14233c4b0* D3D1x_VertexShaderDesc_Descs[0x1fb];
extern Registration_14233c4b0* D3D1x_FragShaderDesc_Descs[0x507];
extern Allocator_14233c4b0* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_RefCountImpl_Release(void* item);

namespace Scaleform { namespace Render { namespace D3D1x {

class ShaderManager
{
public:
    void Reset();
};

// src: PC_PDB_2019 0x14233c4b0
void ShaderManager::Reset()
{
    Holder_14233c4b0* holder = (Holder_14233c4b0*)this;

    for (uint32_t i = 0; i < 0x1fb; ++i)
    {
        Registration_14233c4b0* registration = D3D1x_VertexShaderDesc_Descs[i];
        if (registration && registration->unk10)
        {
            Resource_14233c4b0* resource = holder->slots1[i].resource;
            if (resource)
                resource->Release();
            holder->slots1[i].resource = 0;
        }
    }

    for (uint32_t i = 0; i < 0x507; ++i)
    {
        Registration_14233c4b0* registration = D3D1x_FragShaderDesc_Descs[i];
        if (registration && registration->unk10)
        {
            Resource_14233c4b0* resource = holder->slots2[i].resource;
            if (resource)
                resource->Release();
            holder->slots2[i].resource = 0;
        }
    }

    holder->tail.special = 0;

    ListNode_14233c4b0* node = holder->list1Head;
    ListNode_14233c4b0* previous = 0;
    while (node)
    {
        if (previous)
            Scaleform_Memory_pGlobalHeap->Deallocate(previous);
        previous = node;
        node = node->next;
    }
    if (previous)
    {
        Scaleform_Memory_pGlobalHeap->Deallocate(previous);
        previous = 0;
    }
    ListNode_14233c4b0** ppHead = &holder->list1Head;
    ppHead[0] = previous;
    ppHead[1] = previous;

    Node2_14233c4b0* current = holder->list2Head;
    Node2_14233c4b0* last = 0;
    while (current)
    {
        for (uint32_t index = 0; index < current->count; ++index)
        {
            void* item = current->items[index].object;
            if (item)
                Scaleform_RefCountImpl_Release(item);
        }
        if (last)
            Scaleform_Memory_pGlobalHeap->Deallocate(last);
        last = current;
        current = current->next;
    }
    if (last)
    {
        Scaleform_Memory_pGlobalHeap->Deallocate(last);
        last = 0;
    }
    holder->list2Head = last;
    holder->list2Tail = last;
}

}}}
}   // namespace f4m_14233c4b0

// @f4 0x14233c690
// Scaleform::Render::D3D1x::ShaderInterface::SetStaticShader   d3d1x_shader.cpp:167
namespace f4m_14233c6a0 {
#pragma warning(disable:4800)

struct Element1_14233c6a0
{
    void* value;
    void* unk08;
    uint8_t unk10[0x68];
};

struct Element2_14233c6a0
{
    void* value;
    void* unk08;
    uint8_t unk10[0x70];
};

struct State_14233c6a0
{
    uint8_t unk000[0x390];
    Element2_14233c6a0 arr390[1];
    uint8_t unk410[0x28710 - 0x410];
    Element1_14233c6a0 arr28710[1];
    uint8_t unk28788[0x374c0 - 0x28788];
    uint32_t count;
    uint8_t unk374c4[0x38688 - 0x374c4];
    void* unk38688;
};

struct Thing_14233c6a0
{
    uint8_t unk00[0x10];
    void* ptr;
};

struct Self_14233c6a0
{
    uint8_t unk000[0x1148];
    State_14233c6a0* state;
    Element1_14233c6a0* elem1;
    void* value1;
    Element2_14233c6a0* elem2;
    void* value2;
    Thing_14233c6a0* thing;
};

struct Allocator_14233c6a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(uint32_t size, uint32_t flags);
};

extern "C" Allocator_14233c6a0* Scaleform_Memory_pGlobalHeap;

extern "C" int D3D1x_VertexShaderDesc_GetShaderIndex(uint32_t index, uint32_t count);
extern "C" int D3D1x_FragShaderDesc_GetShaderIndex(uint32_t index, uint32_t count);
extern "C" void* D3D1x_SysVertexFormat_ctor(void* allocator, void* source, Thing_14233c6a0* thing, void* value);
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);

bool D3D1x_ShaderInterface_SetStaticShader(Self_14233c6a0* self, uint32_t index, Thing_14233c6a0* thing)
{
    State_14233c6a0* state = self->state;
    self->thing = thing;

    int first = D3D1x_VertexShaderDesc_GetShaderIndex(index, state->count);
    Element1_14233c6a0* elem1 = &state->arr28710[first];
    self->elem1 = elem1;
    self->value1 = elem1->value;

    int second = D3D1x_FragShaderDesc_GetShaderIndex(index, state->count);
    Element2_14233c6a0* elem2 = &self->state->arr390[second];
    self->elem2 = elem2;
    self->value2 = elem2->value;

    if (thing != 0 && thing->ptr == 0)
    {
        Allocator_14233c6a0* allocator = Scaleform_Memory_pGlobalHeap;
        void* block = allocator->unk50(0x120, 0);
        void* newValue;
        if (block != 0)
        {
            State_14233c6a0* currentState = self->state;
            void* src = currentState->unk38688;
            newValue = D3D1x_SysVertexFormat_ctor(block, src, thing, self->elem1->value);
        }
        else
        {
            newValue = 0;
        }
        void* oldValue = thing->ptr;
        if (oldValue != 0)
            Scaleform_RefCountImpl_Release(oldValue);
        thing->ptr = newValue;
    }

    struct E1R { Element1_14233c6a0* p; } e1 = { self->elem1 };
    if ((bool)e1.p && (bool)self->elem2 && (bool)e1.p->unk08 && (bool)self->elem2->unk08 && (bool)self->thing) {
        return true;
    } else {
        return false;
    }
}
}   // namespace f4m_14233c6a0

// @f4 0x14233c7d0
// Scaleform::Render::D3D1x::ShaderInterface::SetTexture   d3d1x_shader.cpp:181
namespace f4m_14233c7e0 {
struct Object;
class Arg3;
struct Type2_1168;
struct Type3_20;

struct Object
{
	char pad00[0x1168];
	Type2_1168* p1168;
};

class Arg3
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(unsigned int, unsigned __int64);
};

struct Type2_1168
{
	char pad00[0x20];
	Type3_20* p20;
};

struct Type3_20
{
	short a0[1];
};



void D3D1x_ShaderInterface_SetTexture(Object* apThis, void*, unsigned int auiArg2, Arg3* apArg3, unsigned __int64 auiArg4, unsigned int auiArg5)
{
	apArg3->V12(apThis->p1168->p20->a0[(unsigned __int64)((unsigned int)auiArg2) * 5] + (unsigned int)auiArg5, auiArg4);
}
}   // namespace f4m_14233c7e0

// @f4 0x14233c800
// Scaleform::Render::D3D1x::FragShader::Shutdown   d3d1x_shader.cpp:113
namespace f4m_14233c810 {
struct Allocator_14233c810 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Array_14233c810 {
    uint32_t size;
    Allocator_14233c810* allocator;
};

void D3D1x_FragShader_Shutdown(Array_14233c810* array)
{
    if (array->allocator != 0)
        array->allocator->unk10();
    array->allocator = 0;
}
}   // namespace f4m_14233c810

// @f4 0x14233c830
// Scaleform::Render::D3D1x::VertexShader::Shutdown   d3d1x_shader.cpp:66
namespace f4m_14233c840 {
class DispatchInterface14233c840_15 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

void D3D1x_VertexShader_Shutdown(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
        return;
    }
    reinterpret_cast<DispatchInterface14233c840_15*>(value1)->Invoke();
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    return;
}
}   // namespace f4m_14233c840

// @f4 0x14233c880
// Scaleform::Render::D3D1x::ShaderConstantRange::Update   d3d1x_shader.cpp:196
namespace f4m_14233c890 {
class DeviceContext {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual int32_t Map(void* resource, uint32_t subresource, uint32_t mapType, uint32_t flags, void* mapped);
};

struct Renderer {
    uint8_t unk00000[0x38690];
    DeviceContext* context;
};

void* D3D1x_HAL_getNextConstantBuffer(Renderer* renderer);

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct DynamicBuffer {
    void D3D1x_ShaderConstantRange_Update(int32_t offset, int32_t count, int32_t firstSource);

    uint32_t* source;
    MappedResource mapped;
    void* resource;
    Renderer* renderer;
};

// Copies source values into the mapped buffer, mapping it on first use.
void DynamicBuffer::D3D1x_ShaderConstantRange_Update(int32_t offset, int32_t count, int32_t firstSource) {
    if (offset < 0) {
        return;
    }
    if (!resource) {
        resource = D3D1x_HAL_getNextConstantBuffer(renderer);
        renderer->context->Map(resource, 0, 4, 0, &mapped);
    }
    memcpy(static_cast<uint32_t*>(mapped.data) + static_cast<size_t>(offset) / 4, source + firstSource, count * sizeof(uint32_t));
}
}   // namespace f4m_14233c890

// @f4 0x14233c930
// Scaleform::Render::PagedItemBuffer<Scaleform::Render::MultiKeyCollection<Scaleform::Render::VertexElement,Scaleform::Render::VertexFormat,32,8>::ValueItem,8>::ensureCountAvailable   render_containers.h:607
namespace f4m_14233c940 {
class DispatchInterface14233c940_58 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t, uint32_t) = 0;
};
class DispatchInterface14233c940_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t, uint32_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

void Render_PagedItemBuffer_ensureCountAvailable(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value1 != 0)) {
        const uint64_t value2 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface14233c940_2c*>(value2)->Invoke(arg1, 0x150, 0);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        *reinterpret_cast<uint64_t*>(callResult1) = static_cast<uint64_t>(0);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint32_t*>(value8 + 0x8) = 0;
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    if (!((value2 + static_cast<uint32_t>(arg2)) <= 8)) {
        const uint64_t value3 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface14233c940_58*>(value3)->Invoke(arg1, 0x150, 0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        *reinterpret_cast<uint64_t*>(value1) = callResult1;
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint64_t*>(value8) = static_cast<uint64_t>(0);
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint32_t*>(value10 + 0x8) = 0;
        return;
    }
    return;
}
}   // namespace f4m_14233c940

// @f4 0x14233c9b0
// Scaleform::Render::PagedItemBuffer<Scaleform::Render::VertexElement,32>::ensureCountAvailable   render_containers.h:607
namespace f4m_14233c9c0 {
struct Allocator_14233c9c0
{
    virtual void  unk00();
    virtual void  unk01();
    virtual void  unk02();
    virtual void  unk03();
    virtual void  unk04();
    virtual void  unk05();
    virtual void  unk06();
    virtual void  unk07();
    virtual void  unk08();
    virtual void  unk09();
    virtual void  unk0A();
    virtual void  unk0B();
    virtual void  unk0C();
    virtual void  unk0D();
    virtual void* Allocate(void* owner, uint32_t size, uint32_t flags); // slot 14
};

extern Allocator_14233c9c0* Scaleform_Memory_pGlobalHeap;

// One block of the list: room for 0x20 items.
struct Block_14233c9c0
{
    Block_14233c9c0* next;  // 0x00
    uint32_t         count; // 0x08
    uint8_t          items[0x100];
};

struct BlockList_14233c9c0
{
    void Render_PagedItemBuffer_ensureCountAvailable_2(uint32_t count);

    Block_14233c9c0* first; // 0x00
    Block_14233c9c0* last;  // 0x08
};

// Makes sure the last block has room for count more items, starting a new block when it does not.
void BlockList_14233c9c0::Render_PagedItemBuffer_ensureCountAvailable_2(uint32_t count)
{
    Block_14233c9c0* block = last;
    if (!block)
    {
        first = static_cast<Block_14233c9c0*>(Scaleform_Memory_pGlobalHeap->Allocate(this, sizeof(Block_14233c9c0), 0));
        last = first;
        last->next = NULL;
        last->count = 0;
        return;
    }
    else
    {
        if (block->count + count <= 0x20)
        {
            return;
        }
        last = static_cast<Block_14233c9c0*>(Scaleform_Memory_pGlobalHeap->Allocate(this, sizeof(Block_14233c9c0), 0));
        block->next = last;
    }
    last->next = NULL;
    last->count = 0;
}
}   // namespace f4m_14233c9c0

// @f4 0x142b24a80
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:100
namespace f4m_142b24a90 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24a90
