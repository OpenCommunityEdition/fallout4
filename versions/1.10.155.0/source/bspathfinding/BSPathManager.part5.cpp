#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <windows.h>
#include "BSReadWriteLock.h"
#include "BSNonReentrantSpinLock.h"
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <string.h>
#include <Windows.h>
#include <xlocale>

// @f4 0x1424a9430
// BSTArray<PathManagerMessage,BSTArrayHeapAllocator>::BSTArray<PathManagerMessage,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424a9440 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424a9440
