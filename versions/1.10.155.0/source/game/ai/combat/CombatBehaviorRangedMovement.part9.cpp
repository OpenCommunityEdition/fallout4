#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <cstdint>
#include "ActorState.h"
#include "NiObject.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x141190700
// BSTArray<CombatStaticBlackboardMemberBase const *,BSTArrayHeapAllocator>::Add<CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextB   bstarray.inl:629
namespace f4m_141190710 {
// BSTArray<void*, BSTArrayHeapAllocator>.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void** items() const { return static_cast<void**>(data); }

    uint32_t BSTArray_Add(void* item);
};

// push_back: grows the array by one slot and stores the pointer in it; returns the index or 0xffffffff.
uint32_t PointerArray::BSTArray_Add(void* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != (uint32_t)-1)
        new (&items()[index]) void*(item);
    return index;
}
}   // namespace f4m_141190710

// @f4 0x1411908e0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase> >::AddMember<AITimer>   combatblackboard.inl:541
namespace f4m_1411908f0 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
	char pad14[0x4];
	unsigned int u18;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

struct Elem2_0
{
	Arg1* p0;
};



void CombatStaticBlackboardMemberArray_AddMember(Object* apThis, Arg1* apArg1, unsigned int auiArg2)
{
	unsigned int v0 = apThis->u18 + (unsigned int)auiArg2;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	apArg1->u10 = (v0 + 3) & 0xfffffffc;
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, apThis->k0.capacity, 8);
	Elem2_0* v3;
	v3 = (Elem2_0*)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v1 = (Elem2_0*)((Elem2_0*)apThis->k0.data);
	Elem2_0* v2 = (Elem2_0*)&v1[(unsigned __int64)((unsigned int)r0)];
	if (v2)
	{
	v2->p0 = apArg1;
	}
	v3 = (Elem2_0*)v1;
	}
	apThis->u18 = apThis->u18 + ((((v0 + 3) & 0xfffffffc) - v0) + 8);
}
}   // namespace f4m_1411908f0
