#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <type_traits>
#include "BSScrapArray.h"
#include <stddef.h>

// @f4 0x1410495c0
// SortedInsert<BSTTuple<float,CombatInventoryItem *>,int (__cdecl*)(BSTTuple<float,CombatInventoryItem *> const &,BSTTuple<float,CombatInventoryItem *> const &),BSScrapArrayAllocator>   bstarrayalg.inl:336
namespace f4m_1410495d0 {
class SortedArray;
struct ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry& left, const ArrayEntry& right);

extern int32_t FindFirstGreaterEqualSorted_2(const SortedArray* entries, const ArrayEntry& entry, EntryCompare const& compare);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_f(SortedArray* entries, const ArrayEntry& entry, EntryCompare const& compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_2(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_1410495d0
