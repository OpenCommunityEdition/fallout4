#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include <new>
#include <float.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include "MemoryManager.h"
#include <type_traits>
#include "TESForm.h"
#include <windows.h>
#include <emmintrin.h>
#include <stddef.h>

// @f4 0x1410d3750
// CombatBehaviorStack::Allocate<CombatBehaviorAcquireResource,BSFixedString,enum CombatBehaviorResource::PRIORITY,enum CombatBehaviorAcquireResource::FLAGS>   combatbehaviorstack.inl:113
namespace f4m_1410d3760 {
struct Object;
struct Arg1;
struct Arg3;
struct Blob3;
struct Arg4;

struct Arg1;

struct Object
{
	Arg1 CombatBehaviorStack_Allocate(unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4);
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
};

struct Arg1
{
	Arg1(Object* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	Object* p0;
	unsigned int u8;
};

struct Arg3
{
	unsigned int u0;
};

struct Arg4
{
	unsigned int u0;
};

void CombatBehaviorStack_CheckBuffer(Object*, unsigned int);
void CombatBehaviorAcquireResource_ctor(Blob3*, unsigned __int64, unsigned int, unsigned int);

Arg1 Object::CombatBehaviorStack_Allocate(unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4)
{
	unsigned int v0 = this->uc + 0x18;
	CombatBehaviorStack_CheckBuffer(this, v0);
	unsigned int v1 = this->uc;
	Arg1 kResult(this, v1);
	this->uc = (unsigned int)v0;
	Blob3* v2 = (Blob3*)((char*)this->u0 + (unsigned __int64)v1);
	if (v2)
	{
	CombatBehaviorAcquireResource_ctor(v2, auiArg2, apArg3->u0, apArg4->u0);
	}
	return kResult;
}
}   // namespace f4m_1410d3760

// @f4 0x1410d7190
// BSTArray<float,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1410d71a0 {
// The same machine code as BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,BSScrapArrayAllocator>::Add(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>&) (0x14023eec0); the declarations below are named after that copy's types.

// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215 {
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_4(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::BSTArray_Add_4(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPointerHandleTESObjectREFRBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(item);
    }
    return index;
}
}   // namespace f4m_1410d71a0

// @f4 0x1410d8430
// BSTArray<InteractionUtils::EntryPoint,BSScrapArrayAllocator>::GetFirst   bstarray.inl:519
namespace f4m_1410d8440 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSTArray_GetFirst(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1410d8440

// @f4 0x1410d8440
// BSTArray<InteractionUtils::MarkerData,BSScrapArrayAllocator>::GetFirst   bstarray.inl:519
namespace f4m_1410d8450 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSTArray_GetFirst_2(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1410d8450

// @f4 0x142abc680
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abc690 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abc690

// @f4 0x142abc6a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abc6b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abc6b0

// @f4 0x142abc6c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abc6d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abc6d0
