#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <float.h>
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include <windows.h>
#include <emmintrin.h>

// @f4 0x14115e7c0
// CombatBehaviorContextMagic::CombatBehaviorContextMagic   combatbehaviormagic.cpp:87
namespace f4m_14115e7d0 {
struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
};
void CombatStaticBlackboard_ctor(Object* apThis);

Object* CombatBehaviorContextMagic_ctor(Object* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_14115e7d0

// @f4 0x141161da0
// CombatBehaviorStack::Allocate<CombatBehaviorContextMagic>   combatbehaviorstack.inl:74
namespace f4m_141161db0 {
struct PayloadLayout
{
    void* fields;
    uint64_t field08;
    uint32_t fieldCount;
    uint32_t field14;
    uint32_t payloadSize;
};

struct Entry
{
    uint64_t field00;
    uint64_t field08;
    void* owner;
    void* next;
};

struct EntryArena;
struct EntryHandle
{
    EntryArena* arena;
    uint32_t offset;
};

struct EntryArena
{
    uint8_t* storage;
    uint32_t capacity;
    uint32_t used;

    EntryHandle CombatBehaviorStack_Allocate_2();
};

const PayloadLayout* BSTSingletonImplicit_QInstance();
void CombatBehaviorStack_CheckBuffer(EntryArena* arena, uint32_t capacity);
void CombatStaticBlackboard_ctor(Entry* entry);

inline uint32_t AlignToWord(uint32_t size)
{
    return (size + 3) & ~3u;
}

EntryHandle EntryArena::CombatBehaviorStack_Allocate_2()
{
    const uint32_t payloadSize = AlignToWord(BSTSingletonImplicit_QInstance()->payloadSize);
    const uint32_t newSize = used + AlignToWord(sizeof(Entry) + payloadSize);
    CombatBehaviorStack_CheckBuffer(this, newSize);

    const uint32_t offset = used;
    used = newSize;
    EntryHandle handle = { this, offset };

    Entry* entry = reinterpret_cast<Entry*>(reinterpret_cast<uintptr_t>(storage) + offset);
    if (entry)
    {
        CombatStaticBlackboard_ctor(entry);
        entry->owner = 0;
        entry->next = 0;
    }
    return handle;
}
}   // namespace f4m_141161db0

// @f4 0x141162650
// CombatBehaviorContext<CombatBehaviorContextMagic>::CombatBehaviorContext<CombatBehaviorContextMagic>
namespace f4m_141162660 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorContext_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141162660

// @f4 0x1411626e0
// CombatBehaviorStaticBlackboard<CombatBehaviorContextMagic,CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard<CombatBehaviorContextMagic,CombatBehaviorContextBase>
namespace f4m_1411626f0 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1411626f0

// @f4 0x141162b30
// CombatBehaviorContext<CombatBehaviorContextMagic>::~CombatBehaviorContext<CombatBehaviorContextMagic>
namespace f4m_141162b40 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatBehaviorContext_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_141162b40

// @f4 0x141162b90
// CombatBehaviorStaticBlackboard<CombatBehaviorContextMagic,CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard<CombatBehaviorContextMagic,CombatBehaviorContextBase>
namespace f4m_141162ba0 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatBehaviorStaticBlackboard_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_141162ba0
