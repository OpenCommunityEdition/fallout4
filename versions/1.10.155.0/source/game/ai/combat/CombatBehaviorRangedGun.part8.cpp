#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include "BSFixedString.h"
#include <emmintrin.h>
#include "BSTArray.h"
#include <float.h>
#include <new>
#include <string.h>
#include <atomic>
#include <windows.h>

// @f4 0x1408980b0
// BSTArray<BSTTuple<unsigned int,CombatBehaviorThread *>,BSTArrayHeapAllocator>::GetLast   bstarray.inl:537
namespace f4m_1408980c0 {
// src: reasoned name. A 16-byte item.
struct Item16 {
    char bytes[0x10];
};

// src: reasoned name. An array of 16-byte items (block at +0, count at +0x10).
struct Item16Array {
    Item16* data;       // 00
    uint32_t capacity;  // 08
    uint32_t pad0C;     // 0C
    uint32_t size;      // 10
};

// src: reasoned name (BSTArray<T>::back, one instance of the template). Returns the last item.
Item16* BSTArray_GetLast(Item16Array* array)
{
    return &array->data[array->size - 1];
}
}   // namespace f4m_1408980c0
