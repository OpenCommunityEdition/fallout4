#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include <memory>
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x14134ee50
// BSTArray<GameScript::SuspendedScript,BSTArrayHeapAllocator>::BSTArray<GameScript::SuspendedScript,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14134ee60 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14134ee60
