#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <float.h>
#include "BSTArray.h"
#include "Setting.h"
#include "NiPoint3.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x1410910e0
// BSTArray<CombatUnreachableTarget,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1410910f0 {
struct CombatUnreachableTarget;  // CombatUnreachableTarget

// BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>
struct CombatUnreachableTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatUnreachableTargetArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(CombatUnreachableTarget) */);
}
}   // namespace f4m_1410910f0

// @f4 0x141091120
// BSTArray<UnreachableLocation,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141091130 {
struct UnreachableLocation;  // UnreachableLocation

// BSTArray<UnreachableLocation, BSTArrayHeapAllocator>
struct UnreachableLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UnreachableLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(UnreachableLocation) */);
}
}   // namespace f4m_141091130
