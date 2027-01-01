#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "Actor.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "BSPathingLocation.h"
#include "BSFixedString.h"
#include "IMovementInterface.h"
#include "TESObjectREFR.h"
#include "MagicTarget.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <new>
#include <stddef.h>
#include <string.h>
#include <float.h>

// @f4 0x1411e16a0
// BSTArray<CombatPathingLocationWeightedGoal,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1411e16b0 {
struct CombatPathingLocationWeightedGoal;  // CombatPathingLocationWeightedGoal

// BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>
struct CombatPathingLocationWeightedGoalArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatPathingLocationWeightedGoalArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(CombatPathingLocationWeightedGoal) */);
}
}   // namespace f4m_1411e16b0
