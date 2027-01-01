#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <float.h>

// @f4 0x140235130
// BSTSmallArray<unsigned int,4>::BSTSmallArray<unsigned int,4>   bstsmallarray.inl:129
namespace f4m_140235140 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_140235140
