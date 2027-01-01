#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include "BSExtraData.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include <type_traits>
#include "TESObjectREFR.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include <stddef.h>
#include <cstdint>
#include <atomic>
#include "BSTSmallArrayHeapAllocator_16.h"
#include "BSTSmallArrayHeapAllocator_8.h"
#include "BSFixedString.h"
#include <emmintrin.h>

// @f4 0x1400a7f10
// BSTArray<BGSObjectInstance,BSTArrayHeapAllocator>::BSTArray<BGSObjectInstance,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1400a7f10 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_17(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1400a7f10
