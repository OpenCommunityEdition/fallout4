#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141f6ecf0
// hkArrayBase<BSLookAtModifierBoneData>::operator[]   hkarray.inl:20
namespace f4m_141f6ed00 {
struct Item_141f6ed00 {
    char bytes[0x210];
};

// Returns the address of 0x210-byte item `index` of the array the object points to.
Item_141f6ed00* hkArrayBase_op_at(Item_141f6ed00** array, int index)
{
    return *array + index;
}
}   // namespace f4m_141f6ed00
